// Bo Sevana Buduras Malava - Premium 15-inch halo (288 addressable LEDs)  |  D WOLF LABS
// ESP32 (30-pin DevKit) + FastLED. Board: "ESP32 Dev Module". All settings are in config.h.
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <EEPROM.h>
#include <FastLED.h>
#include <time.h>
#include <sys/time.h>
#include "config.h"
#include "HaloCoverage.h"
#include "animations.h"
#include "webpage.h"
#include "images.h"

CRGB longLeds[LONG_LEDS];
CRGB shortLeds[SHORT_LEDS];
int16_t ledIdx[N_SPOKES][RINGS];   // index inside its strip, -1 = no LED there
bool    spokeLong[N_SPOKES];

struct Settings {
  uint8_t  anim = 0;       // 0..4
  uint8_t  speed = 3;      // 1..5
  uint8_t  bright = 70;    // 10..100
  bool     schedOn = false;
  uint16_t onMin = 18 * 60;
  uint16_t offMin = 22 * 60;
  uint8_t  cov = 100;      // 0..100
  uint8_t  gap = 0;        // 0 sweep, 1 centred
  int16_t  tzMin = 330;    // minutes east of UTC (Sri Lanka)
} cfg;

ESP8266WebServer server(80);
HaloCoverage coverage;
String apPass = AP_DEFAULT_PASS;
String apSsid;
static const float SPEED_TABLE[5] = {0.5f, 0.75f, 1.0f, 1.4f, 2.0f};

// ---------------- LED map ----------------
// Long line: out along long 1 (spoke 3), back along long 2 (spoke 5), ... clockwise.
// Short line: starts at the short spoke after long 2 (spoke 6), outward first, then serpentine.
void buildMap() {
  for (int i = 0; i < N_SPOKES; i++) {
    for (int r = 0; r < RINGS; r++) ledIdx[i][r] = -1;
    spokeLong[i] = (i % 2 == 1);
    if (spokeLong[i]) {
      int n = ((i - LONG1_SPOKE + N_SPOKES) % N_SPOKES) / 2 + 1;          // 1..18
      for (int r = 0; r < RINGS; r++) {
        int k = (n % 2 == 1) ? r : (RINGS - 1 - r);
        ledIdx[i][r] = (n - 1) * LONG_LEN + k;
      }
    } else {
      int n = ((i - SHORT1_SPOKE + N_SPOKES) % N_SPOKES) / 2 + 1;         // 1..18
      for (int r = RINGS - SHORT_LEN; r < RINGS; r++) {
        int j = r - (RINGS - SHORT_LEN);
        int k = (n % 2 == 1) ? j : (SHORT_LEN - 1 - j);
        ledIdx[i][r] = (n - 1) * SHORT_LEN + k;
      }
    }
  }
}

// ---------------- settings ----------------
struct StoredSettings {
  uint32_t magic;
  uint8_t anim, speed, bright, schedOn;
  uint16_t onMin, offMin;
  uint8_t cov, gap;
  int16_t tzMin;
  char pass[64];
};
static const uint32_t SETTINGS_MAGIC = 0x48414C4FUL;

