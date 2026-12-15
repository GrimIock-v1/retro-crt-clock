#pragma once

#include <stdint.h>
#include <math.h>
#include <string.h>
#include <stdio.h>
#include "arcade_bitmap_font.h"
#include "weather_icon_bitmaps.h"
#include "split_flap_font.h"
#include "moonlit_cabin_art.h"
#include "artwork_theme_registry.h"

#if defined(__GNUC__)
#define RETRO_INLINE inline __attribute__((always_inline))
#else
#define RETRO_INLINE inline
#endif

namespace retro {

static constexpr int SCREEN_W = 336;
static constexpr int SCREEN_H = 240;
static constexpr int SAFE_LEFT = 12;
static constexpr int SAFE_RIGHT = 324;
static constexpr int SAFE_TOP = 9;
static constexpr int SAFE_BOTTOM = 232;
static constexpr int MOON_RADIUS = 13;
static constexpr int FAR_BUILDING_COUNT = 22;
static constexpr int MID_BUILDING_COUNT = 2;
static constexpr int NEAR_BUILDING_COUNT = 16;

// Fixed-point text scales used by the hot rendering path. 256 == 1.0x.
static constexpr uint16_t SCALE_090 = 230;
static constexpr uint16_t SCALE_100 = 256;
static constexpr uint16_t SCALE_115 = 294;
static constexpr uint16_t SCALE_135 = 346;
static constexpr uint16_t SCALE_155 = 397;
static constexpr uint16_t SCALE_165 = 422;
static constexpr uint16_t SCALE_200 = 512;
static constexpr uint16_t SCALE_215 = 550;
static constexpr uint16_t SCALE_240 = 614;

static constexpr uint32_t BURNIN_DRIFT_STEP_SECONDS = 30U * 60U;

enum Condition : uint8_t {
    CONDITION_SUN = 0,
    CONDITION_CLOUD = 1,
    CONDITION_RAIN = 2,
    CONDITION_SNOW = 3,
    CONDITION_UNKNOWN = 4,
    CONDITION_THUNDER = 5,
    CONDITION_FOG = 6,
    CONDITION_WIND = 7,
    CONDITION_PARTLY = 8,
    CONDITION_CLEAR_NIGHT = 9,
    CONDITION_DRIZZLE = 10,
    CONDITION_STORM = 11
};

enum ClockTheme : uint8_t {
    THEME_CITY = 0,
    // ID 1 was the removed Daylight theme. Keep the numeric slot reserved so
    // previously persisted theme IDs never shift to a different design.
    THEME_DAYLIGHT_RESERVED = 1,
    THEME_RPG = 2,
    THEME_DIGITAL_RAIN = 3,
    THEME_MOONLIT_CABIN = 4,
    THEME_FLIP_CLOCK = 5
};

RETRO_INLINE const artwork_theme::Asset* artworkTheme(uint8_t theme) {
    return artwork_registry::find(theme);
}

RETRO_INLINE bool isArtworkTheme(uint8_t theme) {
    return theme == THEME_MOONLIT_CABIN || artworkTheme(theme) != nullptr;
}

RETRO_INLINE bool isValidTheme(uint8_t theme) {
    return theme == THEME_CITY ||
           theme == THEME_RPG ||
           theme == THEME_DIGITAL_RAIN ||
           theme == THEME_MOONLIT_CABIN ||
           theme == THEME_FLIP_CLOCK ||
           artworkTheme(theme) != nullptr;
}

RETRO_INLINE bool themeUsesColor(uint8_t theme) {
    if (theme == THEME_MOONLIT_CABIN) return true;
    const artwork_theme::Asset* asset = artworkTheme(theme);
    return asset ? asset->usesColor != 0 : false;
}

RETRO_INLINE uint8_t themeBurstPhase(uint8_t theme) {
    if (theme == THEME_MOONLIT_CABIN) return 2;
    const artwork_theme::Asset* asset = artworkTheme(theme);
    return asset ? (asset->burstPhaseQuarters & 3U) : 0;
}

RETRO_INLINE const char* themeName(uint8_t theme) {
    switch (theme) {
        case THEME_RPG: return "Retro RPG";
        case THEME_DIGITAL_RAIN: return "Digital Rain";
        case THEME_MOONLIT_CABIN: return "Moonlit Cabin";
        case THEME_FLIP_CLOCK: return "Split-Flap Board";
        case THEME_CITY: return "Rich Cityscape";
        default: {
            const artwork_theme::Asset* asset = artworkTheme(theme);
            return asset ? asset->name : "Rich Cityscape";
        }
    }
}

struct SceneData {
    bool timeValid = false;
    bool timeFromNtp = false;
    int hour12 = 12;
    int hour24 = 0;
    int minute = 0;
    int second = 0;
    bool pm = false;

    int year = 2026;
    int month = 1;
    int day = 1;
    int weekday = 4;
    uint32_t secondsToday = 0;

    bool weatherValid = false;
    bool weatherFresh = false;
    int tempC10 = 0;
    Condition condition = CONDITION_UNKNOWN;

    bool calendarValid = false;
    bool calendarFresh = false;
    bool nextEventValid = false;
    char nextEventDay[10] = "";
    char nextEventTime[16] = "--:--";

    bool sunValid = false;
    uint16_t sunriseMinute = 8 * 60;
    uint16_t sunsetMinute = 18 * 60;

    // User-adjustable display settings. Defaults match the current design.
    uint8_t driftPixels = 1;          // 0..5
    uint16_t driftIntervalMinutes = 30; // 1..120
    uint8_t nightBrightnessPct = 75;  // 10..100
    uint8_t clockBrightnessPct = 100; // 25..100
    uint8_t backgroundBrightnessPct = 100; // Cityscape brightness, 0..100
    uint8_t rainBrightnessPct = 100;       // Digital Rain brightness, 0..100
    uint8_t cabinBrightnessPct = 100;      // Moonlit Cabin scenery, 0..100
    uint8_t cabinTwinkle = 2;              // 0=off, 1=low, 2=normal
    uint8_t cabinGlow = 2;                 // 0=off, 1=low, 2=normal
    bool use24Hour = false;
    bool fahrenheit = false;
    bool showWeatherText = true;
    bool showDayBar = true;
    uint8_t citySpeed = 2; // 0=off, 1=slow, 2=normal, 3=fast
    uint8_t rainSpeed = 2; // 0=off, 1=slow, 2=normal, 3=fast
    uint8_t flapSpeed = 2; // 0=off, 1=slow, 2=normal, 3=fast
    uint8_t theme = THEME_CITY;

    uint32_t frameMs = 0;
    bool wifiConnected = true;
    bool bridgeReachable = false;
    bool bridgeCompatible = true;
    bool diagnosticsMode = false;
    uint8_t wifiResetPercent = 0;

    uint32_t diagFreeHeap = 0;
    uint32_t diagLargestHeap = 0;
    uint16_t diagHttpTests = 0;
    uint16_t diagHttpTarget = 0;
    uint16_t diagHttpOk = 0;
    uint16_t diagHttpFail = 0;
    uint32_t diagHttpLastMs = 0;
    uint32_t diagHttpMaxMs = 0;
    int16_t diagRssi = -127;
    char diagIp[16] = "--";
    const char* diagFirmwareVersion = "--";
    bool diagWifiStressActive = false;
};

struct Building {
    uint8_t width = 20;
    uint8_t height = 40;
    uint8_t roof = 0;
    uint8_t windowStyle = 0;
    uint8_t detail = 0;
    uint32_t seed = 1;
};

struct MoonCache {
    int dateKey = -1;
    int8_t diskLeft[MOON_RADIUS * 2 + 1] = {0};
    uint8_t diskWidth[MOON_RADIUS * 2 + 1] = {0};
    int8_t litLeft[MOON_RADIUS * 2 + 1] = {0};
    uint8_t litWidth[MOON_RADIUS * 2 + 1] = {0};
};

struct TextCache {
    int dateKey = -1;
    char dateText[20] = "--- --- --";

    int tempKey = INT32_MIN;
    bool weatherValidKey = false;
    bool fahrenheitKey = false;
    char tempText[12] = "--";
    char tempUnit = 'C';

    bool calendarValidKey = false;
    bool nextEventValidKey = false;
    char eventDayKey[10] = "";
    char eventTimeKey[16] = "";
    char eventText[28] = "NO CAL";
    int eventTextWidth = 0;
};

// Fixed-size animation history; no sprite buffers, allocation or tasks.
static constexpr uint16_t FLAP_STAGGER_MS=24;
static constexpr uint16_t FLAP_MAX_STAGGER_MS=4*FLAP_STAGGER_MS;
inline uint16_t flapDuration(uint8_t speed) {
    return speed==1?800:speed==2?560:speed==3?360:0;
}
struct FlapStripState {
    char before[24]={};
    char target[24]={};
    uint32_t started=0;
    int16_t layout=0;
    uint16_t duration=0;
    bool initialized=false;
    bool moving=false;

