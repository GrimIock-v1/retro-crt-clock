#pragma once

#include <Arduino.h>
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <WebServer.h>
#include <WiFiClientSecure.h>
#include <Update.h>
#include <esp_ota_ops.h>
#include <mbedtls/sha256.h>
#include <time.h>
#include "github_ota_ca.h"

// Called only in maintenance boot, BEFORE the CRT framebuffers are allocated.
// No background GitHub requests, no tokens, no unsigned/insecure TLS fallback.
namespace githubOta {
static constexpr const char* API = "https://api.github.com/repos/GrimIock-v1/retro-crt-clock/releases/latest";
static constexpr const char* ASSET_PREFIX = "https://github.com/GrimIock-v1/retro-crt-clock/releases/download/";
static constexpr uint32_t IDLE_MS = 10UL * 60UL * 1000UL;
static constexpr uint32_t DOWNLOAD_MS = 180000UL;
static const char* version = "";
static uint32_t lastActivity = 0;
static bool restart = false;
static String tag, url, digest, notes;
static size_t imageSize = 0;
static bool available = false;

static bool allowedUrl(const String& u) {
    return u.startsWith("https://api.github.com/") ||
           u.startsWith("https://github.com/") ||
           u.startsWith("https://release-assets.githubusercontent.com/") ||
           u.startsWith("https://objects.githubusercontent.com/");
}
static int get(HTTPClient& http, WiFiClientSecure& tls, String u, bool redirects) {
    for (unsigned i = 0; i < 5; ++i) {
        if (!allowedUrl(u)) return -1;
        tls.setCACert(GITHUB_OTA_CA);
        tls.setHandshakeTimeout(12);
        http.setConnectTimeout(8000);
        http.setTimeout(10000);
        http.setReuse(false);
        http.useHTTP10(true); // raw stream must not contain HTTP chunk framing
        http.setFollowRedirects(HTTPC_DISABLE_FOLLOW_REDIRECTS);
        if (!http.begin(tls, u)) return -1;
        const char* keys[] = {"Transfer-Encoding"};
        http.collectHeaders(keys, 1);
        http.setUserAgent("Retro-CRT-Clock");
        http.addHeader("Accept", redirects ? "application/octet-stream" : "application/vnd.github+json");
        const int code = http.GET();
        if (!redirects || (code != 301 && code != 302 && code != 303 && code != 307 && code != 308))
            return code;
        u = http.getLocation();
        http.end();
        tls.stop();
    }
    return -1;
}
static bool parseVersion(const char* s, unsigned (&v)[3]) {
    if (!s) return false;
    if (*s == 'v' || *s == 'V') ++s;
    for (unsigned i = 0; i < 3; ++i) {
        if (*s < '0' || *s > '9') return false;
        v[i] = 0;
        unsigned count = 0;
        while (*s >= '0' && *s <= '9') {
            if (++count > 4) return false;
            v[i] = v[i] * 10 + unsigned(*s++ - '0');
        }
        if (i < 2 && *s++ != '.') return false;
    }
    return *s == '\0';
}
static bool newer(const char* candidate) {
    unsigned a[3], b[3];
    if (!parseVersion(candidate, a) || !parseVersion(version, b)) return false;
    for (unsigned i = 0; i < 3; ++i) {
        if (a[i] != b[i]) return a[i] > b[i];
    }
    return false;
}
static size_t slotSize() {
    const esp_partition_t* p = esp_ota_get_next_update_partition(nullptr);
    return p ? p->size : 0;
}
static bool validDigest(const String& d) {
    if (d.length() != 71 || !d.startsWith("sha256:")) return false;
    for (unsigned i = 7; i < d.length(); ++i) {
        char c = d[i];
        if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F'))) return false;
    }
    return true;
}
static void json(WebServer& s, JsonDocument& d, int code = 200) {
    String out;
    serializeJson(d, out);
    s.sendHeader("Cache-Control", "no-store");
    s.send(code, "application/json", out);
}
static void reply(WebServer& s, bool ok, const char* message, int code = 200) {
    StaticJsonDocument<256> d;
    d["ok"] = ok; d["message"] = message;
    json(s, d, code);
}
static bool authorized(WebServer& s) {
    lastActivity = millis();
    if (s.header("X-CRT-OTA") == "1") return true;
    reply(s, false, "Missing update request header.", 403);
    return false;
}
static void check(WebServer& s) {
    if (!authorized(s)) return;
    available = false; tag = ""; url = ""; digest = ""; notes = ""; imageSize = 0;
    if (time(nullptr) < 1700000000) { reply(s, false, "Time not synchronized. Retry after NTP is ready.", 503); return; }
    WiFiClientSecure tls;
    HTTPClient http;
    int code = get(http, tls, API, false);
    if (code == 404) { http.end(); reply(s, true, "No stable GitHub release has been published yet."); return; }
    if (code != 200) { http.end(); reply(s, false, "GitHub HTTPS check failed. Check internet, time or API rate limit.", 502); return; }
    if (http.header("Transfer-Encoding").length() || http.getSize() > 65536 || !http.getStreamPtr()) {
        http.end(); reply(s, false, "Unsupported or oversized release metadata.", 502); return;
    }
    StaticJsonDocument<512> filter;
    filter["tag_name"] = true; filter["body"] = true; filter["draft"] = true; filter["prerelease"] = true;
    filter["assets"][0]["name"] = true;
    filter["assets"][0]["size"] = true;
    filter["assets"][0]["browser_download_url"] = true;
    filter["assets"][0]["digest"] = true;
    DynamicJsonDocument data(12288);
    auto err = deserializeJson(data, *http.getStreamPtr(), DeserializationOption::Filter(filter));
    http.end();
    if (err || data.overflowed()) { reply(s, false, "Release metadata could not be parsed.", 502); return; }
    tag = data["tag_name"] | "";
    notes = data["body"] | "";
    if (notes.length() > 1800) notes.remove(1800);
    const bool isNew = newer(tag.c_str()) && !(data["draft"] | false) && !(data["prerelease"] | false);
    if (isNew) {
        for (JsonObject asset : data["assets"].as<JsonArray>()) {
            if (strcmp(asset["name"] | "", "firmware.bin") != 0) continue;
            url = asset["browser_download_url"] | "";
            digest = asset["digest"] | "";
            imageSize = asset["size"] | size_t(0);
            available = url.startsWith(ASSET_PREFIX) && url.endsWith("/firmware.bin") &&
                        validDigest(digest) && imageSize > 0 && imageSize <= slotSize();
            break;
        }
    }
    DynamicJsonDocument result(3200);
    result["ok"] = true;
    result["installed"] = version;
    result["available"] = available;
    result["tag"] = tag;
    result["notes"] = notes;
    result["size"] = imageSize;
    result["slot"] = slotSize();
    result["message"] = available ? "Update available." :
        isNew ? "New release found, but its firmware asset is missing, unverified or too large." :
                "No newer stable firmware release.";
    json(s, result);
}
static void progress(WebServer& s, int pct, const char* msg, bool done = false, bool ok = true) {
    StaticJsonDocument<256> d;
    d["progress"] = pct; d["message"] = msg; d["done"] = done; d["ok"] = ok;
    String line;
    serializeJson(d, line);
    line += '\n';
    s.sendContent(line);
}
static void install(WebServer& s) {
    if (!authorized(s)) return;
    if (!available || !newer(tag.c_str()) || !validDigest(digest) ||
        imageSize == 0 || imageSize > slotSize()) {
        reply(s, false, "Check for a compatible release first.", 409); return;
    }
    available = false;
    s.sendHeader("Cache-Control", "no-store");
    s.setContentLength(CONTENT_LENGTH_UNKNOWN);
    s.send(200, "application/x-ndjson", "");
    progress(s, 0, "Connecting to GitHub...");
    WiFiClientSecure tls;
    HTTPClient http;
    int code = get(http, tls, url, true);
    if (code != 200 || http.getSize() != int(imageSize) ||
        http.header("Transfer-Encoding").length() || !http.getStreamPtr()) {
        http.end(); progress(s, 0, "Firmware download failed or size mismatch.", true, false); s.sendContent(""); return;
    }
    if (!Update.begin(imageSize, U_FLASH)) {
        http.end(); progress(s, 0, "Could not open inactive OTA slot.", true, false); s.sendContent(""); return;
    }
    mbedtls_sha256_context sha;
    mbedtls_sha256_init(&sha);
    bool ok = mbedtls_sha256_starts_ret(&sha, 0) == 0;
    uint8_t buf[1024];
    size_t received = 0;
    uint32_t start = millis(), lastRead = start;
    int lastPct = -5;
    WiFiClient* stream = http.getStreamPtr();
    while (ok && received < imageSize) {
        if (millis() - start > DOWNLOAD_MS || millis() - lastRead > 15000UL ||
            !s.client().connected()) { ok = false; break; }
        int pending = stream->available();
        if (pending <= 0) {
            if (!stream->connected()) { ok = false; break; }
            delay(1); continue;
        }
        size_t n = min(sizeof(buf), imageSize - received);
        n = min(n, size_t(pending));
        const int got = stream->read(buf, n);
        if (got <= 0) { ok = false; break; }
        lastRead = millis();
        if (mbedtls_sha256_update_ret(&sha, buf, size_t(got)) != 0 ||
            Update.write(buf, size_t(got)) != size_t(got)) { ok = false; break; }
        received += size_t(got);
        const int pct = int(received * 100ULL / imageSize);
        if (pct >= lastPct + 5) {
            progress(s, pct, "Downloading and writing inactive slot...");
            lastPct = pct;
        }
        delay(1);
    }
    uint8_t hash[32];
    if (ok) ok = mbedtls_sha256_finish_ret(&sha, hash) == 0;
    mbedtls_sha256_free(&sha);
    http.end();
    if (ok) {
        char hex[65];
        for (unsigned i = 0; i < 32; ++i) snprintf(hex + 2*i, 3, "%02x", hash[i]);
        ok = received == imageSize && digest.substring(7).equalsIgnoreCase(hex);
    }
    // Do not select the new boot partition before verifying the entire image.
    if (ok) ok = Update.end(false);
    if (!ok) {
        Update.abort();
        progress(s, 0, "Update aborted: transfer, checksum or flash verification failed. Existing firmware retained.", true, false);
    } else {
        progress(s, 100, "Firmware verified. Restarting clock...", true, true);
        restart = true;
    }
    s.sendContent("");
    lastActivity = millis();
}

static const char PAGE[] PROGMEM = R"HTML(
<!doctype html><html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>CRT Clock Firmware Update</title><style>
:root{color-scheme:dark}body{background:#0d0f12;color:#f0f2f4;font:16px system-ui;margin:24px auto;padding:0 16px;max-width:620px}section{background:#171a1f;border:1px solid #2a2f36;border-radius:14px;padding:18px}button{min-height:44px;border:1px solid #383e47;border-radius:9px;background:#22272e;color:inherit;padding:10px 14px;font:inherit;margin:4px 4px 4px 0}button:disabled{opacity:.45}pre{white-space:pre-wrap;overflow-wrap:anywhere;font:14px system-ui;color:#c9d0d9}progress{width:100%}p{line-height:1.5}.hint{color:#9ca3ad;font-size:14px}
</style><section><h1>Firmware Update</h1><p class="hint">Maintenance mode: CRT video is temporarily disabled to free RAM for secure HTTPS. Keep power connected during installation.</p>
<p>Installed: <b id="installed">Loading...</b><br>Available: <b id="tag">Not checked</b></p>
<pre id="notes"></pre><button id="check">Check for updates</button><button id="install" disabled>Install update</button><button id="back">Return to clock</button>
<p id="message" role="status"></p><progress id="bar" max="100" value="0" hidden></progress></section>
<script>
const $=id=>document.getElementById(id), header={'X-CRT-OTA':'1'};
let candidate=false;
function busy(b){$('check').disabled=b;$('back').disabled=b;$('install').disabled=b||!candidate}
async function call(path){return fetch(path,{method:'POST',headers:header,cache:'no-store'})}
async function check(){candidate=false;busy(true);$('bar').hidden=true;$('notes').textContent='';$('tag').textContent='Checking...';$('message').textContent='Checking GitHub...';try{const r=await call('/api/github/check'),j=await r.json();if(!r.ok||!j.ok)throw Error(j.message||'Check failed');candidate=!!j.available;$('tag').textContent=j.tag||'None';$('notes').textContent=j.notes||'';$('message').textContent=j.message;}catch(e){$('tag').textContent='Not available';$('message').textContent=e.message}finally{busy(false)}}
async function returnToClock(){for(let i=0;i<40;i++){await new Promise(r=>setTimeout(r,1500));try{const r=await fetch('/api/settings',{cache:'no-store'});if(r.ok){location.replace('/');return}}catch(e){}}$('message').textContent='Clock is restarting. Reopen this page when connected.';$('back').disabled=false}
$('check').onclick=check;
$('install').onclick=async()=>{if(!candidate||!confirm('Install this firmware and restart the clock?'))return;candidate=false;busy(true);$('bar').hidden=false;$('bar').value=0;$('message').textContent='Starting update...';try{const r=await call('/api/github/install');if(!r.ok){const j=await r.json();throw Error(j.message||'Install failed')}const reader=r.body.getReader(),decoder=new TextDecoder();let pending='',done=false;while(true){const part=await reader.read();if(part.done)break;pending+=decoder.decode(part.value,{stream:true});let n;while((n=pending.indexOf('\n'))>=0){const line=pending.slice(0,n);pending=pending.slice(n+1);if(!line)continue;const j=JSON.parse(line);$('bar').value=j.progress;$('message').textContent=j.message;if(j.done){if(!j.ok)throw Error(j.message);done=true}}}if(!done)throw Error('Connection ended before verification; reopen the clock to check its version.');await returnToClock()}catch(e){$('message').textContent=e.message;busy(false)}};
$('back').onclick=async()=>{busy(true);try{await call('/api/github/return')}catch(e){}await returnToClock()};
(async()=>{try{const r=await fetch('/api/github/mode',{cache:'no-store'}),j=await r.json();$('installed').textContent=j.installed;}catch(e){$('installed').textContent='Unknown'}if(sessionStorage.getItem('crt-github-check')==='1'){sessionStorage.removeItem('crt-github-check');check()}})();
</script></html>
)HTML";

static void begin(WebServer& s, const char* installed) {
    version = installed;
    lastActivity = millis();
    const char* headers[] = {"X-CRT-OTA"};
    s.collectHeaders(headers, 1);
    s.on("/", HTTP_GET, [&s]() {
        lastActivity = millis();
        s.sendHeader("Cache-Control", "no-store");
        s.send_P(200, "text/html", PAGE);
    });
    s.on("/api/github/mode", HTTP_GET, [&s]() {
        lastActivity = millis();
        StaticJsonDocument<128> d; d["installed"] = version; json(s, d);
    });
    s.on("/api/github/check", HTTP_POST, [&s]() { check(s); });
    s.on("/api/github/install", HTTP_POST, [&s]() { install(s); });
    s.on("/api/github/return", HTTP_POST, [&s]() {
        if (!authorized(s)) return;
        reply(s, true, "Returning to clock."); restart = true;
    });
    s.onNotFound([&s]() { s.send(404, "text/plain", "Maintenance mode"); });
    s.begin();
}
} // namespace githubOta