void loadSettings() {
  EEPROM.begin(512);
  StoredSettings saved;
  EEPROM.get(0, saved);
  if (saved.magic == SETTINGS_MAGIC) {
    cfg.anim = saved.anim; cfg.speed = saved.speed; cfg.bright = saved.bright;
    cfg.schedOn = saved.schedOn != 0; cfg.onMin = saved.onMin; cfg.offMin = saved.offMin;
    cfg.cov = saved.cov; cfg.gap = saved.gap; cfg.tzMin = saved.tzMin;
    if (saved.pass[0]) apPass = String(saved.pass);
  }
  if (cfg.anim >= A_COUNT) cfg.anim = 0;
  cfg.speed = constrain(cfg.speed, 1, 5);
  cfg.bright = constrain(cfg.bright, 10, 100);
  cfg.cov = constrain(cfg.cov, 0, 100);
  cfg.gap = cfg.gap ? 1 : 0;
  cfg.onMin %= 1440; cfg.offMin %= 1440;
  if (apPass.length() < 8 || apPass.length() > 63) apPass = AP_DEFAULT_PASS;
}
void saveSettings() {
  StoredSettings saved = {};
  saved.magic = SETTINGS_MAGIC;
  saved.anim = cfg.anim; saved.speed = cfg.speed; saved.bright = cfg.bright;
  saved.schedOn = cfg.schedOn ? 1 : 0; saved.onMin = cfg.onMin; saved.offMin = cfg.offMin;
  saved.cov = cfg.cov; saved.gap = cfg.gap; saved.tzMin = cfg.tzMin;
  apPass.toCharArray(saved.pass, sizeof(saved.pass));
  EEPROM.put(0, saved);
  EEPROM.commit();
}
uint32_t saveDueMs = 0; bool saveDue = false;
void saveSoon() { saveDue = true; saveDueMs = millis() + 2000; }

// ---------------- time ----------------
bool timeIsSet() { return time(nullptr) > 1700000000L; }
int localMinutes() {
  time_t t = time(nullptr) + (time_t)cfg.tzMin * 60;
  return (int)((t % 86400) / 60);
}
bool scheduleSaysOn() {
  if (!timeIsSet()) return TIME_UNKNOWN_HALO_ON;
  if (!cfg.schedOn) return true;
  int now = localMinutes();
  if (cfg.onMin == cfg.offMin) return true;
  if (cfg.onMin < cfg.offMin) return now >= cfg.onMin && now < cfg.offMin;
  return now >= cfg.onMin || now < cfg.offMin;
}

// ---------------- temperature protection ----------------
float tempC = 25.0f;
uint8_t tempState = 0;      // 0 ok, 1 warm (dimmed), 2 too hot (relay open), 3 sensor fault (relay open)
uint32_t lastTempMs = 0, bootMs = 0;
void updateTemperature() {
#if USE_NTC
  uint32_t sum = 0;
  for (int i = 0; i < 16; i++) sum += analogRead(PIN_NTC);
  // Convert ADC ratio to the divider voltage. NodeMCU A0 boards scale their
  // external A0 input to the ESP8266's 0-1.0V ADC range.
  float mv = (sum / 16.0f) * (3300.0f / 1023.0f);
  bool inGrace = (millis() - bootMs) < STARTUP_GRACE_MS;
  if (mv < 30.0f || mv > 3270.0f) {              // shorted or open thermistor
    if (!inGrace) tempState = 3;
    return;
  }
  float rn = NTC_R_FIXED * mv / (3300.0f - mv);
  tempC = 1.0f / (1.0f / 298.15f + logf(rn / NTC_R0) / NTC_BETA) - 273.15f;
  if (tempC >= TEMP_CUT_C) tempState = 2;
  else if (tempState == 2 || tempState == 3) { if (tempC < TEMP_RESUME_C) tempState = 0; }
  else if (tempC >= TEMP_DIM_C) tempState = 1;
  else if (tempState == 1 && tempC < TEMP_RESUME_C) tempState = 0;
  if (tempState == 3 && tempC < TEMP_RESUME_C) tempState = 0;
#else
  tempState = 0;
#endif
}

// ---------------- breathing helper ----------------
struct Breath { bool on = false; uint8_t pat = 0; uint32_t startMs = 0, endMs = 0; } br;
static const uint8_t BR_DUR[2][4] = {{4, 7, 8, 0}, {4, 4, 4, 4}};   // in, hold, out, rest (seconds)
void breathState(uint8_t &phase, float &p, uint32_t &leftS) {
  uint32_t now = millis();
  if (now >= br.endMs) { br.on = false; phase = 3; p = 0; leftS = 0; return; }
  const uint8_t *d = BR_DUR[br.pat];
  float cyc = d[0] + d[1] + d[2] + d[3];
  float t = fmodf((now - br.startMs) / 1000.0f, cyc);
  phase = 0;
  while (phase < 3 && t >= d[phase]) { t -= d[phase]; phase++; }
  p = d[phase] > 0 ? aClamp(t / d[phase]) : 0;
  leftS = (br.endMs - now + 999) / 1000;
}