    void reset() { initialized=false; moving=false; }
    void update(const char* text,int16_t layoutKey,uint32_t now,uint8_t speed) {
        const uint16_t nextDuration=flapDuration(speed);
        if(!initialized || layout!=layoutKey || !nextDuration) {
            snprintf(target,sizeof(target),"%s",text);
            memcpy(before,target,sizeof(target));
            layout=layoutKey; initialized=true; moving=false; duration=nextDuration;
            return;
        }
        if(strcmp(target,text)!=0) {
            memcpy(before,target,sizeof(target));
            snprintf(target,sizeof(target),"%s",text);
            started=now; duration=nextDuration; moving=true;
        }
        if(moving && uint32_t(now-started)>=uint32_t(duration)+FLAP_MAX_STAGGER_MS)
            moving=false;
    }
    // 0..255, where 255 is the settled target. Stagger adjacent cells
    // by up to 96 ms, not by their full index, to bound render time.
    uint8_t phase(unsigned i,uint32_t now) const {
        if(!moving || before[i]==target[i]) return 255;
        const uint32_t age=now-started, delay=(i%5)*FLAP_STAGGER_MS;
        if(age<=delay) return 0;
        if(age-delay>=duration) return 255;
        return uint8_t((age-delay)*255U/duration);
    }
};
struct FlapAnimation {
    FlapStripState strips[7];
    void reset() { for(auto& s:strips) s.reset(); }
    bool active() const {
        for(const auto& s:strips) if(s.moving) return true;
        return false;
    }
};

struct SceneCache {
    bool initialized = false;
    Building farBuildings[FAR_BUILDING_COUNT];
    Building midBuildings[MID_BUILDING_COUNT];
    Building nearBuildings[NEAR_BUILDING_COUNT];
    int farPeriod = 0;
    int midPeriod = 0;
    int nearPeriod = 0;
    MoonCache moon;
    TextCache text;
    FlapAnimation flap;
};

// Press Start 2P uses an 8x8 fixed cell. The actual visible uppercase and
// digit forms occupy seven rows, matching the original arcade bitmap source.
RETRO_INLINE const uint8_t* glyphFor(char c) {
    return arcadefont::glyph(c);
}

RETRO_INLINE int fxRound(int value256) {
    return (value256 + 128) >> 8;
}

RETRO_INLINE uint16_t scale256(float scale) {
    int v = (int)lroundf(scale * 256.0f);
    if (v < 64) v = 64;
    if (v > 2048) v = 2048;
    return (uint16_t)v;
}

RETRO_INLINE uint32_t mix32(uint32_t x) {
    x ^= x >> 16;
    x *= 0x7feb352dU;
    x ^= x >> 15;
    x *= 0x846ca68bU;
    x ^= x >> 16;
    return x;
}

RETRO_INLINE int clampInt(int v, int lo, int hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

template <size_t N>
RETRO_INLINE void copyText(char (&dst)[N], const char* src) {
    if (!src) src = "";
    snprintf(dst, N, "%s", src);
}

template <typename G>
RETRO_INLINE void fill(G& g, int x, int y, int w, int h, uint8_t c) {
    if (w <= 0 || h <= 0) return;
    g.fillRect(x, y, w, h, c);
}

template <typename G>
RETRO_INLINE void pixel(G& g, int x, int y, uint8_t c) {
    g.pixel(x, y, c);
}

template <typename G>
RETRO_INLINE void rect(G& g, int x, int y, int w, int h, uint8_t c, int t = 1) {
    fill(g, x, y, w, t, c);
    fill(g, x, y + h - t, w, t, c);
    fill(g, x, y, t, h, c);
    fill(g, x + w - t, y, t, h, c);
}

template <typename G>
RETRO_INLINE void drawGlyphFx(G& g, int x, int y, char ch, uint16_t s256, uint8_t c, int bold = 0) {
    const uint8_t* rows = glyphFor(ch);
    for (int row = 0; row < 8; ++row) {
        const int y0 = y + fxRound(row * s256);
        const int y1 = y + fxRound((row + 1) * s256) - 1;
        if (rows[row] == 0) continue;
        for (int col = 0; col < 8; ++col) {
            if ((rows[row] & (uint8_t)(0x80U >> col)) == 0) continue;
            const int x0 = x + fxRound(col * s256);
            const int x1 = x + fxRound((col + 1) * s256) - 1 + bold;
            fill(g, x0, y0, x1 - x0 + 1, y1 - y0 + 1, c);
        }
    }
}

template <typename G>
RETRO_INLINE void drawGlyph(G& g, int x, int y, char ch, float scale, uint8_t c, int bold = 0) {
    drawGlyphFx(g, x, y, ch, scale256(scale), c, bold);
}

RETRO_INLINE int charAdvanceFx(uint16_t s256, int bold = 0) {
    return fxRound(8 * s256) + bold;
}

RETRO_INLINE int textWidthFx(const char* s, uint16_t s256, int bold = 0) {
    const int n = (int)strlen(s);
    if (n <= 0) return 0;
    return n * charAdvanceFx(s256, bold);
}

RETRO_INLINE int textWidth(const char* s, float scale, int bold = 0) {
    return textWidthFx(s, scale256(scale), bold);
}

template <typename G>
RETRO_INLINE void drawTextFx(G& g, int x, int y, const char* s, uint16_t s256, uint8_t c, int bold = 0) {
    int cx = x;
    const int advance = charAdvanceFx(s256, bold);
    while (*s) {
        drawGlyphFx(g, cx, y, *s, s256, c, bold);
        cx += advance;
        ++s;
    }
}

template <typename G>
RETRO_INLINE void drawText(G& g, int x, int y, const char* s, float scale, uint8_t c, int bold = 0) {
    drawTextFx(g, x, y, s, scale256(scale), c, bold);
}

template <typename G>
RETRO_INLINE void drawClock(G& g, int xOffset, int yOffset,
                            int hour12, int hour24, int minute, int second,
                            bool pm, bool use24Hour, uint8_t c) {
    char timeText[8];
    if (use24Hour) {
        snprintf(timeText, sizeof(timeText), "%02d%c%02d",
                 hour24, ((second & 1) == 0) ? ':' : ' ', minute);
    } else {
        snprintf(timeText, sizeof(timeText), "%d%c%02d",
                 hour12, ((second & 1) == 0) ? ':' : ' ', minute);
    }

    const uint16_t timeScale = 1664; // 6.5x
    const int timeW = textWidthFx(timeText, timeScale);
    const int timeX = (SCREEN_W - timeW) / 2 + xOffset;
    const int timeY = 94 + yOffset;

    drawTextFx(g, timeX, timeY, timeText, timeScale, c, 0);

    if (!use24Hour) {
        const uint16_t suffixScale = SCALE_155;
        const int suffixX = timeX + timeW + 3;
        drawTextFx(g, suffixX, timeY + 33, pm ? "PM" : "AM",
                   suffixScale, c > 15 ? c - 15 : c, 0);
    }
}

template <typename G>
RETRO_INLINE void drawSyncClock(G& g, uint8_t c) {
    const char* syncClock = "--:--";
    const uint16_t timeScale = 1664;
    const int w = textWidthFx(syncClock, timeScale);
    drawTextFx(g, (SCREEN_W - w) / 2, 94, syncClock, timeScale, c, 0);
}

template <typename G>
RETRO_INLINE void drawBitmapIcon(G& g, int x, int y, const WeatherIconBitmap& icon, uint8_t c) {
    for (int row = 0; row < icon.h; ++row) {
        const uint32_t bits = icon.rows[row];
        for (int col = 0; col < icon.w; ++col) {
            if (bits & (1UL << (icon.w - 1 - col))) pixel(g, x + col, y + row, c);
        }
    }
}

template <typename G>
RETRO_INLINE void drawBitmapIconScaled110(G& g, int x, int y, const WeatherIconBitmap& icon, uint8_t c) {
    // Slightly enlarge the icon with a nearest-neighbor 110% style scale so it
    // reads a bit better on the CRT without turning into a chunky 2x sprite.
    const int scaledW = (icon.w * 11 + 9) / 10;
    const int scaledH = (icon.h * 11 + 9) / 10;
    for (int sy = 0; sy < scaledH; ++sy) {
        const int row = (sy * icon.h) / scaledH;
        const uint32_t bits = icon.rows[row];
        for (int sx = 0; sx < scaledW; ++sx) {
            const int col = (sx * icon.w) / scaledW;
            if (bits & (1UL << (icon.w - 1 - col))) pixel(g, x + sx, y + sy, c);
        }
    }
}

template <typename G>
RETRO_INLINE void drawWeatherIcon(G& g, int x, int y, Condition condition, uint8_t hi) {
    const WeatherIconBitmap* icon = &ICON_UNKNOWN;
    switch (condition) {
        case CONDITION_SUN: icon = &ICON_SUN; break;
        case CONDITION_CLOUD: icon = &ICON_CLOUD; break;
        case CONDITION_RAIN: icon = &ICON_RAIN_HEAVY; break;
        case CONDITION_SNOW: icon = &ICON_SNOW; break;
        case CONDITION_THUNDER: icon = &ICON_THUNDER; break;
        case CONDITION_FOG: icon = &ICON_FOG; break;
        case CONDITION_WIND: icon = &ICON_WIND; break;
        case CONDITION_PARTLY: icon = &ICON_PARTLY; break;
        case CONDITION_CLEAR_NIGHT: icon = &ICON_NIGHT; break;
        case CONDITION_DRIZZLE: icon = &ICON_DRIZZLE; break;
        case CONDITION_STORM: icon = &ICON_STORM; break;
        default: icon = &ICON_UNKNOWN; break;
    }
    drawBitmapIconScaled110(g, x, y, *icon, hi);
}

RETRO_INLINE const char* conditionLabel(Condition condition) {
    switch (condition) {
        case CONDITION_SUN: return "SUNNY";
        case CONDITION_CLOUD: return "CLOUDY";
        case CONDITION_RAIN: return "RAINY";
        case CONDITION_SNOW: return "SNOWY";
        case CONDITION_THUNDER: return "THUNDER";
        case CONDITION_FOG: return "FOGGY";
        case CONDITION_WIND: return "WINDY";
        case CONDITION_PARTLY: return "PARTLY";
        case CONDITION_CLEAR_NIGHT: return "CLEAR";
        case CONDITION_DRIZZLE: return "DRIZZLE";
        case CONDITION_STORM: return "STORMY";
        default: return "WEATHER";
    }
}

template <typename G>
RETRO_INLINE void drawWeatherDescriptor(G& g, int x, int y, Condition condition, uint8_t c) {
    const char* label = conditionLabel(condition);
    drawTextFx(g, x, y, label, SCALE_090, c, 0);
}

template <typename G>
RETRO_INLINE void drawTemperatureCached(G& g, int xRight, int y, const char* number, char unit, uint8_t c) {
    const uint16_t sc = SCALE_135;
    const int numW = textWidthFx(number, sc);
    char unitText[2] = {unit, 0};
    const int unitW = textWidthFx(unitText, sc);
    const int degreeW = 9;
    int x = xRight - (numW + degreeW + unitW);

    drawTextFx(g, x, y, number, sc, c, 0);
    x += numW;
    rect(g, x + 1, y + 1, 6, 6, c > 5 ? c - 5 : c, 2);
    x += degreeW;
    drawTextFx(g, x, y, unitText, sc, c, 0);
}

RETRO_INLINE const char* weekdayName(int weekday) {
    static const char* names[] = {"SUN","MON","TUE","WED","THU","FRI","SAT"};
    if (weekday < 0 || weekday > 6) return "---";
    return names[weekday];
}

RETRO_INLINE const char* monthName(int month) {
    static const char* names[] = {"---","JAN","FEB","MAR","APR","MAY","JUN","JUL","AUG","SEP","OCT","NOV","DEC"};
    if (month < 1 || month > 12) return "---";
    return names[month];
}

RETRO_INLINE int roundedTempC(int tempC10) {
    if (tempC10 >= 0) return (tempC10 + 5) / 10;
    return -(((-tempC10) + 5) / 10);
}

RETRO_INLINE int roundedTempF(int tempC10) {
    const int tempF10 = (tempC10 * 9) / 5 + 320;
    if (tempF10 >= 0) return (tempF10 + 5) / 10;
    return -(((-tempF10) + 5) / 10);
}

RETRO_INLINE double julianDay(int year, int month, int day) {
    if (month <= 2) {
        year -= 1;
        month += 12;
    }
    int A = year / 100;
    int B = 2 - A + A / 4;
    return floor(365.25 * (year + 4716))
         + floor(30.6001 * (month + 1))
         + day + B - 1524.5 + 0.5;
}

RETRO_INLINE float moonPhaseForDate(int year, int month, int day) {
    constexpr double SYNODIC = 29.530588853;
    double age = (julianDay(year, month, day) - 2451550.1) / SYNODIC;
    double p = age - floor(age);
    if (p < 0.0) p += 1.0;
    return (float)p;
}

RETRO_INLINE void prepareMoonCache(MoonCache& moon, int year, int month, int day) {
    const int key = year * 10000 + month * 100 + day;
    if (moon.dateKey == key) return;

    const float phase = moonPhaseForDate(year, month, day);
    const float theta = 2.0f * 3.14159265358979323846f * phase;
    const float widthFactor = 1.0f - cosf(theta);
    const bool waxing = phase < 0.5f;

    for (int i = 0; i < MOON_RADIUS * 2 + 1; ++i) {
        const int dy = i - MOON_RADIUS;
        const float rr = (float)(MOON_RADIUS * MOON_RADIUS - dy * dy);
        if (rr < 0.0f) {
            moon.diskLeft[i] = 0;
            moon.diskWidth[i] = 0;
            moon.litLeft[i] = 0;
            moon.litWidth[i] = 0;
            continue;
        }
        const int xr = (int)floorf(sqrtf(rr));
        const int diskSpan = xr * 2 + 1;
        int litSpan = (int)lroundf(xr * widthFactor);
        if (widthFactor > 1.999f) litSpan = diskSpan;
        litSpan = clampInt(litSpan, 0, diskSpan);

        moon.diskLeft[i] = (int8_t)-xr;
        moon.diskWidth[i] = (uint8_t)diskSpan;
        moon.litLeft[i] = (int8_t)(waxing ? (xr - litSpan + 1) : -xr);
        moon.litWidth[i] = (uint8_t)litSpan;
    }
    moon.dateKey = key;
}

RETRO_INLINE void prepareBuildings(SceneCache& cache) {
    if (cache.initialized) return;

    // V3.10: simplify to two meaningful skyline layers rather than three bland ones.
    // The distant layer carries the tall silhouette; the foreground layer carries most
    // of the detail, lights, and personality.
    cache.farPeriod = 0;
    for (int i = 0; i < FAR_BUILDING_COUNT; ++i) {
        uint32_t h = mix32(0x514E1D2BU ^ (uint32_t)i * 2654435761U);
        Building& b = cache.farBuildings[i];
        b.width = 11 + (h & 11U);
        b.height = 92 + ((h >> 6) % 74U);
        b.roof = (h >> 13) % 7U;
        b.windowStyle = (h >> 17) % 4U;
        b.detail = (h >> 22) & 7U;
        b.seed = h;
        cache.farPeriod += b.width + 3;
    }

    // Mid layer intentionally unused in the richer two-layer design, but keep a
    // harmless cached definition so existing simulator tests still validate the
    // scene cache structure.
    cache.midPeriod = 0;
    for (int i = 0; i < MID_BUILDING_COUNT; ++i) {
        Building& b = cache.midBuildings[i];
        b.width = 180;
        b.height = 1;
        b.roof = 0;
        b.windowStyle = 0;
        b.detail = 0;
        b.seed = 1;
        cache.midPeriod += b.width + 4;
    }

    cache.nearPeriod = 0;
    for (int i = 0; i < NEAR_BUILDING_COUNT; ++i) {
        uint32_t h = mix32(0x9E3779B9U ^ (uint32_t)i * 2246822519U);
        Building& b = cache.nearBuildings[i];
        b.width = 16 + (h & 13U);
        b.height = 48 + ((h >> 5) % 72U);
        b.roof = (h >> 12) % 7U;
        b.windowStyle = (h >> 16) % 5U;
        b.detail = (h >> 21) & 15U;
        b.seed = h;
        cache.nearPeriod += b.width + 4;
    }

    cache.initialized = true;
}

RETRO_INLINE void prepareTextCache(TextCache& text, const SceneData& d) {
    if (d.timeValid) {
        const int dateKey = d.year * 10000 + d.month * 100 + d.day;
        if (text.dateKey != dateKey) {
            snprintf(text.dateText, sizeof(text.dateText), "%s %s %d",
                     weekdayName(d.weekday), monthName(d.month), d.day);
            text.dateKey = dateKey;
        }
    }

    if (text.tempKey != d.tempC10 || text.weatherValidKey != d.weatherValid ||
        text.fahrenheitKey != d.fahrenheit) {
        if (d.weatherValid) {
            const int shown = d.fahrenheit ? roundedTempF(d.tempC10) : roundedTempC(d.tempC10);
            snprintf(text.tempText, sizeof(text.tempText), "%d", shown);
        } else {
            copyText(text.tempText, "--");
        }
        text.tempUnit = d.fahrenheit ? 'F' : 'C';
        text.tempKey = d.tempC10;
        text.weatherValidKey = d.weatherValid;
        text.fahrenheitKey = d.fahrenheit;
    }

    if (text.calendarValidKey != d.calendarValid ||
        text.nextEventValidKey != d.nextEventValid ||
        strcmp(text.eventDayKey, d.nextEventDay) != 0 ||
        strcmp(text.eventTimeKey, d.nextEventTime) != 0) {

        if (!d.calendarValid) {
            copyText(text.eventText, "NO CAL");
        } else if (!d.nextEventValid) {
            copyText(text.eventText, "NONE");
        } else if (d.nextEventDay[0]) {
            snprintf(text.eventText, sizeof(text.eventText), "%s %s", d.nextEventDay, d.nextEventTime);
        } else {
            copyText(text.eventText, d.nextEventTime);
        }

        copyText(text.eventDayKey, d.nextEventDay);
        copyText(text.eventTimeKey, d.nextEventTime);
        text.calendarValidKey = d.calendarValid;
        text.nextEventValidKey = d.nextEventValid;
        text.eventTextWidth = textWidthFx(text.eventText, SCALE_155);
    }
}

RETRO_INLINE void prepareSceneCache(SceneCache& cache, const SceneData& d) {
    prepareBuildings(cache);
    if (d.timeValid) prepareMoonCache(cache.moon, d.year, d.month, d.day);
    prepareTextCache(cache.text, d);
}

RETRO_INLINE uint8_t fallbackNightLevel(uint32_t secondsToday) {
    const int minute = (int)(secondsToday / 60U);
    if (minute >= 8 * 60 && minute < 18 * 60) return 0;
    if (minute >= 21 * 60 || minute < 5 * 60) return 255;
    if (minute >= 18 * 60) return (uint8_t)(((minute - 18 * 60) * 255) / (3 * 60));
    return (uint8_t)(((8 * 60 - minute) * 255) / (3 * 60));
}

RETRO_INLINE uint8_t nightLevel(const SceneData& d) {
    if (!d.timeValid) return 180;
    if (!d.sunValid || d.sunriseMinute >= d.sunsetMinute) {
        return fallbackNightLevel(d.secondsToday);
    }

    const int minute = (int)(d.secondsToday / 60U);
    const int sunrise = d.sunriseMinute;
    const int sunset = d.sunsetMinute;
    const int dawnStart = clampInt(sunrise - 60, 0, 1439);
    const int dayStart = clampInt(sunrise + 30, 0, 1439);
    const int duskStart = clampInt(sunset - 30, 0, 1439);
    const int nightStart = clampInt(sunset + 60, 0, 1439);

    if (minute < dawnStart || minute >= nightStart) return 255;
    if (minute >= dayStart && minute < duskStart) return 0;
    if (minute < dayStart) {
        const int span = dayStart - dawnStart;
        return (uint8_t)(255 - ((minute - dawnStart) * 255) / (span > 0 ? span : 1));
    }
    const int span = nightStart - duskStart;
    return (uint8_t)(((minute - duskStart) * 255) / (span > 0 ? span : 1));
}

RETRO_INLINE uint8_t scaleLuma(uint8_t base, uint8_t pct) {
    if (pct > 100) pct = 100;
    return (uint8_t)(((uint16_t)base * pct + 50U) / 100U);
}

RETRO_INLINE uint8_t dimForNight(uint8_t base, uint8_t night, uint8_t nightPct = 75) {
    if (nightPct < 10) nightPct = 10;
    if (nightPct > 100) nightPct = 100;
    // Linearly interpolate from 100% in daytime to the configured minimum at full night.
    const uint16_t range = (uint16_t)(100 - nightPct);
    const uint16_t pct = (uint16_t)(100 - ((uint32_t)range * night) / 255U);
    return scaleLuma(base, (uint8_t)pct);
}

RETRO_INLINE void burnInDrift(const SceneData& d, int& dx, int& dy) {
    static const int8_t driftX[9] = {0, 0, 1, 1, 0, 0, -1, -1, 0};
    static const int8_t driftY[9] = {0, 0, 0, 1, 1, 0, 0, -1, -1};
    if (!d.timeValid || d.driftPixels == 0) {
        dx = 0;
        dy = 0;
        return;
    }
    const uint32_t interval = (uint32_t)clampInt((int)d.driftIntervalMinutes, 1, 120) * 60U;
    const uint32_t slot = (d.secondsToday / interval) % 9U;
    const int pixels = clampInt((int)d.driftPixels, 0, 5);
    dx = driftX[slot] * pixels;
    dy = driftY[slot] * pixels;
}

template <typename G>
RETRO_INLINE void drawBuilding(G& g, int x, int groundY, const Building& b,
                               uint8_t bodyLum, uint8_t windowLum,
                               uint32_t flickerBucket, bool sparseWindows,
                               bool extendToBottom) {
    const int y = groundY - b.height;
    const int bodyHeight = extendToBottom ? (SCREEN_H - y) : b.height;
    fill(g, x, y, b.width, bodyHeight, bodyLum);

    const uint8_t roofLum = bodyLum < 62 ? (uint8_t)(bodyLum + 2) : bodyLum;
    switch (b.roof % 7U) {
        case 0: // antenna cluster
            if (b.height > 70) {
                fill(g, x + b.width / 2, y - 10, 1, 10, roofLum);
                if (b.width > 12) fill(g, x + b.width / 2 - 3, y - 6, 1, 6, roofLum);
                if (b.width > 15) fill(g, x + b.width / 2 + 3, y - 4, 1, 4, roofLum);
                pixel(g, x + b.width / 2, y - 11, roofLum);
            }
            break;
        case 1: // mechanical penthouse
            if (b.width > 12) fill(g, x + 3, y - 4, b.width - 6, 4, roofLum);
            break;
        case 2: // water tower
            if (b.width > 14) {
                fill(g, x + b.width / 2 - 3, y - 6, 7, 4, roofLum);
                fill(g, x + b.width / 2 - 2, y - 2, 1, 2, roofLum);
                fill(g, x + b.width / 2 + 2, y - 2, 1, 2, roofLum);
            }
            break;
        case 3: // stepped roof
            fill(g, x + 2, y - 2, b.width - 4, 2, roofLum);
            if (b.width > 10) fill(g, x + 4, y - 4, b.width - 8, 2, roofLum);
            break;
        case 4: // billboard
            if (b.width > 16) {
                fill(g, x + 2, y - 7, b.width - 4, 4, roofLum);
                fill(g, x + 4, y - 3, 1, 3, roofLum);
                fill(g, x + b.width - 5, y - 3, 1, 3, roofLum);
            }
            break;
        case 5: // spire
            if (b.height > 80) {
                fill(g, x + b.width / 2, y - 12, 1, 12, roofLum);
                fill(g, x + b.width / 2 - 1, y - 8, 3, 1, roofLum);
            }
            break;
        default: // rail + hvac
            if (b.width > 10) {
                fill(g, x + 1, y - 1, b.width - 2, 1, roofLum);
                fill(g, x + 3, y - 4, 4, 3, roofLum);
                if (b.width > 18) fill(g, x + b.width - 8, y - 3, 3, 2, roofLum);
            }
            break;
    }

    const int availW = b.width - 6;
    const int cols = availW > 0 ? (availW / 5) : 0;
    const int rows = ((extendToBottom ? bodyHeight : b.height) - 10) / 8;
    int slot = 0;
    for (int ry = 0; ry < rows; ++ry) {
        for (int cx = 0; cx < cols; ++cx, ++slot) {
            const uint32_t h = mix32(b.seed ^ (uint32_t)slot * 3266489917U);
            bool drawWindow = false;
            int wx = x + 3 + cx * 5;
            int wy = y + 5 + ry * 8;
            int ww = 1;
            int wh = 2;
            switch (b.windowStyle % 5U) {
                case 0: // office grid
                    drawWindow = (int)(h % 100U) < (sparseWindows ? 11 : 38);
                    ww = sparseWindows ? 1 : 2;
                    wh = sparseWindows ? 2 : 3;
                    break;
                case 1: // apartment blocks
                    drawWindow = (int)(h % 100U) < (sparseWindows ? 9 : 28);
                    ww = 2;
                    wh = 2;
                    if ((ry & 1) != 0) wx += 1;
                    break;
                case 2: // vertical strips
                    drawWindow = ((cx % 2) == 0) && ((int)(h % 100U) < (sparseWindows ? 18 : 46));
                    ww = 1;
                    wh = 3;
                    break;
                case 3: // sparse upper-floor lights
                    drawWindow = (ry < rows - 2) && ((int)(h % 100U) < (sparseWindows ? 7 : 20));
                    ww = 2;
                    wh = 2;
                    break;
                default: // mixed/random facade
                    drawWindow = (int)(h % 100U) < (sparseWindows ? 14 : 30);
                    ww = ((h >> 9) & 1U) ? 2 : 1;
                    wh = ((h >> 10) & 1U) ? 3 : 2;
                    break;
            }
            if (!drawWindow) continue;

            bool on = true;
            if ((h % 1000U) < 200U) {
                const uint32_t dyn = mix32(h ^ flickerBucket * 668265263U);
                on = (dyn % 100U) < 60U;
            }
            if (!on) continue;
            uint8_t wl = windowLum ? (uint8_t)(windowLum + ((h >> 8) & 3U)) : 0;
            if (wl) fill(g, wx, wy, ww, wh, wl);
        }
    }

    // Small facade details. Keep them restrained so the clock remains dominant.
    if ((b.detail & 1U) && b.width > 18 && b.height > 48) {
        // Tiny sign / billboard band.
        const int sy = y + 14 + (int)((b.seed >> 3) % (unsigned)(b.height > 28 ? (b.height - 28) : 1));
        fill(g, x + 2, sy, b.width - 4, 2, roofLum);
    }
    if ((b.detail & 2U) && b.height > 64) {
        // Aircraft beacon on taller buildings.
        if ((mix32(b.seed ^ flickerBucket) & 3U) != 0U) pixel(g, x + b.width / 2, y - 12, windowLum ? windowLum : roofLum);
    }
    if ((b.detail & 4U) && b.width > 14 && b.height > 55) {
        // Fire-escape / ladder hint.
        const int fx = x + b.width - 3;
        for (int py = y + 10; py < y + (extendToBottom ? bodyHeight - 8 : b.height - 8); py += 12) {
            fill(g, fx, py, 1, 6, roofLum);
            fill(g, fx - 2, py + 3, 3, 1, roofLum);
        }
    }
}

template <typename G, int N>
RETRO_INLINE void drawSkylineLayer(G& g, const Building (&buildings)[N], int period,
                                    int groundY, int scrollPx, int gap,
                                    uint8_t bodyLum, uint8_t windowLum,
                                    uint32_t flickerBucket, bool sparseWindows,
                                    bool extendToBottom) {
    if (period <= 0) return;
    const int offset = scrollPx % period;
    for (int repeat = 0; repeat < 3; ++repeat) {
        int x = repeat * period - offset - period;
        for (int i = 0; i < N; ++i) {
            drawBuilding(g, x, groundY, buildings[i], bodyLum, windowLum,
                         flickerBucket, sparseWindows, extendToBottom);
            x += buildings[i].width + gap;
        }
    }
}

template <typename G>
RETRO_INLINE void drawSceneCloud(G& g, int x, int y, int scale, uint8_t lum) {
    fill(g, x + 2 * scale, y + 2 * scale, 12 * scale, 2 * scale, lum);
    fill(g, x + 5 * scale, y + 1 * scale, 6 * scale, 1 * scale, lum);
    fill(g, x + 7 * scale, y, 3 * scale, 1 * scale, lum);
    fill(g, x + 12 * scale, y + 3 * scale, 5 * scale, 1 * scale, lum);
}

template <typename G>
RETRO_INLINE void drawStars(G& g, uint32_t frameMs, uint8_t bgPct, uint8_t night, uint8_t nightPct) {
    static const uint16_t xs[11] = {28, 62, 91, 132, 157, 188, 216, 248, 271, 301, 319};
    static const uint8_t ys[11] = {38, 57, 29, 49, 20, 35, 62, 28, 50, 36, 67};
    const uint32_t twinkle = frameMs / 3500U;
    for (int i = 0; i < 11; ++i) {
        uint32_t h = mix32((uint32_t)i * 2246822519U ^ twinkle);
        if ((h & 3U) == 0U) continue;
        const uint8_t base = (uint8_t)(7 + ((h >> 4) & 3U));
        const uint8_t lum = dimForNight(scaleLuma(base, bgPct), night, nightPct);
        if (lum) pixel(g, xs[i], ys[i], lum);
    }
}

RETRO_INLINE uint32_t animationFrameMs(uint32_t frameMs, uint8_t speed) {
    switch (speed) {
        case 0: return 0;
        case 1: return frameMs / 2U;
        case 3: return frameMs * 2U;
        default: return frameMs;
    }
}

RETRO_INLINE uint32_t cityFrameMs(const SceneData& d) {
    return animationFrameMs(d.frameMs, d.citySpeed);
}

RETRO_INLINE uint32_t rainFrameMs(const SceneData& d) {
    return animationFrameMs(d.frameMs, d.rainSpeed);
}

template <typename G>
RETRO_INLINE void drawSkyline(G& g, const SceneData& d, const SceneCache& cache) {
    const uint8_t night = nightLevel(d);
    const uint8_t dayLift = (uint8_t)((255U - night) / 85U); // 0..3
    const uint32_t animMs = cityFrameMs(d);
    const uint32_t flickerBucket = animMs / 5200U;
    const uint8_t bgPct = d.backgroundBrightnessPct;

    drawStars(g, animMs, bgPct, night, d.nightBrightnessPct);

    const int cloudA = 332 - (int)((animMs / 3600U) % 430U);
    const int cloudB = 258 - (int)((animMs / 5400U) % 400U);
    const int cloudC = 392 - (int)((animMs / 7600U) % 500U);
    drawSceneCloud(g, cloudA, 42, 1, dimForNight(scaleLuma((uint8_t)(4 + dayLift), bgPct), night, d.nightBrightnessPct));
    drawSceneCloud(g, cloudB, 68, 1, dimForNight(scaleLuma((uint8_t)(4 + dayLift), bgPct), night, d.nightBrightnessPct));
    drawSceneCloud(g, cloudC, 28, 1, dimForNight(scaleLuma((uint8_t)(3 + dayLift), bgPct), night, d.nightBrightnessPct));

    drawMoonCached(g, 284, 54, cache.moon,
                   dimForNight(scaleLuma(30, bgPct), night, d.nightBrightnessPct));

    const int farScroll = (int)(animMs / 2500U);
    const int nearScroll = (int)(animMs / 1050U);

    // Richer two-layer skyline. The back layer provides the taller urban mass,
    // the front layer carries most of the detail and brighter windows.
    drawSkylineLayer(g, cache.farBuildings, cache.farPeriod, 214, farScroll, 3,
                     dimForNight(scaleLuma((uint8_t)(15 + dayLift), bgPct), night, d.nightBrightnessPct),
                     dimForNight(scaleLuma(24, bgPct), night, d.nightBrightnessPct), flickerBucket, true, true);
    drawSkylineLayer(g, cache.nearBuildings, cache.nearPeriod, 217, nearScroll, 4,
                     dimForNight(scaleLuma((uint8_t)(10 + dayLift), bgPct), night, d.nightBrightnessPct),
                     dimForNight(scaleLuma(34, bgPct), night, d.nightBrightnessPct), flickerBucket, false, true);
}

template <typename G>
RETRO_INLINE void drawMoonCached(G& g, int cx, int cy, const MoonCache& moon, uint8_t c) {
    for (int i = 0; i < MOON_RADIUS * 2 + 1; ++i) {
        const int dy = i - MOON_RADIUS;
        if (moon.diskWidth[i] > 0) {
            fill(g, cx + moon.diskLeft[i], cy + dy, moon.diskWidth[i], 1, 7);
        }
        if (moon.litWidth[i] > 0) {
            fill(g, cx + moon.litLeft[i], cy + dy, moon.litWidth[i], 1, c);
        }
    }
}

template <typename G>
RETRO_INLINE void drawDayHorizon(G& g, uint32_t secondsToday) {
    // V3.10.1: treat the day indicator like a compact retro HP/status bar.
    // Raise it back into the city, keep it inset from the screen edges, and
    // give it a distinct housing so it reads as HUD rather than a horizon.
    const int x = 40;
    const int y = 218;
    const int w = 256;
    const int innerX = x + 2;
    const int innerY = y + 1;
    const int innerW = w - 4;
    int progress = (int)(((uint64_t)secondsToday * (uint64_t)innerW) / 86400ULL);
    progress = clampInt(progress, 0, innerW);

    // Dim outer shell + darker empty track.
    fill(g, x, y, w, 6, 7);
    fill(g, innerX, innerY, innerW, 4, 3);

    // Brighter filled portion, with a tiny leading highlight like an HP cursor.
    if (progress > 0) fill(g, innerX, innerY, progress, 4, 20);
    if (progress > 0) {
        const int markerX = innerX + progress - 1;
        fill(g, markerX, y, 2, 6, 30);
    }
}

template <typename G>
RETRO_INLINE void drawNormalStatus(G& g, const SceneData& d, int dx, int dy, uint8_t c) {
    if (!d.wifiConnected) {
        drawTextFx(g, SAFE_LEFT + dx, 203 + dy, "OFFLINE", SCALE_100, c, 0);
    } else if (!d.bridgeCompatible) {
        drawTextFx(g, SAFE_LEFT + dx, 203 + dy, "BRIDGE VERSION", SCALE_100, c, 0);
    }
}

template <typename G>
RETRO_INLINE void drawResetOverlay(G& g, uint8_t percent) {
    if (percent > 100) percent = 100;
    const int x = 44, y = 91, w = 248, h = 59;
    fill(g, x, y, w, h, 1);
    rect(g, x, y, w, h, 46, 2);
    drawTextFx(g, x + 18, y + 10, "HOLD TO RESET WIFI", SCALE_200, 48, 0);
    fill(g, x + 16, y + 40, w - 32, 7, 9);
    fill(g, x + 16, y + 40, ((w - 32) * percent) / 100, 7, 48);
}

template <typename G>
RETRO_INLINE void diagnosticHelperBlock(G& g, int x, int y, int w, int h, uint8_t c) {
    // Intentionally a separate inline helper. Compare this against the direct
    // and generic-helper paths on the real CRT when investigating brightness.
    g.fillRect(x, y, w, h, c);
}

template <typename G>
RETRO_INLINE void drawDiagnostics(G& g, const SceneData& d) {
    fill(g, 0, 0, SCREEN_W, SCREEN_H, 0);
    rect(g, SAFE_LEFT, SAFE_TOP, SAFE_RIGHT - SAFE_LEFT, SAFE_BOTTOM - SAFE_TOP, 18, 1);

    drawTextFx(g, 18, 15, "CRT CLOCK TEST", SCALE_115, 48, 0);
    char line[48];
    snprintf(line, sizeof(line), "336X240 NTSC  FW %.20s", d.diagFirmwareVersion);
    drawTextFx(g, 18, 34, line, SCALE_090, 28, 0);
    snprintf(line, sizeof(line), "HEAP %luK MAX %luK",
             (unsigned long)(d.diagFreeHeap / 1024U),
             (unsigned long)(d.diagLargestHeap / 1024U));
    drawTextFx(g, 18, 50, line, SCALE_090, 32, 0);

    snprintf(line, sizeof(line), "WIFI %s %dDB IP %s",
             d.wifiConnected ? "OK" : "NO", (int)d.diagRssi,
             d.wifiConnected ? d.diagIp : "--");
    drawTextFx(g, 18, 64, line, SCALE_090, 32, 0);

    snprintf(line, sizeof(line), "TIME %s BRDG %s",
             d.timeValid ? (d.timeFromNtp ? "NTP" : "BRIDGE") : "NONE",
             (d.bridgeReachable && d.bridgeCompatible) ? "OK" : "NO");
    drawTextFx(g, 18, 78, line, SCALE_090, 32, 0);

    drawTextFx(g, 18, 101, "LUMA", SCALE_090, 24, 0);
    const uint8_t levels[6] = {8,16,24,32,40,48};
    for (int i = 0; i < 6; ++i) fill(g, 60 + i * 42, 98, 31, 12, levels[i]);

    drawTextFx(g, 18, 124, "PATH A", SCALE_090, 24, 0);
    drawTextFx(g, 124, 124, "PATH B", SCALE_090, 24, 0);
    drawTextFx(g, 230, 124, "PATH C", SCALE_090, 24, 0);
    fill(g, 18, 138, 88, 11, 32);
    g.fillRect(124, 138, 88, 11, 32);
    diagnosticHelperBlock(g, 230, 138, 88, 11, 32);

    drawTextFx(g, 18, 166, "PIXEL", SCALE_090, 24, 0);
    for (int x = 65; x < 318; x += 4) fill(g, x, 164, 2, 13, ((x / 4) & 1) ? 42 : 12);

    drawTextFx(g, 18, 197, "SHORT PRESS EXIT", SCALE_090, 30, 0);
    drawTextFx(g, 18, 211, "HOLD 3 SEC RESET WIFI", SCALE_090, 30, 0);
}


template <typename G>
RETRO_INLINE void drawRpgFrame(G& g, int x, int y, int w, int h, uint8_t c) {
    rect(g, x, y, w, h, c, 1);
    // Chunky ornamental corners inspired by classic RPG status windows.
    fill(g, x - 2, y + 3, 3, 1, c);
    fill(g, x + 3, y - 2, 1, 3, c);
    fill(g, x + w - 1, y + 3, 3, 1, c);
    fill(g, x + w - 4, y - 2, 1, 3, c);
    fill(g, x - 2, y + h - 4, 3, 1, c);
    fill(g, x + 3, y + h - 1, 1, 3, c);
    fill(g, x + w - 1, y + h - 4, 3, 1, c);
    fill(g, x + w - 4, y + h - 1, 1, 3, c);
}

template <typename G>
RETRO_INLINE void drawRpgDivider(G& g, int y, uint8_t c) {
    fill(g, 22, y, 74, 1, c);
    fill(g, 240, y, 74, 1, c);
    fill(g, 100, y - 1, 4, 3, c);
    fill(g, 232, y - 1, 4, 3, c);
}

template <typename G>
RETRO_INLINE void drawRpgClock(G& g, const SceneData& d, int dx, int dy, uint8_t c) {
    char timeText[8];
    if (d.use24Hour) {
        snprintf(timeText, sizeof(timeText), "%02d%c%02d",
                 d.hour24, ((d.second & 1) == 0) ? ':' : ' ', d.minute);
    } else {
        snprintf(timeText, sizeof(timeText), "%d%c%02d",
                 d.hour12, ((d.second & 1) == 0) ? ':' : ' ', d.minute);
    }

    const uint16_t sc = 1408; // 5.5x, leaves room for the RPG information panels.
    const int w = textWidthFx(timeText, sc);
    const int x = (SCREEN_W - w) / 2 + dx;
    const int y = 82 + dy;
    drawTextFx(g, x, y, timeText, sc, c, 0);

    if (!d.use24Hour) {
        drawTextFx(g, x + w + 4, y + 27, d.pm ? "PM" : "AM",
                   SCALE_135, c > 12 ? c - 12 : c, 0);
    }
}

template <typename G>
RETRO_INLINE void drawRpgDayBar(G& g, uint32_t secondsToday, uint8_t frameLum, uint8_t fillLum) {
    const int labelX = 23;
    const int y = 211;
    drawTextFx(g, labelX, 211, "DAY", SCALE_090, frameLum, 0);

    const int x = 58;
    const int w = 254;
    const int h = 10;
    int progress = (int)(((uint64_t)secondsToday * (uint64_t)(w - 6)) / 86400ULL);
    progress = clampInt(progress, 0, w - 6);

    rect(g, x, y, w, h, frameLum, 1);
    fill(g, x + 3, y + 3, w - 6, h - 6, 5);
    if (progress > 0) fill(g, x + 3, y + 3, progress, h - 6, fillLum);
    if (progress > 0) fill(g, x + 2 + progress, y + 2, 2, h - 4, fillLum);
}

template <typename G>
RETRO_INLINE void drawRpgTheme(G& g, const SceneData& d, const SceneCache& cache) {
    fill(g, 0, 0, SCREEN_W, SCREEN_H, 0);

    const uint8_t night = nightLevel(d);
    const uint8_t clockLum = scaleLuma(dimForNight(54, night, d.nightBrightnessPct), d.clockBrightnessPct);
    const uint8_t primaryLum = dimForNight(47, night, d.nightBrightnessPct);
    const uint8_t secondaryLum = dimForNight(36, night, d.nightBrightnessPct);
    const uint8_t frameLum = dimForNight(24, night, d.nightBrightnessPct);
    const uint8_t quietLum = dimForNight(27, night, d.nightBrightnessPct);

    int dx = 0, dy = 0;
    burnInDrift(d, dx, dy);

    // Intentionally restrained background. The reference direction is used for
    // RPG framing and information hierarchy rather than a complex landscape.
    const uint32_t twinkle = d.frameMs / 5000U;
    for (int i = 0; i < 9; ++i) {
        const uint32_t h = mix32((uint32_t)i * 2246822519U ^ twinkle);
        if ((h & 3U) != 0U) pixel(g, 28 + (int)(h % 278U), 66 + (int)((h >> 8) % 66U), 7);
    }

    // Top status panel: weather at left, date at right.
    drawRpgFrame(g, 16, 15, 304, 48, frameLum);
    fill(g, 167, 20, 1, 38, frameLum > 3 ? frameLum - 3 : frameLum);
    drawTextFx(g, 27 + dx, 22 + dy, "WEATHER", SCALE_090, quietLum, 0);
    drawWeatherIcon(g, 27 + dx, 34 + dy,
                    d.weatherValid ? d.condition : CONDITION_UNKNOWN,
                    primaryLum);
    drawTemperatureCached(g, 153 + dx, 35 + dy,
                          cache.text.tempText, cache.text.tempUnit, primaryLum);
    if (d.showWeatherText) {
        drawWeatherDescriptor(g, 65 + dx, 49 + dy,
                              d.weatherValid ? d.condition : CONDITION_UNKNOWN,
                              quietLum);
    }

    drawTextFx(g, 181 + dx, 22 + dy, "DATE", SCALE_090, quietLum, 0);
    drawTextFx(g, 181 + dx, 39 + dy, cache.text.dateText, SCALE_115, primaryLum, 0);

    drawRpgDivider(g, 72, frameLum);
    drawTextFx(g, 145, 68, "TIME", SCALE_090, quietLum, 0);
    drawRpgClock(g, d, dx, dy, clockLum);
    drawRpgDivider(g, 142, frameLum);

    // Framed meeting panel is the main translation from the supplied RPG
    // reference: clear label, ornamental border, large readable event.
    drawRpgFrame(g, 22, 154, 292, 43, frameLum);
    fill(g, 32, 150, 101, 9, 0);
    drawTextFx(g, 34 + dx, 150 + dy, "NEXT MEETING", SCALE_090, secondaryLum, 0);
    drawTextFx(g, 36 + dx, 171 + dy, cache.text.eventText, SCALE_135, primaryLum, 0);

    if (d.calendarValid && !d.calendarFresh) {
        drawTextFx(g, 298 + dx, 171 + dy, "*", SCALE_090, quietLum, 0);
    }

    if (d.showDayBar) drawRpgDayBar(g, d.secondsToday, frameLum, primaryLum);

    if (!d.wifiConnected) {
        drawTextFx(g, 250, 202, "OFFLINE", SCALE_090, quietLum, 0);
    }
}



RETRO_INLINE char digitalRainChar(uint32_t seed) {
    static constexpr char glyphs[] = "01ABCDEF+-/:*";
    return glyphs[mix32(seed) % (sizeof(glyphs) - 1)];
}

template <typename G>
RETRO_INLINE void drawDigitalRainBackdrop(G& g, const SceneData& d) {
    static constexpr int COLUMN_COUNT = 24;
    static constexpr int COLUMN_SPACING = 14;
    static constexpr int ROW_SPACING = 9;
    static constexpr int WRAP_ROWS = 30;

    const uint32_t animMs = rainFrameMs(d);
    const uint8_t night = nightLevel(d);
    const uint8_t bgPct = d.rainBrightnessPct;

    for (int col = 0; col < COLUMN_COUNT; ++col) {
        const uint32_t seed = mix32(0x4D415452U ^ (uint32_t)col * 2654435761U);
        const uint32_t periodMs = 500U + ((seed >> 7) % 1101U);
        const uint32_t step = periodMs ? animMs / periodMs : 0U;
        const int headRow = (int)((step + ((seed >> 18) % WRAP_ROWS)) % WRAP_ROWS);
        const int trail = 10 + (int)((seed >> 28) & 7U);
        const int x = 4 + col * COLUMN_SPACING;

        for (int k = 0; k < trail; ++k) {
            int row = headRow - k;
            while (row < 0) row += WRAP_ROWS;
            const int y = row * ROW_SPACING - 16;
            if (y < 7 || y > SCREEN_H - 10) continue;

            const uint32_t cellSeed = mix32(seed ^ (uint32_t)row * 2246822519U ^ step * 3266489917U);

            // Keep the streams continuous enough to read as cascading code
            // while retaining a few gaps so they do not become solid stripes.
            // The lead glyph always draws; only about one trail cell in eight
            // is skipped.
            if (k > 0 && (cellSeed & 7U) == 0U) continue;

            uint8_t baseLum = 12;
            if (k == 0) baseLum = 45;
            else if (k == 1) baseLum = 35;
            else if (k == 2) baseLum = 30;
            else if (k <= 5) baseLum = 24;
            else if (k <= 9) baseLum = 18;
            else if (k <= 13) baseLum = 15;

            // Keep the rain clearly visible behind the clock instead of
            // suppressing it almost completely. The hero time still wins by
            // limiting only the brightest code through this region.
            if (x >= 22 && x <= 312 && y >= 78 && y <= 145 && baseLum > 18) {
                baseLum = 18;
            }

            const uint8_t lum = dimForNight(scaleLuma(baseLum, bgPct), night, d.nightBrightnessPct);
            if (!lum) continue;

            drawGlyphFx(g, x, y, digitalRainChar(cellSeed), SCALE_090, lum, 0);
        }
    }
}

template <typename G>
RETRO_INLINE void drawDigitalRainDayBar(G& g, uint32_t secondsToday,
                                        uint8_t frameLum, uint8_t fillLum) {
    drawTextFx(g, 13, 218, "DAY", SCALE_090, frameLum, 0);

    static constexpr int x = 47;
    static constexpr int y = 219;
    static constexpr int segments = 18;
    static constexpr int segmentW = 13;
    static constexpr int gap = 2;
    static constexpr int h = 6;

    const int filled = clampInt((int)(((uint64_t)secondsToday * segments) / 86400ULL), 0, segments);
    for (int i = 0; i < segments; ++i) {
        const int sx = x + i * (segmentW + gap);
        rect(g, sx, y, segmentW, h, frameLum, 1);
        if (i < filled) fill(g, sx + 2, y + 2, segmentW - 4, h - 4, fillLum);
    }
}

template <typename G>
RETRO_INLINE void drawDigitalRainTheme(G& g, const SceneData& d, const SceneCache& cache) {
    fill(g, 0, 0, SCREEN_W, SCREEN_H, 0);
    drawDigitalRainBackdrop(g, d);

    const uint8_t night = nightLevel(d);
    const uint8_t clockLum = scaleLuma(dimForNight(54, night, d.nightBrightnessPct), d.clockBrightnessPct);
    const uint8_t primaryLum = dimForNight(47, night, d.nightBrightnessPct);
    const uint8_t secondaryLum = dimForNight(38, night, d.nightBrightnessPct);
    const uint8_t frameLum = dimForNight(17, night, d.nightBrightnessPct);
    const uint8_t quietLum = dimForNight(28, night, d.nightBrightnessPct);

    int dx = 0, dy = 0;
    burnInDrift(d, dx, dy);

    // Keep the clock information floating directly over the rain. No HUD
    // boxes or opaque panels: the background is the visual identity here.

    drawTextFx(g, 13 + dx, 18 + dy, cache.text.dateText, SCALE_135, secondaryLum, 0);

    drawWeatherIcon(g, 241 + dx, 15 + dy,
                    d.weatherValid ? d.condition : CONDITION_UNKNOWN,
                    primaryLum);
    drawTemperatureCached(g, 322 + dx, 18 + dy,
                          cache.text.tempText, cache.text.tempUnit, primaryLum);

    char unitText[2] = {cache.text.tempUnit, 0};
    const int tempLeft = (322 + dx) -
        (textWidthFx(cache.text.tempText, SCALE_135) + 9 + textWidthFx(unitText, SCALE_135));
    if (d.showWeatherText) {
        drawWeatherDescriptor(g, tempLeft, 31 + dy,
                              d.weatherValid ? d.condition : CONDITION_UNKNOWN,
                              quietLum);
    }
    if (d.weatherValid && !d.weatherFresh) {
        drawTextFx(g, 316 + dx, 42 + dy, "*", SCALE_090, quietLum, 0);
    }

    drawClock(g, dx, dy, d.hour12, d.hour24, d.minute, d.second,
              d.pm, d.use24Hour, clockLum);

    drawTextFx(g, 39 + dx, 157 + dy, "NEXT", SCALE_100, secondaryLum, 0);
    drawTextFx(g, 39 + dx, 174 + dy, cache.text.eventText, SCALE_155, primaryLum, 0);
    if (d.calendarValid && !d.calendarFresh) {
        const int eventW = textWidthFx(cache.text.eventText, SCALE_155);
        int markerX = 39 + dx + eventW + 3;
        if (markerX > 295) markerX = 295;
        drawTextFx(g, markerX, 173 + dy, "*", SCALE_090, quietLum, 0);
    }

    drawNormalStatus(g, d, dx, dy, quietLum);
    if (d.showDayBar) drawDigitalRainDayBar(g, d.secondsToday, frameLum, primaryLum);
}



RETRO_INLINE int splitFlapStripWidth(const char* text, int panelW, int gap) {
    const int count = text ? (int)strlen(text) : 0;
    return count > 0 ? count * panelW + (count - 1) * gap : 0;
}

// Native-resolution 1-bit masks. Only background or full ink is drawn.
// Horizontal runs avoid per-pixel drawing calls and need no heap.
template <typename G>
inline void drawSplitFlapMask(G& g, int x, int y, const uint8_t* glyph,
                             int w, int h, uint8_t ink) {
    if (!glyph) return;
    for (int row = 0; row < h; ++row) {
        int col = 0;
        while (col < w) {
            while (col < w && !splitflap::pixel(glyph,w,col,row)) ++col;
            const int first = col;
            while (col < w && splitflap::pixel(glyph,w,col,row)) ++col;
            if (col > first) fill(g,x+first,y+row,col-first,1,ink);
        }
    }
}

// Draw one face half, vertically compressed toward the center hinge.
// Existing 1-bit glyphs are sampled directly; no antialiasing or scratch image.
template <typename G>
inline void drawMovingFlapHalf(G& g,int x,int y,int w,int h,
                              const uint8_t* glyph,int gw,int gh,
                              bool upper,int visible,uint8_t bg,uint8_t ink) {
    const int half=h/2, glyphX=(w-gw)/2, glyphY=(h-gh)/2;
    if(visible<=0) return;
    const int dy=upper?y+half-visible:y+half;
    fill(g,x,dy,w,visible,bg);
    for(int row=0;row<visible;++row) {
        const int src=(upper?0:half)+(row*half+half/2)/visible;
        const int gy=src-glyphY;
        if(!glyph || gy<0 || gy>=gh) continue;
        int col=0;
        while(col<gw) {
            while(col<gw && !splitflap::pixel(glyph,gw,col,gy)) ++col;
            const int first=col;
            while(col<gw && splitflap::pixel(glyph,gw,col,gy)) ++col;
            if(col>first) fill(g,x+glyphX+first,dy+row,col-first,1,ink);
        }
    }
}
template <typename G>
inline void drawFlapTransition(G& g,int x,int y,int w,int h,
                               const uint8_t* oldGlyph,const uint8_t* newGlyph,
                               int gw,int gh,uint8_t top,uint8_t bottom,uint8_t ink,
                               uint8_t phase,int seamWidth) {
    const int half=h/2;
    // The incoming upper half and outgoing lower half are the fixed faces.
    drawMovingFlapHalf(g,x,y,w,h,newGlyph,gw,gh,true,half,top,ink);
    drawMovingFlapHalf(g,x,y,w,h,oldGlyph,gw,gh,false,half,bottom,ink);
    if(phase<128) {
        const int visible=(half*(128-int(phase))+64)/128;
        drawMovingFlapHalf(g,x,y,w,h,oldGlyph,gw,gh,true,visible,top,ink);
    } else {
        const int visible=(half*(int(phase)-128)+63)/127;
        drawMovingFlapHalf(g,x,y,w,h,newGlyph,gw,gh,false,visible,bottom,ink);
    }
    fill(g,x,y+half-seamWidth/2,w,seamWidth,0);
}

template <typename G>
inline void drawSplitFlapDigit(G& g, int x, int y, int w, int h, char ch,
                               uint8_t top, uint8_t bottom, uint8_t ink,
                               char previous=' ',uint8_t phase=255) {
    if(phase<255 && previous!=ch) {
        drawFlapTransition(g,x,y,w,h,splitflap::bigGlyph(previous),
                           splitflap::bigGlyph(ch),splitflap::BIG_W,splitflap::BIG_H,
                           top,bottom,ink,phase,3);
        return;
    }
    const int seam = y+h/2;
    fill(g,x+2,y,w-4,2,top);
    fill(g,x,y+2,w,h/2-2,top);
    fill(g,x,seam,w,h/2-2,bottom);
    fill(g,x+2,y+h-2,w-4,2,bottom);
    drawSplitFlapMask(g,x+(w-splitflap::BIG_W)/2,y+(h-splitflap::BIG_H)/2,
                      splitflap::bigGlyph(ch),splitflap::BIG_W,splitflap::BIG_H,ink);
    // Three black scanlines form a visible mechanical split.
    fill(g,x,seam-1,w,3,0);
}

static constexpr int FLAP_TEXT_W = 11;
static constexpr int FLAP_TEXT_H = 20;
static constexpr int FLAP_TEXT_GAP = 2;
static constexpr int FLAP_BOARD_CELLS = 23;
static constexpr int FLAP_BOARD_W = FLAP_BOARD_CELLS*FLAP_TEXT_W +
                                    (FLAP_BOARD_CELLS-1)*FLAP_TEXT_GAP;
RETRO_INLINE int flapTextWidth(const char* s) {
    return splitFlapStripWidth(s,FLAP_TEXT_W,FLAP_TEXT_GAP);
}
template <typename G>
inline void drawFlapText(G& g,int x,int y,const char* text,
                         uint8_t top,uint8_t bottom,uint8_t ink,
                         const FlapStripState* state=nullptr,uint32_t now=0) {
    unsigned i=0;
    for (;*text;++text,++i,x+=FLAP_TEXT_W+FLAP_TEXT_GAP) {
        const uint8_t phase=state?state->phase(i,now):255;
        if(phase<255) {
            drawFlapTransition(g,x,y,FLAP_TEXT_W,FLAP_TEXT_H,
                               splitflap::smallGlyph(state->before[i]),splitflap::smallGlyph(*text),
                               splitflap::SMALL_W,splitflap::SMALL_H,top,bottom,ink,phase,1);
            continue;
        }
        fill(g,x,y,FLAP_TEXT_W,FLAP_TEXT_H/2,top);
        fill(g,x,y+FLAP_TEXT_H/2,FLAP_TEXT_W,FLAP_TEXT_H/2,bottom);
        if (*text!=' ')
            drawSplitFlapMask(g,x+(FLAP_TEXT_W-splitflap::SMALL_W)/2,
                              y+(FLAP_TEXT_H-splitflap::SMALL_H)/2,
                              splitflap::smallGlyph(*text),
                              splitflap::SMALL_W,splitflap::SMALL_H,ink);
        // One scanline hinge preserves more of the small lettering.
        fill(g,x,y+FLAP_TEXT_H/2,FLAP_TEXT_W,1,0);
    }
}

inline void makeFlapBoardRow(char (&row)[FLAP_BOARD_CELLS+1],
                             const char* first,const char* last=nullptr,
                             bool centered=false) {
    memset(row,' ',FLAP_BOARD_CELLS);
    row[FLAP_BOARD_CELLS]='\0';
    size_t n=strlen(first);
    if(n>FLAP_BOARD_CELLS) n=FLAP_BOARD_CELLS;
    const size_t x=centered?(FLAP_BOARD_CELLS-n)/2:0;
    memcpy(row+x,first,n);
    if(last) {
        size_t m=strlen(last);
        if(m>FLAP_BOARD_CELLS-n) m=FLAP_BOARD_CELLS-n;
        memcpy(row+FLAP_BOARD_CELLS-m,last,m);
    }
}

template <typename G>
inline void drawFlipClockTheme(G& g,const SceneData& d,SceneCache& cache) {
    g.setHue(0);
    fill(g,0,0,SCREEN_W,SCREEN_H,0);
    const uint8_t night=nightLevel(d);
    const uint8_t top=dimForNight(13,night,d.nightBrightnessPct);
    const uint8_t bottom=dimForNight(8,night,d.nightBrightnessPct);
    const uint8_t smallInk=dimForNight(43,night,d.nightBrightnessPct);
    const uint8_t ink=scaleLuma(dimForNight(48,night,d.nightBrightnessPct),d.clockBrightnessPct);
    int dx=0,dy=0;
    burnInDrift(d,dx,dy);
    const int bx=(SCREEN_W-FLAP_BOARD_W)/2+dx;
    char board[FLAP_BOARD_CELLS+1];
    bool used[7]={};
    auto drawStrip=[&](unsigned slot,int x,int y,const char* text) {
        auto& state=cache.flap.strips[slot];
        used[slot]=true;
        // y without drift distinguishes the warning's two possible positions.
        state.update(text,int16_t(y-dy),d.frameMs,d.flapSpeed);
        drawFlapText(g,x,y,text,top,bottom,smallInk,&state,d.frameMs);
    };
    char weather[22];
    if(!d.weatherValid) snprintf(weather,sizeof(weather),"NO WEATHER");
    else if(d.showWeatherText)
        snprintf(weather,sizeof(weather),"%.8s %.5s%c",conditionLabel(d.condition),
                 cache.text.tempText,cache.text.tempUnit);
    else snprintf(weather,sizeof(weather),"%.5s%c",cache.text.tempText,cache.text.tempUnit);
    if(strlen(cache.text.dateText)+strlen(weather)+1<=FLAP_BOARD_CELLS) {
        makeFlapBoardRow(board,cache.text.dateText,weather);
        drawStrip(0,bx,14+dy,board);
    } else {
        makeFlapBoardRow(board,cache.text.dateText);
        drawStrip(0,bx,14+dy,board);
        makeFlapBoardRow(board,"",weather);
        drawStrip(1,bx,36+dy,board);
    }

    const int hour=d.use24Hour?d.hour24:d.hour12;
    const char digits[5]={
        (!d.use24Hour&&hour<10)?' ':char('0'+hour/10),char('0'+hour%10),
        char('0'+d.minute/10),char('0'+d.minute%10),'\0'
    };
    static constexpr int W=56,H=94,GAP=6,COLON=10,CGAP=5;
    static constexpr int PAIR=2*W+GAP,TOTAL=2*PAIR+COLON+2*CGAP;
    static constexpr int SUFFIX_GAP=7,SUFFIX_W=2*FLAP_TEXT_W+FLAP_TEXT_GAP;
    const int groupW=TOTAL+(d.use24Hour?0:SUFFIX_GAP+SUFFIX_W);
    const int x=(SCREEN_W-groupW)/2+dx,y=61+dy;
    auto& digitState=cache.flap.strips[2];
    used[2]=true;
    // Changing 12/24-hour mode shifts the whole group; snap the new layout.
    digitState.update(digits,d.use24Hour?24:12,d.frameMs,d.flapSpeed);
    auto drawDigit=[&](unsigned i,int px) {
        drawSplitFlapDigit(g,px,y,W,H,digits[i],top,bottom,ink,
                           digitState.before[i],digitState.phase(i,d.frameMs));
    };
    drawDigit(0,x);
    drawDigit(1,x+W+GAP);
    const int colon=x+PAIR+CGAP+COLON/2;
    fill(g,colon-2,y+30,5,5,ink);
    fill(g,colon-2,y+59,5,5,ink);
    const int rx=x+PAIR+2*CGAP+COLON;
    drawDigit(2,rx);
    drawDigit(3,rx+W+GAP);
    if(!d.use24Hour)
        drawStrip(3,x+TOTAL+SUFFIX_GAP,y+H-FLAP_TEXT_H,d.pm?"PM":"AM");

    // Bring the full-width event board closer to the clock.
    // Wrapped events use the row above; move any warning below them.
    static constexpr int EVENT_Y=184;
    static constexpr int ROW_PITCH=22;
    char nextLine[34];
    snprintf(nextLine,sizeof(nextLine),"NEXT %s",cache.text.eventText);
    const char* event=nextLine;
    const bool wrapped=strlen(nextLine)>FLAP_BOARD_CELLS;
    if(wrapped) {
        size_t cut=FLAP_BOARD_CELLS;
        while(cut>0 && nextLine[cut]!=' ') --cut;
        if(cut==0) cut=FLAP_BOARD_CELLS;
        char upper[FLAP_BOARD_CELLS+1];
        memcpy(upper,nextLine,cut);
        upper[cut]='\0';
        makeFlapBoardRow(board,upper,nullptr,true);
        drawStrip(4,bx,EVENT_Y-ROW_PITCH+dy,board);
        event=nextLine+cut;
        while(*event==' ') ++event;
    }
    makeFlapBoardRow(board,event,nullptr,true);
    drawStrip(5,bx,EVENT_Y+dy,board);
    if(!d.wifiConnected || !d.bridgeCompatible) {
        const char* status=!d.wifiConnected?"OFFLINE":"BRIDGE";
        const int statusY=wrapped?EVENT_Y+ROW_PITCH:160;
        drawStrip(6,bx+FLAP_BOARD_W-flapTextWidth(status),statusY+dy,status);
    }
    for(unsigned i=0;i<7;++i) if(!used[i]) cache.flap.strips[i].reset();
    // No day-progress bar in this mechanical theme.
}


// Calibrated against the Sony Trinitron at a 180-degree NTSC burst offset.
// These are physical palette hue indices, not abstract RGB values.
static constexpr uint8_t CABIN_HUE_NEUTRAL = 0;
static constexpr uint8_t CABIN_HUE_SKY = 2;       // deep blue
static constexpr uint8_t CABIN_HUE_ICE = 15;      // cyan / icy blue
static constexpr uint8_t CABIN_HUE_MOUNTAIN = 3;  // blue-cyan
static constexpr uint8_t CABIN_HUE_TREE = 7;      // dark olive green
static constexpr uint8_t CABIN_HUE_WOOD = 10;     // orange at low luma -> brown
static constexpr uint8_t CABIN_HUE_WARM = 9;      // warm yellow

RETRO_INLINE uint8_t cabinLuma(const SceneData& d, uint8_t base) {
    return dimForNight(scaleLuma(base, d.cabinBrightnessPct),
                       nightLevel(d), d.nightBrightnessPct);
}

RETRO_INLINE uint8_t cabinPaletteValue(const SceneData& d, uint8_t raw) {
    const uint8_t sourceHue = (raw >> 4) & 0x0F;
    const uint8_t sourceLum = raw & 0x0F;

    // The authored art uses logical hue families. Remap only the families used
    // by the asset to the hue codes that the real Sony produces usefully at
    // the selected 180-degree burst phase.
    uint8_t hue = sourceHue;
    switch (sourceHue) {
        case 0x0: hue = 0x0; break; // neutral / black sky
        case 0x3: hue = 0xA; break; // wood -> orange/brown
        case 0x8: hue = 0x2; break; // dark mountain -> blue
        case 0x9: hue = 0x3; break; // far mountain -> blue-cyan
        case 0xA: hue = 0xF; break; // snow/ice -> cyan
        case 0xB: hue = 0x7; break; // distant trees -> olive green
        case 0xC: hue = 0xB; break; // grass/near foliage -> yellow-green
        case 0xF: hue = 0xF; break; // reflections -> cyan
        default: break;
    }

    if (sourceLum == 0) return (uint8_t)(hue << 4);

    int pct = d.cabinBrightnessPct;
    const int night = nightLevel(d);
    const int nightPct = 100 - ((100 - d.nightBrightnessPct) * night) / 255;
    pct = (pct * nightPct) / 100;

    int lum = (sourceLum * pct + 50) / 100;
    if (pct > 0 && lum == 0) lum = 1;
    lum = clampInt(lum, 0, 15);
    return (uint8_t)((hue << 4) | (uint8_t)lum);
}

template <typename G>
RETRO_INLINE void drawCabinAuthoredBackground(G& g, const SceneData& d) {
    size_t i = 0;
    int x = 0;
    int y = 0;

    while (i + 1 < moonlit_cabin_art::RLE_SIZE && y < moonlit_cabin_art::HEIGHT) {
        const uint8_t count = moonlit_cabin_art::RLE[i++];
        const uint8_t raw = moonlit_cabin_art::RLE[i++];

        if (count == 0) {
            x = 0;
            ++y;
            continue;
        }

        g.fillRectPalette(x, y, count, 1, cabinPaletteValue(d, raw));
        x += count;
    }
}

template <typename G>
RETRO_INLINE void drawCabinWindowGlow(G& g, const SceneData& d) {
    if (d.cabinGlow == 0 || moonlit_cabin_art::WINDOW_SPAN_COUNT == 0) return;

    for (uint16_t i = 0; i < moonlit_cabin_art::WINDOW_SPAN_COUNT; ++i) {
        const artwork_theme::WindowSpan& span = moonlit_cabin_art::WINDOW_SPANS[i];

        uint8_t lum = cabinLuma(d, 30);
        if (d.cabinGlow >= 2) {
            const uint32_t offset = (uint32_t)span.component * 977U;
            const uint32_t bucket = (d.frameMs + offset) / 2300U;
            const uint32_t flicker = mix32(0x43414249U ^ offset ^ bucket);
            lum = cabinLuma(d, (uint8_t)(32 + (flicker & 9U)));
        }

        g.setHue(CABIN_HUE_WARM);
        fill(g, span.x, span.y, span.len, 1, lum);
    }
}

template <typename G, size_t N>
RETRO_INLINE void drawCabinRidge(G& g,
                                 const int16_t (&xs)[N],
                                 const int16_t (&ys)[N],
                                 int baseY, uint8_t hue, uint8_t lum) {
    g.setHue(hue);
    for (size_t i = 0; i + 1 < N; ++i) {
        const int x0 = xs[i];
        const int x1 = xs[i + 1];
        const int y0 = ys[i];
        const int y1 = ys[i + 1];
        const int span = x1 - x0;
        if (span <= 0) continue;

        for (int x = x0; x < x1; x += 2) {
            const int y = y0 + ((y1 - y0) * (x - x0)) / span;
            fill(g, x, y, 2, baseY - y, lum);
        }
    }
}

template <typename G>
RETRO_INLINE void drawCabinPine(G& g, int x, int baseY, int height, uint8_t lum) {
    g.setHue(CABIN_HUE_TREE);
    const int top = baseY - height;
    const uint8_t trunkLum = lum > 5 ? lum - 4 : lum;

    fill(g, x - 1, top + height / 3, 3, height * 2 / 3, trunkLum);

    const int crownH = height - 6;
    for (int row = 0; row < 5; ++row) {
        const int y = top + 4 + row * (crownH / 5);
        const int half = 4 + row * (height / 18 + 2);

        // A stepped, filled branch silhouette reads much more like pixel art
        // on the CRT than the old thin horizontal-line tree.
        fill(g, x - half, y, half * 2 + 1, 3, lum);
        if (row > 0) {
            fill(g, x - half + 3, y - 4, (half - 3) * 2 + 1, 3, lum);
        }
        if (row > 1) {
            fill(g, x - half + 6, y - 7, (half - 6) * 2 + 1, 2, lum);
        }
    }
}

template <typename G>
RETRO_INLINE void drawCabinStars(G& g, const SceneData& d) {
    static const uint16_t xs[] = {
        18,31,46,82,102,121,143,164,186,205,225,249,271,294,317,
        26,57,92,133,174,214,258,304,74,151,235,287,322,112,278,198
    };
    static const uint8_t ys[] = {
        48,72,36,54,27,67,43,22,58,34,75,45,25,62,39,
        91,84,95,78,89,70,88,80,16,96,17,101,92,48,53,18
    };
    static constexpr int COUNT = sizeof(xs) / sizeof(xs[0]);

    for (int i = 0; i < COUNT; ++i) {
        const uint32_t seed = mix32(0x53544152U ^ (uint32_t)i * 2654435761U);
        uint8_t base = 21;

        if (d.cabinTwinkle == 1) {
            const uint32_t bucket = (d.frameMs + (seed & 2047U)) / 2400U;
            base = (mix32(seed ^ bucket) & 1U) ? 25 : 18;
        } else if (d.cabinTwinkle >= 2) {
            const uint32_t bucket = (d.frameMs + (seed & 2047U)) / 1100U;
            base = (uint8_t)(17 + ((mix32(seed ^ bucket) >> 5) & 12U));
        }

        const uint8_t lum = cabinLuma(d, base);
        g.setHue((i % 7 == 0) ? CABIN_HUE_ICE : CABIN_HUE_NEUTRAL);
        if (moonlit_cabin_art::skyAllows(xs[i], ys[i])) {
            pixel(g, xs[i], ys[i], lum);
        }

        if (d.cabinTwinkle >= 2 && (i % 8 == 0)) {
            const uint32_t bucket = (d.frameMs + (seed & 1023U)) / 1700U;
            if ((mix32(seed ^ bucket) & 3U) == 0U) {
                const uint8_t sparkle = cabinLuma(d, 33);
                for (int sx = xs[i] - 2; sx <= xs[i] + 2; ++sx) {
                    if (moonlit_cabin_art::skyAllows((uint16_t)sx, ys[i])) {
                        pixel(g, sx, ys[i], sparkle);
                    }
                }
                for (int sy = ys[i] - 2; sy <= ys[i] + 2; ++sy) {
                    if (moonlit_cabin_art::skyAllows(xs[i], (uint16_t)sy)) {
                        pixel(g, xs[i], sy, sparkle);
                    }
                }
            }
        }
    }
}

template <typename G>
RETRO_INLINE void drawCabinMoon(G& g, const MoonCache& moon, const SceneData& d) {
    static constexpr int cx = moonlit_cabin_art::MOON_X;
    static constexpr int cy = moonlit_cabin_art::MOON_Y;

    // Draw the unlit portion almost black so the moon reads as a phase rather
    // than a yellow disc sitting on a blue patch.
    g.setHue(CABIN_HUE_NEUTRAL);
    const uint8_t darkLum = cabinLuma(d, 2);
    for (int i = 0; i < MOON_RADIUS * 2 + 1; ++i) {
        if (moon.diskWidth[i] > 0) {
            const int dy = i - MOON_RADIUS;
            fill(g, cx + moon.diskLeft[i], cy + dy, moon.diskWidth[i], 1, darkLum);
        }
    }

    g.setHue(CABIN_HUE_WARM);
    const uint8_t litLum = cabinLuma(d, 44);
    for (int i = 0; i < MOON_RADIUS * 2 + 1; ++i) {
        if (moon.litWidth[i] > 0) {
            const int dy = i - MOON_RADIUS;
            fill(g, cx + moon.litLeft[i], cy + dy, moon.litWidth[i], 1, litLum);
        }
    }
}

template <typename G>
RETRO_INLINE void drawCabinSnowDetails(G& g, const SceneData& d) {
    g.setHue(CABIN_HUE_ICE);
    const uint8_t hi = cabinLuma(d, 22);
    const uint8_t mid = cabinLuma(d, 15);

    // Main peak, deliberately irregular rather than a symmetric triangle.
    fill(g, 214, 61, 10, 3, hi);
    fill(g, 209, 66, 17, 3, hi);
    fill(g, 204, 71, 12, 3, mid);
    fill(g, 219, 72, 14, 3, hi);
    fill(g, 199, 77, 11, 3, mid);
    fill(g, 227, 78, 10, 3, mid);
    fill(g, 211, 82, 8, 3, mid);

    // Secondary caps and rocky highlights.
    fill(g, 91, 86, 8, 2, mid);
    fill(g, 87, 90, 15, 2, mid);
    fill(g, 150, 83, 8, 2, mid);
    fill(g, 146, 87, 14, 2, mid);
    fill(g, 276, 87, 8, 2, mid);
    fill(g, 271, 91, 15, 2, mid);
}

template <typename G>
RETRO_INLINE void drawCabinHouse(G& g, const SceneData& d) {
    const int x = 270;
    const int y = 169;
    const int center = x + 25;

    g.setHue(CABIN_HUE_WOOD);
    fill(g, x + 5, y + 13, 40, 27, cabinLuma(d, 12));
    fill(g, x + 33, y + 1, 5, 13, cabinLuma(d, 10));

    // Correct roof: narrow at the ridge, widening toward the eaves.
    g.setHue(CABIN_HUE_MOUNTAIN);
    for (int row = 0; row <= 12; row += 2) {
        const int half = 4 + row * 2;
        fill(g, center - half, y + row, half * 2 + 1, 2, cabinLuma(d, 13));
    }
    fill(g, x - 3, y + 12, 56, 3, cabinLuma(d, 14));

    // Small snow/cool highlight along one roof plane.
    g.setHue(CABIN_HUE_ICE);
    fill(g, center - 5, y + 1, 10, 2, cabinLuma(d, 18));
    fill(g, center - 10, y + 5, 14, 2, cabinLuma(d, 15));
    fill(g, center - 15, y + 9, 17, 2, cabinLuma(d, 13));

    uint8_t windowLum = 0;
    if (d.cabinGlow == 1) {
        windowLum = cabinLuma(d, 30);
    } else if (d.cabinGlow >= 2) {
        const uint32_t bucket = d.frameMs / 2600U;
        windowLum = cabinLuma(d, (bucket & 1U) ? 41 : 35);
    }

    if (windowLum) {
        g.setHue(CABIN_HUE_WARM);
        fill(g, x + 11, y + 23, 8, 8, windowLum);
        fill(g, x + 31, y + 23, 8, 8, windowLum > 4 ? windowLum - 4 : windowLum);

        g.setHue(CABIN_HUE_WOOD);
        fill(g, x + 15, y + 23, 1, 8, cabinLuma(d, 7));
        fill(g, x + 11, y + 27, 8, 1, cabinLuma(d, 7));
        fill(g, x + 35, y + 23, 1, 8, cabinLuma(d, 7));
        fill(g, x + 31, y + 27, 8, 1, cabinLuma(d, 7));
    }

    g.setHue(CABIN_HUE_WOOD);
    fill(g, x + 22, y + 25, 7, 15, cabinLuma(d, 7));
}

template <typename G>
RETRO_INLINE void drawCabinSafeTextFx(G& g, int x, int y, const char* text,
                                      uint16_t scale, uint8_t c) {
    // A faint one-pixel horizontal shoulder acts like a tiny luma low-pass
    // filter. It keeps the pixel-art face intact while reducing the strongest
    // black/white transitions that composite decoders often misread as color.
    const uint8_t shoulder = c > 18 ? (uint8_t)(c / 3) : c;
    drawTextFx(g, x - 1, y, text, scale, shoulder, 0);
    drawTextFx(g, x + 1, y, text, scale, shoulder, 0);
    drawTextFx(g, x, y, text, scale, c, 0);
}

template <typename G>
RETRO_INLINE void drawCabinClock(G& g, const SceneData& d, int dx, int dy, uint8_t c) {
    char timeText[8];
    if (d.use24Hour) {
        snprintf(timeText, sizeof(timeText), "%02d%c%02d",
                 d.hour24, ((d.second & 1) == 0) ? ':' : ' ', d.minute);
    } else {
        snprintf(timeText, sizeof(timeText), "%d%c%02d",
                 d.hour12, ((d.second & 1) == 0) ? ':' : ' ', d.minute);
    }

    // Keep the clock large, but lower it into the dark lake band so it no
    // longer obscures the authored mountain silhouettes.
    const uint16_t timeScale = 1344; // 5.25x
    const int timeW = textWidthFx(timeText, timeScale);
    const int timeX = (SCREEN_W - timeW) / 2 + dx;
    const int timeY = 115 + dy;

    drawCabinSafeTextFx(g, timeX, timeY, timeText, timeScale, c);

    if (!d.use24Hour) {
        const uint16_t suffixScale = SCALE_135;
        drawCabinSafeTextFx(g, timeX + timeW + 3, timeY + 26,
                            d.pm ? "PM" : "AM", suffixScale,
                            c > 14 ? c - 14 : c);
    }
}

template <typename G>
RETRO_INLINE void drawMoonlitCabinScene(G& g, const SceneData& d, const SceneCache& cache) {
    // V3.13.3 moves the scene from generated geometry to authored 168x120
    // pixel art. The small indexed backdrop is RLE-compressed in flash and
    // scales 2x with nearest-neighbor blocks to preserve the intended CRT look.
    drawCabinAuthoredBackground(g, d);

    // Live elements remain procedural so the scene is still a clock, not a
    // static wallpaper.
    drawCabinStars(g, d);
    drawCabinMoon(g, cache.moon, d);
    drawCabinWindowGlow(g, d);
}

template <typename G>
RETRO_INLINE void drawMoonlitCabinTheme(G& g, const SceneData& d, const SceneCache& cache) {
    drawMoonlitCabinScene(g, d, cache);

    // UI stays neutral over the colored scene.
    g.setHue(CABIN_HUE_NEUTRAL);

    const uint8_t night = nightLevel(d);
    const uint8_t clockLum = scaleLuma(dimForNight(54, night, d.nightBrightnessPct),
                                       d.clockBrightnessPct);
    const uint8_t primaryLum = dimForNight(48, night, d.nightBrightnessPct);
    const uint8_t secondaryLum = dimForNight(39, night, d.nightBrightnessPct);
    const uint8_t quietLum = dimForNight(27, night, d.nightBrightnessPct);

    int dx = 0, dy = 0;
    burnInDrift(d, dx, dy);

    drawCabinSafeTextFx(g, 13 + dx, 17 + dy, cache.text.dateText, SCALE_115, secondaryLum);

    drawWeatherIcon(g, 244 + dx, 14 + dy,
                    d.weatherValid ? d.condition : CONDITION_UNKNOWN,
                    primaryLum);
    drawTemperatureCached(g, 322 + dx, 17 + dy,
                          cache.text.tempText, cache.text.tempUnit, primaryLum);

    char unitText[2] = {cache.text.tempUnit, 0};
    const int tempLeft = (322 + dx) -
        (textWidthFx(cache.text.tempText, SCALE_135) + 9 + textWidthFx(unitText, SCALE_135));
    if (d.showWeatherText) {
        drawWeatherDescriptor(g, tempLeft, 30 + dy,
                              d.weatherValid ? d.condition : CONDITION_UNKNOWN,
                              quietLum);
    }

    drawCabinClock(g, d, dx, dy, clockLum);

    drawCabinSafeTextFx(g, 35 + dx, 169 + dy, "NEXT", SCALE_090, secondaryLum);
    drawCabinSafeTextFx(g, 35 + dx, 183 + dy, cache.text.eventText, SCALE_135, primaryLum);
    if (d.calendarValid && !d.calendarFresh) {
        const int eventW = textWidthFx(cache.text.eventText, SCALE_135);
        int markerX = 35 + dx + eventW + 3;
        if (markerX > 238) markerX = 238;
        drawTextFx(g, markerX, 182 + dy, "*", SCALE_090, quietLum, 0);
    }

    drawNormalStatus(g, d, dx, dy, quietLum);
    if (d.showDayBar) drawDayHorizon(g, d.secondsToday);

    g.setHue(CABIN_HUE_NEUTRAL);
}


RETRO_INLINE uint8_t artworkPaletteValue(const SceneData& d,
                                         const artwork_theme::Asset& asset,
                                         uint8_t raw) {
    const uint8_t sourceHue = (raw >> 4) & 0x0F;
    const uint8_t sourceLum = raw & 0x0F;
    const uint8_t hue = asset.hueMap[sourceHue] & 0x0F;
    if (sourceLum == 0) return (uint8_t)(hue << 4);

    int pct = d.cabinBrightnessPct;
    const int night = nightLevel(d);
    const int nightPct = 100 - ((100 - d.nightBrightnessPct) * night) / 255;
    pct = (pct * nightPct) / 100;

    int lum = (sourceLum * pct + 50) / 100;
    if (pct > 0 && lum == 0) lum = 1;
    lum = clampInt(lum, 0, 15);
    return (uint8_t)((hue << 4) | (uint8_t)lum);
}

template <typename G>
RETRO_INLINE void drawArtworkBackground(G& g, const SceneData& d,
                                        const artwork_theme::Asset& asset) {
    size_t i = 0;
    int x = 0;
    int y = 0;

    while (i + 1 < asset.rleSize && y < SCREEN_H) {
        const uint8_t count = asset.rle[i++];
        const uint8_t raw = asset.rle[i++];

        if (count == 0) {
            x = 0;
            ++y;
            continue;
        }

        g.fillRectPalette(x, y, count, 1, artworkPaletteValue(d, asset, raw));
        x += count;
    }
}

template <typename G>
RETRO_INLINE void drawArtworkStars(G& g, const SceneData& d,
                                   const artwork_theme::Asset& asset) {
    if ((asset.features & artwork_theme::FEATURE_STARS) == 0) return;

    // Generate stable candidate positions from a per-theme seed. No star list
    // or decoded mask is allocated in RAM.
    for (uint8_t i = 0; i < 40; ++i) {
        const uint32_t seed = mix32(asset.starSeed ^ (uint32_t)i * 2654435761U);
        const uint16_t x = (uint16_t)(seed % SCREEN_W);
        const uint16_t y = (uint16_t)((seed >> 16) % 150U);
        if (!artwork_theme::skyAllows(asset, x, y)) continue;

        uint8_t base = 21;
        if (d.cabinTwinkle == 1) {
            const uint32_t bucket = (d.frameMs + (seed & 2047U)) / 2400U;
            base = (mix32(seed ^ bucket) & 1U) ? 25 : 18;
        } else if (d.cabinTwinkle >= 2) {
            const uint32_t bucket = (d.frameMs + (seed & 2047U)) / 1100U;
            base = (uint8_t)(17 + ((mix32(seed ^ bucket) >> 5) & 12U));
        }

        g.setHue((i % 7U == 0U) ? asset.iceHue : asset.neutralHue);
        pixel(g, x, y, cabinLuma(d, base));

        if (d.cabinTwinkle >= 2 && (i % 10U == 0U)) {
            const uint32_t bucket = (d.frameMs + (seed & 1023U)) / 1700U;
            if ((mix32(seed ^ bucket) & 3U) == 0U) {
                const uint8_t sparkle = cabinLuma(d, 31);
                for (int sx = (int)x - 1; sx <= (int)x + 1; ++sx) {
                    if (sx >= 0 && sx < SCREEN_W &&
                        artwork_theme::skyAllows(asset, (uint16_t)sx, y)) {
                        pixel(g, sx, y, sparkle);
                    }
                }
                for (int sy = (int)y - 1; sy <= (int)y + 1; ++sy) {
                    if (sy >= 0 && sy < SCREEN_H &&
                        artwork_theme::skyAllows(asset, x, (uint16_t)sy)) {
                        pixel(g, x, sy, sparkle);
                    }
                }
            }
        }
    }
}

template <typename G>
RETRO_INLINE void drawArtworkMoon(G& g, const MoonCache& moon,
                                  const SceneData& d,
                                  const artwork_theme::Asset& asset) {
    if ((asset.features & artwork_theme::FEATURE_MOON) == 0) return;

    const int cx = asset.moonX;
    const int cy = asset.moonY;
    const uint8_t darkLum = cabinLuma(d, 2);
    const uint8_t litLum = cabinLuma(d, 44);

    // Per-pixel clipping is intentional here. It is only ~700 mask checks and
    // guarantees a low moon remains behind mountain/tree silhouettes.
    for (int i = 0; i < MOON_RADIUS * 2 + 1; ++i) {
        const int yy = cy + i - MOON_RADIUS;
        if (yy < 0 || yy >= SCREEN_H) continue;

        if (moon.diskWidth[i] > 0) {
            g.setHue(asset.neutralHue);
            const int left = cx + moon.diskLeft[i];
            for (int xx = left; xx < left + moon.diskWidth[i]; ++xx) {
                if (xx >= 0 && xx < SCREEN_W &&
                    artwork_theme::skyAllows(asset, (uint16_t)xx, (uint16_t)yy)) {
                    pixel(g, xx, yy, darkLum);
                }
            }
        }

        if (moon.litWidth[i] > 0) {
            g.setHue(asset.warmHue);
            const int left = cx + moon.litLeft[i];
            for (int xx = left; xx < left + moon.litWidth[i]; ++xx) {
                if (xx >= 0 && xx < SCREEN_W &&
                    artwork_theme::skyAllows(asset, (uint16_t)xx, (uint16_t)yy)) {
                    pixel(g, xx, yy, litLum);
                }
            }
        }
    }
}

template <typename G>
RETRO_INLINE void drawArtworkLights(G& g, const SceneData& d,
                                    const artwork_theme::Asset& asset) {
    if ((asset.features & artwork_theme::FEATURE_LIGHTS) == 0 ||
        d.cabinGlow == 0 || asset.windowSpanCount == 0) {
        return;
    }

    for (uint16_t i = 0; i < asset.windowSpanCount; ++i) {
        const artwork_theme::WindowSpan& span = asset.windowSpans[i];
        uint8_t lum = cabinLuma(d, 30);

        if (d.cabinGlow >= 2) {
            const uint32_t offset = (uint32_t)span.component * 977U;
            const uint32_t bucket = (d.frameMs + offset) / 2300U;
            const uint32_t flicker = mix32(asset.starSeed ^ offset ^ bucket);
            lum = cabinLuma(d, (uint8_t)(32 + (flicker & 9U)));
        }

        g.setHue(asset.warmHue);
        fill(g, span.x, span.y, span.len, 1, lum);
    }
}

template <typename G>
RETRO_INLINE void drawArtworkDayBar(G& g, uint32_t secondsToday, int y) {
    const int x = 40;
    const int w = 256;
    const int innerX = x + 2;
    const int innerY = y + 1;
    const int innerW = w - 4;
    int progress = (int)(((uint64_t)secondsToday * (uint64_t)innerW) / 86400ULL);
    progress = clampInt(progress, 0, innerW);

    fill(g, x, y, w, 6, 7);
    fill(g, innerX, innerY, innerW, 4, 3);
    if (progress > 0) fill(g, innerX, innerY, progress, 4, 20);
    if (progress > 0) fill(g, innerX + progress - 1, y, 2, 6, 30);
}

template <typename G>
RETRO_INLINE void drawArtworkClock(G& g, const SceneData& d,
                                   const artwork_theme::Asset& asset,
                                   int dx, int dy, uint8_t c) {
    char timeText[8];
    if (d.use24Hour) {
        snprintf(timeText, sizeof(timeText), "%02d%c%02d",
                 d.hour24, ((d.second & 1) == 0) ? ':' : ' ', d.minute);
    } else {
        snprintf(timeText, sizeof(timeText), "%d%c%02d",
                 d.hour12, ((d.second & 1) == 0) ? ':' : ' ', d.minute);
    }

    const int w = textWidthFx(timeText, asset.layout.clockScale);
    const int x = (SCREEN_W - w) / 2 + dx;
    const int y = asset.layout.clockY + dy;
    drawCabinSafeTextFx(g, x, y, timeText, asset.layout.clockScale, c);

    if (!d.use24Hour) {
        drawCabinSafeTextFx(g, x + w + 3, y + asset.layout.suffixDy,
                            d.pm ? "PM" : "AM",
                            asset.layout.suffixScale,
                            c > 14 ? c - 14 : c);
    }
}

template <typename G>
RETRO_INLINE void drawGeneratedArtworkTheme(G& g, const SceneData& d,
                                            const SceneCache& cache,
                                            const artwork_theme::Asset& asset) {
    drawArtworkBackground(g, d, asset);
    drawArtworkStars(g, d, asset);
    drawArtworkMoon(g, cache.moon, d, asset);
    drawArtworkLights(g, d, asset);

    g.setHue(asset.neutralHue);

    const uint8_t night = nightLevel(d);
    const uint8_t clockLum = scaleLuma(dimForNight(54, night, d.nightBrightnessPct),
                                       d.clockBrightnessPct);
    const uint8_t primaryLum = dimForNight(48, night, d.nightBrightnessPct);
    const uint8_t secondaryLum = dimForNight(39, night, d.nightBrightnessPct);
    const uint8_t quietLum = dimForNight(27, night, d.nightBrightnessPct);

    int dx = 0, dy = 0;
    burnInDrift(d, dx, dy);

    drawCabinSafeTextFx(g,
                        asset.layout.dateX + dx,
                        asset.layout.dateY + dy,
                        cache.text.dateText,
                        asset.layout.dateScale,
                        secondaryLum);

    drawWeatherIcon(g,
                    asset.layout.weatherIconX + dx,
                    asset.layout.weatherIconY + dy,
                    d.weatherValid ? d.condition : CONDITION_UNKNOWN,
                    primaryLum);

    drawTemperatureCached(g,
                          asset.layout.tempRightX + dx,
                          asset.layout.tempY + dy,
                          cache.text.tempText,
                          cache.text.tempUnit,
                          primaryLum);

    char unitText[2] = {cache.text.tempUnit, 0};
    const int tempLeft = (asset.layout.tempRightX + dx) -
        (textWidthFx(cache.text.tempText, SCALE_135) + 9 +
         textWidthFx(unitText, SCALE_135));
    if (d.showWeatherText) {
        drawWeatherDescriptor(g,
                              tempLeft,
                              asset.layout.weatherDescY + dy,
                              d.weatherValid ? d.condition : CONDITION_UNKNOWN,
                              quietLum);
    }

    drawArtworkClock(g, d, asset, dx, dy, clockLum);

    drawCabinSafeTextFx(g,
                        asset.layout.eventLabelX + dx,
                        asset.layout.eventLabelY + dy,
                        "NEXT",
                        asset.layout.eventLabelScale,
                        secondaryLum);
    drawCabinSafeTextFx(g,
                        asset.layout.eventX + dx,
                        asset.layout.eventY + dy,
                        cache.text.eventText,
                        asset.layout.eventScale,
                        primaryLum);

    if (d.calendarValid && !d.calendarFresh) {
        const int eventW = textWidthFx(cache.text.eventText, asset.layout.eventScale);
        int markerX = asset.layout.eventX + dx + eventW + 3;
        if (markerX > asset.layout.eventMaxX) markerX = asset.layout.eventMaxX;
        drawTextFx(g, markerX, asset.layout.eventY - 1 + dy,
                   "*", SCALE_090, quietLum, 0);
    }

    drawNormalStatus(g, d, dx, dy, quietLum);
    if (d.showDayBar && asset.layout.dayBarY >= 0) {
        drawArtworkDayBar(g, d.secondsToday, asset.layout.dayBarY);
    }

    g.setHue(asset.neutralHue);
}

template <typename G>
RETRO_INLINE void render(G& g, const SceneData& d, SceneCache& cache) {
    g.setHue(0);
    prepareSceneCache(cache, d);
    if(d.theme!=THEME_FLIP_CLOCK || !d.timeValid || d.diagnosticsMode) cache.flap.reset();

    if (d.diagnosticsMode) {
        drawDiagnostics(g, d);
        if (d.wifiResetPercent > 0) drawResetOverlay(g, d.wifiResetPercent);
        return;
    }

    if (d.timeValid && d.theme == THEME_RPG) {
        drawRpgTheme(g, d, cache);
        if (d.wifiResetPercent > 0) drawResetOverlay(g, d.wifiResetPercent);
        return;
    }
    if (d.timeValid && d.theme == THEME_DIGITAL_RAIN) {
        drawDigitalRainTheme(g, d, cache);
        if (d.wifiResetPercent > 0) drawResetOverlay(g, d.wifiResetPercent);
        return;
    }
    if (d.timeValid && d.theme == THEME_FLIP_CLOCK) {
        drawFlipClockTheme(g, d, cache);
        if (d.wifiResetPercent > 0) drawResetOverlay(g, d.wifiResetPercent);
        return;
    }
    if (d.timeValid && d.theme == THEME_MOONLIT_CABIN) {
        drawMoonlitCabinTheme(g, d, cache);
        if (d.wifiResetPercent > 0) drawResetOverlay(g, d.wifiResetPercent);
        return;
    }
    if (d.timeValid) {
        const artwork_theme::Asset* asset = artworkTheme(d.theme);
        if (asset) {
            drawGeneratedArtworkTheme(g, d, cache, *asset);
            if (d.wifiResetPercent > 0) drawResetOverlay(g, d.wifiResetPercent);
            return;
        }
    }

    fill(g, 0, 0, SCREEN_W, SCREEN_H, 0);
    drawSkyline(g, d, cache);

    if (!d.timeValid) {
        drawTextFx(g, SAFE_LEFT, 12, "RETRO CRT CLOCK", SCALE_100, 32, 0);
        drawSyncClock(g, 44);
        const char* sync = "SYNC TIME";
        const int syncW = textWidthFx(sync, SCALE_100);
        drawTextFx(g, (SCREEN_W - syncW) / 2, 151, sync, SCALE_100, 30, 0);
        if (!d.wifiConnected) drawTextFx(g, SAFE_LEFT, 203, "OFFLINE", SCALE_100, 28, 0);
        if (d.wifiResetPercent > 0) drawResetOverlay(g, d.wifiResetPercent);
        return;
    }

    const uint8_t night = nightLevel(d);
    const uint8_t clockLum = scaleLuma(dimForNight(54, night, d.nightBrightnessPct), d.clockBrightnessPct);
    const uint8_t primaryLum = dimForNight(47, night, d.nightBrightnessPct);
    const uint8_t secondaryLum = dimForNight(42, night, d.nightBrightnessPct);
    const uint8_t quietLum = dimForNight(29, night, d.nightBrightnessPct);

    int dx = 0, dy = 0;
    burnInDrift(d, dx, dy);

    // Header: move the date/weather cluster down a bit for more breathing room
    // at the top edge, and pull the icon tighter to the temperature block.
    static constexpr int HEADER_Y = 18;
    static constexpr int WEATHER_ICON_X = 244;
    static constexpr int WEATHER_ICON_Y = 15;
    static constexpr int WEATHER_TEXT_Y = 18;
    static constexpr int WEATHER_DESC_Y = 30;

    drawTextFx(g, SAFE_LEFT + dx, HEADER_Y + dy,
               cache.text.dateText, SCALE_135, secondaryLum, 0);

    drawWeatherIcon(g, WEATHER_ICON_X + dx, WEATHER_ICON_Y + dy,
                    d.weatherValid ? d.condition : CONDITION_UNKNOWN,
                    primaryLum);
    drawTemperatureCached(g, SAFE_RIGHT + dx, WEATHER_TEXT_Y + dy,
                          cache.text.tempText, cache.text.tempUnit, primaryLum);
    char tempUnitText[2] = {cache.text.tempUnit, 0};
    const int tempNumW = textWidthFx(cache.text.tempText, SCALE_135);
    const int tempUnitW = textWidthFx(tempUnitText, SCALE_135);
    const int tempDegreeW = 9;
    const int tempLeft = (SAFE_RIGHT + dx) - (tempNumW + tempDegreeW + tempUnitW);
    if (d.showWeatherText) {
        drawWeatherDescriptor(g, tempLeft, WEATHER_DESC_Y + dy,
                              d.weatherValid ? d.condition : CONDITION_UNKNOWN,
                              quietLum);
    }
    if (d.weatherValid && !d.weatherFresh) {
        drawTextFx(g, 317 + dx, 41 + dy, "*", SCALE_100, quietLum, 0);
    }

    // Hero clock, visually centered.
    drawClock(g, dx, dy, d.hour12, d.hour24, d.minute, d.second,
              d.pm, d.use24Hour, clockLum);

    // Calendar sits just below the hero time.
    drawTextFx(g, 46 + dx, 147 + dy, "NEXT", SCALE_115, secondaryLum, 0);
    drawTextFx(g, 46 + dx, 162 + dy, cache.text.eventText, SCALE_155, primaryLum, 0);
    if (d.calendarValid && !d.calendarFresh) {
        const int eventW = textWidthFx(cache.text.eventText, SCALE_155);
        int markerX = 46 + dx + eventW + 3;
        if (markerX > SAFE_RIGHT - 8) markerX = SAFE_RIGHT - 8;
        drawTextFx(g, markerX, 161 + dy, "*", SCALE_100, quietLum, 0);
    }

    drawNormalStatus(g, d, dx, dy, quietLum);
    if (d.showDayBar) drawDayHorizon(g, d.secondsToday);

    if (d.wifiResetPercent > 0) drawResetOverlay(g, d.wifiResetPercent);
}

} // namespace retro
