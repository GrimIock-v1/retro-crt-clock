#pragma once

#include <Arduino.h>

static const char WEB_UI_HTML[] PROGMEM = R"HTML(
<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>CRT Clock</title>
<link rel="icon" href="data:,">
<style>
:root{color-scheme:dark;--bg:#0d0f12;--card:#171a1f;--line:#2a2f36;--text:#f0f2f4;--muted:#9ca3ad;--accent:#cfd5dc}
*{box-sizing:border-box}body{margin:0;background:var(--bg);color:var(--text);font:16px system-ui,-apple-system,BlinkMacSystemFont,"Segoe UI",sans-serif}main{max-width:760px;margin:auto;padding:20px 16px 48px}.top{display:flex;justify-content:space-between;gap:16px;align-items:flex-start;margin-bottom:20px}.top h1{font-size:24px;margin:0 0 5px}.sub{color:var(--muted);font-size:14px}.pill{border:1px solid var(--line);border-radius:999px;padding:7px 10px;color:var(--muted);font-size:13px;white-space:nowrap}.card{background:var(--card);border:1px solid var(--line);border-radius:14px;padding:16px;margin:0 0 14px}.card h2{font-size:15px;margin:0 0 14px;text-transform:uppercase;letter-spacing:.08em;color:var(--muted)}.field{margin:0 0 15px}.field:last-child{margin-bottom:0}label{display:flex;justify-content:space-between;gap:12px;align-items:center;font-size:14px;margin-bottom:7px}.value{color:var(--muted);font-variant-numeric:tabular-nums}input[type=text],input[type=url],select{width:100%;min-height:44px;border:1px solid var(--line);background:#0f1216;color:var(--text);border-radius:9px;padding:9px 11px;font-size:16px}input[type=range]{width:100%;accent-color:var(--accent)}.checks{display:grid;grid-template-columns:1fr 1fr;gap:10px}.check{display:flex;gap:9px;align-items:center;min-height:44px;border:1px solid var(--line);border-radius:9px;padding:9px 11px}.check input{width:18px;height:18px}.buttons{display:flex;flex-wrap:wrap;gap:9px;margin-top:16px}button{min-height:44px;border:1px solid var(--line);border-radius:9px;background:#22272e;color:var(--text);font-size:15px;padding:9px 14px;cursor:pointer}button.primary{background:var(--accent);color:#111;border-color:var(--accent);font-weight:700}button.danger{color:#ffb2b2}.status-grid{display:grid;grid-template-columns:repeat(3,1fr);gap:10px}.stat{border:1px solid var(--line);border-radius:9px;padding:10px;min-width:0}.stat b{display:block;font-size:18px;margin-top:3px;overflow-wrap:anywhere}.stat span{font-size:12px;color:var(--muted);text-transform:uppercase;letter-spacing:.05em}.msg{min-height:22px;margin-top:10px;color:var(--muted);font-size:14px}.hint{font-size:13px;color:var(--muted);line-height:1.45;margin-top:8px}input[type=file]{width:100%;border:1px solid var(--line);background:#0f1216;color:var(--text);border-radius:9px;padding:10px;font-size:15px}progress{width:100%;height:12px;margin-top:12px;accent-color:var(--accent)}.subhead{font-size:12px;color:var(--muted);text-transform:uppercase;letter-spacing:.08em;margin:20px 0 12px;padding-top:14px;border-top:1px solid var(--line)}.theme-options{display:none}.theme-options.active{display:block}[hidden]{display:none!important}.theme-note{font-size:13px;color:var(--muted);line-height:1.45;padding:2px 0 8px}@media(max-width:540px){.status-grid{grid-template-columns:1fr 1fr}.checks{grid-template-columns:1fr}.top{display:block}.pill{display:inline-block;margin-top:8px}}
</style>
</head>
<body><main>
<div class="top"><div><h1>CRT Clock</h1><div class="sub" id="version">Loading settings…</div></div><div class="pill" id="ip">WiFi</div></div>
<form id="settingsForm">
<section class="card"><h2>Network & Time</h2>
<div class="field"><label for="bridge_url">Bridge URL</label><input id="bridge_url" name="bridge_url" type="url" autocomplete="off" spellcheck="false"></div>
<div class="field"><label for="timezone_rule">Timezone (POSIX rule)</label><input id="timezone_rule" name="timezone_rule" type="text" autocomplete="off" spellcheck="false"><div class="hint">Pacific example: PST8PDT,M3.2.0,M11.1.0</div></div>
</section>
<section class="card"><h2>Display</h2>
<div class="field"><label for="theme">Clock design</label><select id="theme" name="theme"><option value="0">Rich Cityscape</option><option value="2">Retro RPG</option><option value="3">Digital Rain</option><option value="4">Moonlit Cabin</option><option value="5">Split-Flap Board</option></select><div class="hint">Theme changes can be previewed on the CRT for 60 seconds before saving.</div></div>
<div class="subhead">General</div>
<div class="field"><label for="clock_brightness">Time digit brightness <span class="value"><span id="clock_brightness_v"></span>%</span></label><input id="clock_brightness" name="clock_brightness" type="range" min="25" max="100" step="1"></div>
<div class="field"><label for="night_brightness">Night dimming level <span class="value"><span id="night_brightness_v"></span>%</span></label><input id="night_brightness" name="night_brightness" type="range" min="10" max="100" step="1"><div class="hint">Brightness retained at night; 100% means no night dimming.</div></div>
<div class="field"><label for="drift_pixels">Burn-in drift distance <span class="value"><span id="drift_pixels_v"></span> px</span></label><input id="drift_pixels" name="drift_pixels" type="range" min="0" max="5" step="1"></div>
<div class="field"><label for="drift_minutes">Burn-in drift interval <span class="value"><span id="drift_minutes_v"></span> min</span></label><input id="drift_minutes" name="drift_minutes" type="range" min="1" max="120" step="1"></div>
<div class="field"><label for="time_format">Time format</label><select id="time_format" name="time_format"><option value="12">12-hour</option><option value="24">24-hour</option></select></div>
<div class="field"><label for="temperature_unit">Temperature</label><select id="temperature_unit" name="temperature_unit"><option value="C">Celsius</option><option value="F">Fahrenheit</option></select></div>
<div class="checks"><label class="check"><input id="weather_text" name="weather_text" type="checkbox"> Weather descriptor</label><label class="check" id="dayBarControl"><input id="day_bar" name="day_bar" type="checkbox"> Day progress bar</label></div>

<div class="subhead">Theme Options</div>
<div id="themeCity" class="theme-options">
<div class="field"><label for="background_brightness">Skyline &amp; sky brightness <span class="value"><span id="background_brightness_v"></span>%</span></label><input id="background_brightness" name="background_brightness" type="range" min="0" max="100" step="1"></div>
<div class="field"><label for="city_speed">Skyline animation speed</label><select id="city_speed" name="city_speed"><option value="0">Off</option><option value="1">Slow</option><option value="2">Normal</option><option value="3">Fast</option></select></div>
</div>
<div id="themeRpg" class="theme-options"><div class="theme-note">Retro RPG currently has no theme-specific controls.</div></div>
<div id="themeFlip" class="theme-options">
<div class="field"><label for="flap_speed">Mechanical flip animation</label><select id="flap_speed" name="flap_speed"><option value="0">Off (instant)</option><option value="1">Slow (0.8 s)</option><option value="2">Normal (0.56 s)</option><option value="3">Fast (0.36 s)</option></select><div class="hint">Only changed digits and letters flip. Nearby panels are slightly staggered. The day progress bar is not used in this theme.</div></div>
</div>
<div id="themeRain" class="theme-options">
<div class="field"><label for="rain_brightness">Digital rain brightness <span class="value"><span id="rain_brightness_v"></span>%</span></label><input id="rain_brightness" name="rain_brightness" type="range" min="0" max="100" step="1"></div>
<div class="field"><label for="rain_speed">Digital rain animation speed</label><select id="rain_speed" name="rain_speed"><option value="0">Off</option><option value="1">Slow</option><option value="2">Normal</option><option value="3">Fast</option></select></div>
</div>
<div id="themeArtwork" class="theme-options">
<div class="field"><label for="cabin_brightness">Artwork background brightness <span class="value"><span id="cabin_brightness_v"></span>%</span></label><input id="cabin_brightness" name="cabin_brightness" type="range" min="0" max="100" step="1"></div>
<div class="field"><label for="cabin_twinkle">Star twinkle</label><select id="cabin_twinkle" name="cabin_twinkle"><option value="0">Off</option><option value="1">Low</option><option value="2">Normal</option></select></div>
<div class="field"><label for="cabin_glow">Window / masked light animation</label><select id="cabin_glow" name="cabin_glow"><option value="0">Off</option><option value="1">Low</option><option value="2">Normal</option></select></div>
<div class="hint">Artwork themes can use live stars, lunar phase, and masked light regions when enabled by the theme.</div>
</div>
<div class="buttons"><button class="primary" type="submit">Save settings</button><button id="previewBtn" type="button">Preview for 60 sec</button><button id="revertBtn" type="button">Revert preview</button><button id="defaultsBtn" class="danger" type="button">Restore defaults</button></div>
<div class="msg" id="settingsMsg" aria-live="polite"></div>
</section>
</form>
<section class="card"><h2>Firmware Update</h2>
<div class="buttons"><button id="githubCheckBtn" class="primary" type="button">Check for updates on GitHub</button></div>
<div class="hint">Manual check only. The clock restarts temporarily into a secure update mode with CRT video off. You can review release notes, install, or return to the clock.</div>
<div class="msg" id="githubMsg" aria-live="polite"></div>
<hr style="border:0;border-top:1px solid var(--line);margin:16px 0">
<div class="field"><label for="firmwareFile">Firmware file <span class="value" id="otaLimit">—</span></label><input id="firmwareFile" type="file" accept=".bin,application/octet-stream"></div>
<div class="buttons"><button id="firmwareBtn" class="primary" type="button">Upload firmware</button></div>
<progress id="firmwareProgress" max="100" value="0" hidden></progress>
<div class="msg" id="firmwareMsg" aria-live="polite"></div>
<div class="hint">Upload PlatformIO's <b>firmware.bin</b>. The CRT picture will intentionally freeze during the update. Settings and WiFi credentials are preserved. Do not remove power until the clock restarts.</div>
</section>
<section class="card"><h2>Status</h2><div class="status-grid">
<div class="stat"><span>WiFi</span><b id="wifiStatus">—</b></div><div class="stat"><span>Bridge</span><b id="bridgeStatus">—</b></div><div class="stat"><span>Time</span><b id="timeStatus">—</b></div>
<div class="stat"><span>RSSI</span><b id="rssi">—</b></div><div class="stat"><span>Free heap</span><b id="heap">—</b></div><div class="stat"><span>Largest block</span><b id="largest">—</b></div>
<div class="stat"><span>Uptime</span><b id="uptime">—</b></div><div class="stat"><span>Theme</span><b id="themeStatus">—</b></div><div class="stat"><span>Weather</span><b id="weather">—</b></div><div class="stat"><span>Next event</span><b id="event">—</b></div>
<div class="stat"><span>Video test</span><b id="videoTest">None</b></div>
</div><div class="buttons"><button id="refreshStatusBtn" type="button">Refresh status</button><button id="refreshDataBtn" type="button">Refresh data now</button><button id="diagBtn" type="button">Toggle diagnostics</button><button id="paletteBtn" type="button">Color palette 30 sec</button><button id="phaseBtn" type="button">Color phase sweep</button><button id="freezeBtn" type="button">Freeze 30 sec</button><button id="renderOnlyBtn" type="button">Render-only 30 sec</button><button id="swapOnlyBtn" type="button">Swap-only 30 sec</button><button id="wifiOffBtn" type="button">WiFi-off 30 sec</button><button id="restartBtn" class="danger" type="button">Restart clock</button></div><div class="hint">Use Color phase sweep to record the same 0-F palette at 0°, 90°, 180°, and 270° burst phase. Each phase stays on screen for about four seconds. Grayscale theme output is unaffected.</div><div class="msg" id="actionMsg" aria-live="polite"></div></section>
<div class="hint">WiFi provisioning remains on the physical GPIO4 reset flow. The web server never starts a captive portal while composite video is running.</div>
</main>
<script>
(()=>{if(window.__crtInit)return;window.__crtInit=true;
const $=id=>document.getElementById(id);const msg=(id,t)=>{$(id).textContent=t||''};
const ranges=['drift_pixels','drift_minutes','night_brightness','clock_brightness','background_brightness','rain_brightness','cabin_brightness'];
let themeCatalog={};
for(const id of ranges){$(id).addEventListener('input',()=>$(id+'_v').textContent=$(id).value)}
function formBody(displayOnly=false){const displayIds=['theme','drift_pixels','drift_minutes','night_brightness','clock_brightness','background_brightness','rain_brightness','cabin_brightness','city_speed','rain_speed','cabin_twinkle','cabin_glow','flap_speed','time_format','temperature_unit','weather_text','day_bar'];const ids=displayOnly?displayIds:['bridge_url','timezone_rule',...displayIds];const p=new URLSearchParams();for(const id of ids){const el=$(id);p.set(id,el.type==='checkbox'?(el.checked?'1':'0'):el.value)}return p}
function updateThemeOptions(){const theme=$('theme').value;const meta=themeCatalog[theme];const artwork=theme==='4'||(meta&&meta.artwork);$('themeCity').classList.toggle('active',theme==='0');$('themeRpg').classList.toggle('active',theme==='2');$('themeRain').classList.toggle('active',theme==='3');$('themeFlip').classList.toggle('active',theme==='5');$('dayBarControl').hidden=theme==='5';$('themeArtwork').classList.toggle('active',!!artwork)}
// One ordinary API exchange at a time, including reading the full body.
let apiTail=Promise.resolve();
function apiJson(url,opts={}){
 const task=apiTail.then(async()=>{
  const controller=new AbortController(),timer=setTimeout(()=>controller.abort(),20000);
  try{
   const r=await fetch(url,{cache:'no-store',...opts,signal:controller.signal});
   const j=await r.json();
   if(!r.ok||j.ok===false)throw Error(j.message||('HTTP '+r.status));
   return j;
  }catch(e){if(e.name==='AbortError')throw Error('Request timed out. Refresh status before retrying changes.');throw e}
  finally{clearTimeout(timer)}
 });
 apiTail=task.catch(()=>{});
 return task;
}
async function loadThemes(){try{const data=await apiJson('/api/themes');if(!Array.isArray(data.themes))return;const select=$('theme');const previous=select.value;themeCatalog={};select.innerHTML='';for(const item of data.themes){const id=String(item.id);themeCatalog[id]=item;const option=document.createElement('option');option.value=id;option.textContent=item.name;select.appendChild(option)}if([...select.options].some(o=>o.value===previous))select.value=previous}catch(e){/* keep firmware-bundled fallback options */}}
async function post(url,body){return apiJson(url,{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body})}
async function loadSettings(){try{const s=await apiJson('/api/settings');$('bridge_url').value=s.bridge_url;$('timezone_rule').value=s.timezone_rule;$('drift_pixels').value=s.drift_pixels;$('drift_minutes').value=s.drift_minutes;$('night_brightness').value=s.night_brightness;$('clock_brightness').value=s.clock_brightness;$('background_brightness').value=s.background_brightness;$('rain_brightness').value=typeof s.rain_brightness==='number'?s.rain_brightness:s.background_brightness;$('cabin_brightness').value=typeof s.cabin_brightness==='number'?s.cabin_brightness:100;$('city_speed').value=s.city_speed;$('rain_speed').value=typeof s.rain_speed==='number'?s.rain_speed:s.city_speed;$('cabin_twinkle').value=typeof s.cabin_twinkle==='number'?s.cabin_twinkle:2;$('cabin_glow').value=typeof s.cabin_glow==='number'?s.cabin_glow:2;$('flap_speed').value=typeof s.flap_speed==='number'?s.flap_speed:2;$('theme').value=String(s.theme||0);$('time_format').value=s.use_24h?'24':'12';$('temperature_unit').value=s.fahrenheit?'F':'C';$('weather_text').checked=s.weather_text;$('day_bar').checked=s.day_bar;for(const id of ranges)$(id+'_v').textContent=$(id).value;updateThemeOptions();$('version').textContent='Firmware '+s.firmware+(s.preview_active?' • preview active':'');if(s.ota_slot_bytes)$('otaLimit').textContent='max '+(s.ota_slot_bytes/1048576).toFixed(2)+' MB'}catch(e){msg('settingsMsg','Could not load settings: '+e.message)}}
function fmtUptime(sec){sec=Math.max(0,Number(sec)||0);const d=Math.floor(sec/86400);const h=Math.floor((sec%86400)/3600);const m=Math.floor((sec%3600)/60);return (d?d+'d ':'')+h+'h '+m+'m'}
async function loadStatus(){try{const s=await apiJson('/api/status');$('ip').textContent=s.ip||'No IP';$('wifiStatus').textContent=s.wifi?'OK':'Offline';$('bridgeStatus').textContent=s.bridge?'OK':'No';$('timeStatus').textContent=s.time_valid?(s.time_source||'OK'):'No time';$('rssi').textContent=s.wifi?(s.rssi+' dBm'):'—';$('heap').textContent=Math.round(s.free_heap/1024)+' KB';$('largest').textContent=Math.round(s.largest_block/1024)+' KB';$('uptime').textContent=fmtUptime(s.uptime_sec);$('themeStatus').textContent=s.theme_name||'—';$('weather').textContent=s.weather||'—';$('event').textContent=s.next_event||'—';$('videoTest').textContent=s.video_test_active?((s.video_test||'TEST')+' '+(s.video_test_remaining_sec||0)+'s'):'None';if(s.ota_slot_bytes)$('otaLimit').textContent='max '+(s.ota_slot_bytes/1048576).toFixed(2)+' MB'}catch(e){msg('actionMsg','Status failed: '+e.message)}}
$('theme').addEventListener('change',updateThemeOptions);
$('settingsForm').addEventListener('submit',async e=>{e.preventDefault();try{const j=await post('/api/save',formBody(false));msg('settingsMsg',j.message||'Saved');await loadSettings();await loadStatus()}catch(e){msg('settingsMsg',e.message)}});
$('previewBtn').addEventListener('click',async()=>{try{const j=await post('/api/preview',formBody(true));msg('settingsMsg',j.message||'Preview active for 60 seconds');await loadSettings()}catch(e){msg('settingsMsg',e.message)}});
$('revertBtn').addEventListener('click',async()=>{try{const j=await post('/api/revert','');msg('settingsMsg',j.message||'Preview reverted');await loadSettings()}catch(e){msg('settingsMsg',e.message)}});
$('defaultsBtn').addEventListener('click',async()=>{if(!confirm('Restore all clock settings to firmware defaults? WiFi credentials will be kept.'))return;try{const j=await post('/api/defaults','');msg('settingsMsg',j.message||'Defaults restored');await loadSettings();await loadStatus()}catch(e){msg('settingsMsg',e.message)}});
$('refreshStatusBtn').addEventListener('click',loadStatus);
$('refreshDataBtn').addEventListener('click',async()=>{try{const j=await post('/api/refresh','');msg('actionMsg',j.message||'Refresh queued')}catch(e){msg('actionMsg',e.message)}});
$('diagBtn').addEventListener('click',async()=>{try{const j=await post('/api/diagnostics','');msg('actionMsg',j.message||'Diagnostics toggled')}catch(e){msg('actionMsg',e.message)}});
async function startVideoTest(mode){try{const j=await post('/api/video-test','mode='+encodeURIComponent(mode));msg('actionMsg',j.message||'Video test queued')}catch(e){msg('actionMsg',e.message)}}
$('paletteBtn').addEventListener('click',()=>startVideoTest('palette'));
$('phaseBtn').addEventListener('click',()=>startVideoTest('phase'));
$('freezeBtn').addEventListener('click',()=>startVideoTest('freeze'));
$('renderOnlyBtn').addEventListener('click',()=>startVideoTest('render'));
$('swapOnlyBtn').addEventListener('click',()=>startVideoTest('swap'));
$('wifiOffBtn').addEventListener('click',()=>{msg('actionMsg','Starting WiFi-off test. This page will disconnect for about 30 seconds.');startVideoTest('wifi')});
$('githubCheckBtn').addEventListener('click',async()=>{
 const btn=$('githubCheckBtn');btn.disabled=true;$('firmwareBtn').disabled=true;
 msg('githubMsg','Entering update mode...');
 try {
  await apiJson('/api/github/maintenance',{method:'POST',headers:{'X-CRT-OTA':'1'}});
  sessionStorage.setItem('crt-github-check','1');
  for(let i=0;i<40;i++){
   await new Promise(resolve=>setTimeout(resolve,1500));
   try{const mode=await fetch('/api/github/mode',{cache:'no-store'});if(mode.ok){location.replace('/');return}}catch(e){}
  }
  msg('githubMsg','Reopen the clock page to continue in update mode.');
 }catch(e){msg('githubMsg',e.message)}
 btn.disabled=false;$('firmwareBtn').disabled=false;
});
$('firmwareBtn').addEventListener('click',()=>{
 const file=$('firmwareFile').files&&$('firmwareFile').files[0];
 if(!file){msg('firmwareMsg','Choose firmware.bin first.');return}
 if(!file.name.toLowerCase().endsWith('.bin')){msg('firmwareMsg','Please choose a .bin firmware image.');return}
 if(!confirm('Install '+file.name+' and restart the clock?'))return;
 const fd=new FormData();fd.append('firmware',file,file.name);
 const xhr=new XMLHttpRequest();
 const btn=$('firmwareBtn'),bar=$('firmwareProgress');btn.disabled=true;bar.hidden=false;bar.value=0;msg('firmwareMsg','Uploading… keep power connected.');
 xhr.upload.addEventListener('progress',e=>{if(e.lengthComputable)bar.value=Math.round((e.loaded/e.total)*100)});
 xhr.addEventListener('load',()=>{let j={};try{j=JSON.parse(xhr.responseText||'{}')}catch(_){j={ok:false,message:'Invalid response from clock'}};if(xhr.status>=200&&xhr.status<300&&j.ok!==false){bar.value=100;msg('firmwareMsg',j.message||'Firmware accepted. Restarting…');setTimeout(()=>location.reload(),8000)}else{btn.disabled=false;msg('firmwareMsg',j.message||('Firmware update failed (HTTP '+xhr.status+')'))}});
 xhr.addEventListener('error',()=>{btn.disabled=false;msg('firmwareMsg','Upload connection failed. The existing firmware should remain active.')});
 xhr.open('POST','/api/firmware');xhr.send(fd);
});
$('restartBtn').addEventListener('click',async()=>{if(!confirm('Restart the CRT clock?'))return;try{const j=await post('/api/restart','');msg('actionMsg',j.message||'Restarting…')}catch(e){msg('actionMsg',e.message)}});
loadThemes().then(loadSettings).then(loadStatus);})();
</script></body></html>
)HTML";