// ---------------- power state machine ----------------
enum PState { P_OFF, P_STARTING, P_ON, P_STOPPING };
PState pstate = P_OFF;
float fadeLevel = 0; uint32_t pStartMs = 0; bool fastOut = false;
float animT = 0;
uint32_t lastFrameMs = 0;
uint32_t ledBlinkMs = 0; bool ledState = false;

void relay(bool on) { digitalWrite(PIN_RELAY, on ? HIGH : LOW); }
bool wantOn() {
  if (tempState >= 2) return false;
  if (br.on) return true;
  return scheduleSaysOn();
}
void blackout() { FastLED.clear(); FastLED.show(); }

void renderFrame(float dt) {
  static Frame fr;
  if (br.on) {
    uint8_t ph; float p; uint32_t left;
    breathState(ph, p, left);
    renderBreath(ph, p, fr);
  } else {
    animT += dt * SPEED_TABLE[cfg.speed - 1];
    if (animT > 86400.0f) animT -= 86400.0f;
    renderAnim(cfg.anim, fr, animT);
  }
  coverage.update();
  float master = fadeLevel * (cfg.bright / 100.0f) * (tempState == 1 ? 0.5f : 1.0f);
  for (int s = 0; s < N_SPOKES; s++) {
    float m = master * (br.on ? 1.0f : coverage.level(s));
    for (int r = 0; r < RINGS; r++) {
      int k = ledIdx[s][r];
      if (k < 0) continue;
      const Fc &c = fr[s][r];
      CRGB px((uint8_t)(aClamp(c.r * m / 255.f) * 255.f + 0.5f),
              (uint8_t)(aClamp(c.g * m / 255.f) * 255.f + 0.5f),
              (uint8_t)(aClamp(c.b * m / 255.f) * 255.f + 0.5f));
      if (spokeLong[s]) longLeds[k] = px; else shortLeds[k] = px;
    }
  }
  FastLED.show();
}

void powerTick(float dt) {
  uint32_t now = millis();
  bool want = wantOn();
  switch (pstate) {
    case P_OFF:
      if (want) { relay(true); pStartMs = now; pstate = P_STARTING; }
      break;
    case P_STARTING:
      if (now - pStartMs >= RELAY_SETTLE_MS) { fadeLevel = 0; pstate = P_ON; }
      break;
    case P_ON:
      if (!want) { fastOut = (tempState >= 2); pstate = P_STOPPING; break; }
      fadeLevel = fminf(1.0f, fadeLevel + dt / FADE_IN_S);
      renderFrame(dt);
      break;
    case P_STOPPING:
      if (want) { pstate = P_ON; break; }
      fadeLevel -= dt / (fastOut ? FADE_OUT_FAST_S : FADE_OUT_S);
      if (fadeLevel <= 0) {
        fadeLevel = 0; blackout(); delay(5); relay(false); pstate = P_OFF;
      } else renderFrame(dt);
      break;
  }
}

// ---------------- web ----------------
void sendJson(const String &s) { server.sendHeader("Cache-Control", "no-store"); server.send(200, "application/json", s); }

