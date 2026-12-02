// System layer: event log, crash-loop protection, memory recovery, LED, NTP, restart scheduler
#pragma once
#include "config.h"

enum { EV_BOOT = 1, EV_OUTAGE = 2, EV_RECOVER = 4, EV_WEAK = 8, EV_SECURITY = 16, EV_SYSTEM = 32 };

struct LogE { uint32_t ep, up; uint8_t lvl; char m[60]; };
LogE logs[32]; uint8_t logCnt = 0, logHead = 0;
String tgQ;  // pending Telegram text, sent by tgStep()

bool timeOk() { return time(nullptr) > 1700000000L; }
uint32_t epochNow() { return timeOk() ? (uint32_t)time(nullptr) : 0; }
bool localTm(struct tm &o) {
  if (!timeOk()) return false;
  time_t t = time(nullptr) + (time_t)cfg.tzMin * 60;
  gmtime_r(&t, &o);
  return true;
}
void logEvent(uint8_t lvl, const String &m) {  // lvl 0 info, 1 warning, 2 error. RAM only: no flash wear
  LogE &e = logs[logHead];
  e.ep = epochNow(); e.up = millis() / 1000; e.lvl = lvl;
  memset(e.m, 0, sizeof e.m); strncpy(e.m, m.c_str(), sizeof e.m - 1);
  logHead = (logHead + 1) % 32; if (logCnt < 32) logCnt++;
}
void notify(uint8_t bit, const String &m) {
  if (cfg.tgOn && (cfg.tgMask & bit) && cfg.tgToken.length() && cfg.tgChat.length() && tgQ.length() < 300) { tgQ += m; tgQ += '\n'; }
}
void evt(uint8_t lvl, uint8_t bit, const String &m) { logEvent(lvl, m); if (bit) notify(bit, m); }

/* ---------- crash-loop protection (RTC memory survives resets, not power loss) ---------- */
struct RtcD { uint32_t magic, crashes, boots, chk; } rtc;
uint32_t rtcChk(const RtcD &r) { return r.magic ^ (r.crashes * 2654435761u) ^ (r.boots * 40503u); }
void rtcSave() { rtc.chk = rtcChk(rtc); ESP.rtcUserMemoryWrite(0, (uint32_t *)&rtc, sizeof rtc); }
bool stableMarked = false;
void bootCheck() {
  ESP.rtcUserMemoryRead(0, (uint32_t *)&rtc, sizeof rtc);
  if (rtc.magic != 0x45535450 || rtc.chk != rtcChk(rtc)) { rtc.magic = 0x45535450; rtc.crashes = 0; rtc.boots = 0; }
  struct rst_info *ri = ESP.getResetInfoPtr();
  uint32_t r = ri ? ri->reason : 0;
  if (r == REASON_WDT_RST || r == REASON_EXCEPTION_RST || r == REASON_SOFT_WDT_RST) rtc.crashes++;
  rtc.boots++;
  rtcSave();
  safeBoot = rtc.crashes >= 3;  // three unclean resets in a row: start in Hotspot only with defaults for the radio
}
void stableTick() {
  if (!stableMarked && millis() > 120000UL) {
    stableMarked = true;
    if (rtc.crashes) { rtc.crashes = 0; rtcSave(); }
  }
}

/* ---------- memory guard ---------- */
uint32_t minHeap = 0xFFFFFFFF, memTrims = 0, lowSince = 0, lastMem = 0;
bool scanning = false;  // set by scan manager
void memGuard() {
  uint32_t now = millis();
  if (now - lastMem < 2000) return;
  lastMem = now;
  uint32_t fh = ESP.getFreeHeap();
  if (fh < minHeap) minHeap = fh;
  if (!cfg.memRec) return;
  if (fh < 9000) {
    if (!lowSince) {
      lowSince = now ? now : 1;
      if (!scanning) WiFi.scanDelete();  // stage 1: drop cached scan results
      tgQ = ""; memTrims++;
      logEvent(1, "Low memory: caches cleared (" + String(fh) + " B free)");
    }
    if (now - lowSince > 30000UL && fh < 7000) {  // stage 2: controlled restart
      logEvent(2, "Memory did not recover: restarting");
      cfgSave();
      scheduleRestart(500);
    }
  } else lowSince = 0;
}

/* ---------- LED (NodeMCU on-board LED is active low) ---------- */
void ledSet(bool on) { digitalWrite(LED_BUILTIN, on ? LOW : HIGH); }
void ledInit() { pinMode(LED_BUILTIN, OUTPUT); ledSet(false); }
void ledTick() {
  uint32_t t = millis();
  switch (cfg.led) {
    case 0: ledSet(false); break;
    case 1: ledSet(true); break;
    case 2: ledSet((t % 2000) < 80); break;  // heartbeat
    default: {                               // status: fast blink = no router/internet, slow pulse = healthy
      bool good = WiFi.status() == WL_CONNECTED && inetUp;
      if (cfg.mode == M_HOTSPOT) good = true;
      ledSet(good ? (t % 3000) < 60 : (t % 500) < 250);
    }
  }
}

/* ---------- NTP ---------- */
bool ntpStarted = false;
void ntpTick() {
  if (!cfg.ntpOn || ntpStarted || WiFi.status() != WL_CONNECTED) return;
  configTime(0, 0, "pool.ntp.org", "time.google.com");  // local time = UTC + cfg.tzMin (no DST handling)
  ntpStarted = true;
}

/* ---------- restart scheduler ---------- */
int lastRestartKey = -1;
void restartSched() {
  if (safeBoot || restartAt) return;
  uint32_t up = millis() / 1000;
  if (cfg.restartH && up > (uint32_t)cfg.restartH * 3600UL) {
    logEvent(0, "Scheduled restart (interval)");
    cfgSave(); scheduleRestart(500); return;
  }
  struct tm t;
  if (cfg.restartAt >= 0 && up > 300 && localTm(t)) {
    int key = t.tm_yday + t.tm_year * 400;
    if (t.tm_hour * 60 + t.tm_min == cfg.restartAt && key != lastRestartKey) {
      lastRestartKey = key;
      logEvent(0, "Scheduled restart (daily)");
      cfgSave(); scheduleRestart(500);
    }
  }
}