void handleState() {
  uint8_t ph = 3; float p = 0; uint32_t left = 0;
  if (br.on) breathState(ph, p, left);
  char b[420];
  snprintf(b, sizeof(b),
    "{\"on\":%d,\"anim\":%d,\"speed\":%d,\"bright\":%d,\"sched\":%d,\"onM\":%d,\"offM\":%d,\"cov\":%d,\"gap\":%d,"
    "\"timeSet\":%d,\"now\":%d,\"temp\":%d,\"breath\":{\"on\":%d,\"ph\":%d,\"left\":%u}}",
    (pstate == P_ON || pstate == P_STARTING) ? 1 : 0, cfg.anim, cfg.speed, cfg.bright, cfg.schedOn ? 1 : 0,
    cfg.onMin, cfg.offMin, cfg.cov, cfg.gap, timeIsSet() ? 1 : 0, timeIsSet() ? localMinutes() : 0,
    tempState, br.on ? 1 : 0, ph, (unsigned)left);
  sendJson(b);
}
void handleSet() {
  if (server.hasArg("anim"))   cfg.anim = constrain(server.arg("anim").toInt(), 0, A_COUNT - 1);
  if (server.hasArg("speed"))  cfg.speed = constrain(server.arg("speed").toInt(), 1, 5);
  if (server.hasArg("bright")) cfg.bright = constrain(server.arg("bright").toInt(), 10, 100);
  if (server.hasArg("sched"))  cfg.schedOn = server.arg("sched").toInt() != 0;
  if (server.hasArg("on"))     cfg.onMin = ((server.arg("on").toInt() % 1440) + 1440) % 1440;
  if (server.hasArg("off"))    cfg.offMin = ((server.arg("off").toInt() % 1440) + 1440) % 1440;
  if (server.hasArg("cov"))    cfg.cov = constrain(server.arg("cov").toInt(), 0, 100);
  if (server.hasArg("gap"))    cfg.gap = server.arg("gap").toInt() ? 1 : 0;
  coverage.set(cfg.cov); coverage.style = cfg.gap ? GAP_CENTERED : GAP_SWEEP;
  saveSoon();
  sendJson("{\"ok\":1}");
}
void handleTime() {
  if (server.hasArg("t")) {
    long t = server.arg("t").toInt();
    if (t > 1700000000L) { struct timeval tv = {(time_t)t, 0}; settimeofday(&tv, nullptr); }
  }
  if (server.hasArg("tz")) {
    int tz = constrain(server.arg("tz").toInt(), -720, 840);
    if (tz != cfg.tzMin) { cfg.tzMin = tz; saveSoon(); }
  }
  sendJson("{\"ok\":1}");
}
void handleBreath() {
  if (server.arg("run").toInt()) {
    br.pat = server.arg("pat").toInt() ? 1 : 0;
    int m = server.arg("min").toInt(); if (m != 5 && m != 10 && m != 15) m = 5;
    br.startMs = millis(); br.endMs = br.startMs + (uint32_t)m * 60000UL; br.on = true;
  } else br.on = false;
  sendJson("{\"ok\":1}");
}
bool wifiPending = false; uint32_t wifiApplyMs = 0; String wifiNewPass;
void handleWifi() {
  String p = server.arg("p");
  if (p.length() < 8 || p.length() > 63) { server.send(400, "application/json", "{\"ok\":0}"); return; }
  wifiNewPass = p; wifiPending = true; wifiApplyMs = millis() + 1500;
  sendJson("{\"ok\":1}");
}
static void sendImg(const char *type, const uint8_t *d, size_t n) {
  server.sendHeader("Cache-Control", "public, max-age=86400");
  server.send_P(200, type, (PGM_P)d, n);
}
static const char MANIFEST[] PROGMEM =
  "{\"name\":\"බෝසෙවන බුදුරැස් මාලාව\",\"short_name\":\"බුදුරැස්\",\"start_url\":\"/\",\"scope\":\"/\","
  "\"display\":\"standalone\",\"orientation\":\"portrait\",\"background_color\":\"#f2e4d2\",\"theme_color\":\"#f2e4d2\","
  "\"icons\":[{\"src\":\"/icon-192.png\",\"sizes\":\"192x192\",\"type\":\"image/png\",\"purpose\":\"any\"},"
  "{\"src\":\"/icon-512.png\",\"sizes\":\"512x512\",\"type\":\"image/png\",\"purpose\":\"any\"}]}";
void startAP() {
  WiFi.mode(WIFI_AP);
  WiFi.softAP(apSsid.c_str(), apPass.c_str());
}

void setup() {
  pinMode(PIN_RELAY, OUTPUT); relay(false);       // relay open until we say so
  pinMode(PIN_STATUS, OUTPUT); digitalWrite(PIN_STATUS, LOW);
  bootMs = millis();
  Serial.begin(115200);
  buildMap();
  loadSettings();
  coverage.target = coverage.current = cfg.cov; coverage.style = cfg.gap ? GAP_CENTERED : GAP_SWEEP;
  FastLED.addLeds<WS2812B, PIN_LONG, COLOR_ORDER>(longLeds, LONG_LEDS);
  FastLED.addLeds<WS2812B, PIN_SHORT, COLOR_ORDER>(shortLeds, SHORT_LEDS);
  FastLED.setDither(0);
  FastLED.setBrightness(255);
  FastLED.setMaxPowerInVoltsAndMilliamps(MAX_VOLTS, MAX_MILLIAMPS);
  FastLED.clear(true);
  uint32_t id = ESP.getChipId(); char suf[8];
  snprintf(suf, sizeof(suf), "%04X", (unsigned)(id & 0xFFFF));
  apSsid = String(AP_SSID_PREFIX) + suf;
  startAP();
  server.on("/", HTTP_GET, []() { server.send_P(200, "text/html; charset=utf-8", PAGE_HTML); });
  server.on("/hero.jpg", HTTP_GET, []() { sendImg("image/jpeg", HERO_JPG, HERO_JPG_LEN); });
  server.on("/logo.png", HTTP_GET, []() { sendImg("image/png", LOGO_PNG, LOGO_PNG_LEN); });
  server.on("/icon-192.png", HTTP_GET, []() { sendImg("image/png", ICON192_PNG, ICON192_PNG_LEN); });
  server.on("/icon-512.png", HTTP_GET, []() { sendImg("image/png", ICON512_PNG, ICON512_PNG_LEN); });
  server.on("/manifest.json", HTTP_GET, []() { server.sendHeader("Cache-Control", "public, max-age=86400"); server.send_P(200, "application/manifest+json; charset=utf-8", MANIFEST); });
  server.on("/api/state", HTTP_GET, handleState);
  server.on("/api/set", HTTP_GET, handleSet);
  server.on("/api/time", HTTP_GET, handleTime);
  server.on("/api/breath", HTTP_GET, handleBreath);
  server.on("/api/wifi", HTTP_GET, handleWifi);
  server.onNotFound([]() { server.sendHeader("Location", "http://192.168.4.1/"); server.send(302, "text/plain", ""); });
  server.begin();
  Serial.printf("Halo ready. Wi-Fi: %s\n", apSsid.c_str());
  lastFrameMs = millis();
}

void loop() {
  server.handleClient();
  uint32_t now = millis();
  if (now - lastTempMs >= 1000) { lastTempMs = now; updateTemperature(); }
  if (saveDue && (int32_t)(now - saveDueMs) >= 0) { saveDue = false; saveSettings(); }
  if (wifiPending && (int32_t)(now - wifiApplyMs) >= 0) {
    wifiPending = false; apPass = wifiNewPass;
    saveSettings();
    WiFi.softAPdisconnect(true); delay(100); startAP();
  }
  // status LED: solid = running, off = idle, 2 Hz = warm, 5 Hz = protection active
  uint32_t period = tempState >= 2 ? 100 : (tempState == 1 ? 250 : 0);
  if (period) { if (now - ledBlinkMs >= period) { ledBlinkMs = now; ledState = !ledState; digitalWrite(PIN_STATUS, ledState); } }
  else digitalWrite(PIN_STATUS, pstate == P_OFF ? LOW : HIGH);

  if (now - lastFrameMs >= FRAME_MS) {
    float dt = (now - lastFrameMs) / 1000.0f;
    lastFrameMs = now;
    powerTick(dt);
  }
}
