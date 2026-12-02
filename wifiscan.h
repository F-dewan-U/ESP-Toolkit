// Wi-Fi scanner: async scans, bounded history, security analysis, channel congestion scoring
#pragma once
#include "traffic.h"

struct SeenNet { bool used; char ssid[33]; uint8_t bssid[6], ch, enc; int8_t rssi, best; uint32_t first, last; uint16_t hits; };
const int NSEEN = 40;
SeenNet seen[NSEEN];
struct ScanH { uint32_t t; uint8_t n, open, weak, best; int8_t top; };
ScanH shist[12]; uint8_t shN = 0, shH = 0;
uint16_t chRing[4][14]; uint8_t chRingN = 0, chRingH = 0;
uint32_t lastAutoScan = 0, lastScanEnd = 0;

const char *encName(uint8_t e) {
  switch (e) {
    case ENC_TYPE_NONE: return "Open";
    case ENC_TYPE_WEP: return "WEP";
    case ENC_TYPE_TKIP: return "WPA";
    case ENC_TYPE_CCMP: return "WPA2";
    case ENC_TYPE_AUTO: return "WPA/WPA2";
    default: return "Secured";
  }
}
// 0 open, 1 broken (WEP), 2 weak (WPA TKIP or mixed mode), 3 good (WPA2 CCMP)
uint8_t secLevel(uint8_t e) {
  switch (e) {
    case ENC_TYPE_NONE: return 0;
    case ENC_TYPE_WEP: return 1;
    case ENC_TYPE_CCMP: return 3;
    default: return 2;
  }
}
bool scanAllowed() { return cfg.mode == M_TOOLKIT && apOn; }

bool scanStart() {
  if (!scanAllowed()) return false;
  if (WiFi.scanComplete() == WIFI_SCAN_RUNNING) return true;
  WiFi.scanDelete();
  WiFi.scanNetworksAsync([](int) {}, true);
  scanning = true;
  return true;
}

static void seenUpdate(const String &ss, const uint8_t *bssid, int ch, int rssi, uint8_t enc) {
  int slot = -1; uint32_t oldest = 0xFFFFFFFF; int oi = 0;
  for (int i = 0; i < NSEEN; i++) {
    if (seen[i].used && !memcmp(seen[i].bssid, bssid, 6)) { slot = i; break; }
    if (!seen[i].used) { if (slot < 0) slot = -2 - i; }
    else if (seen[i].last < oldest) { oldest = seen[i].last; oi = i; }
  }
  bool fresh = false;
  if (slot <= -2) { slot = -2 - slot; fresh = true; }
  else if (slot < 0) { slot = oi; fresh = true; }
  SeenNet &s = seen[slot];
  uint32_t t = epochNow() ? epochNow() : millis() / 1000;
  if (fresh) { memset(&s, 0, sizeof s); s.used = true; memcpy(s.bssid, bssid, 6); s.first = t; s.best = -127; }
  strncpy(s.ssid, ss.c_str(), 32); s.ssid[32] = 0;
  s.ch = ch; s.enc = enc; s.rssi = rssi; if (rssi > s.best) s.best = rssi; s.last = t; if (s.hits < 65535) s.hits++;
}

void scanIngest(int n) {
  float acc[14] = {0};
  uint8_t open = 0, weak = 0; int8_t top = -127;
  for (int i = 0; i < n; i++) {
    int c = WiFi.channel(i), r = WiFi.RSSI(i);
    uint8_t e = WiFi.encryptionType(i);
    if (secLevel(e) == 0) open++;
    if (secLevel(e) < 3) weak++;
    if (r > top) top = r;
    seenUpdate(WiFi.SSID(i), WiFi.BSSID(i), c, r, e);
    float w = (r + 100) / 60.0f; if (w > 1) w = 1; if (w < 0.05f) w = 0.05f;
    for (int k = 1; k <= 13; k++) {
      float o = 1.0f - abs(k - c) / 5.0f;
      if (o > 0) acc[k] += w * o * 100.0f;
    }
  }
  for (int k = 1; k <= 13; k++) chRing[chRingH][k] = acc[k] > 65000 ? 65000 : (uint16_t)acc[k];
  chRingH = (chRingH + 1) % 4; if (chRingN < 4) chRingN++;
  uint16_t avg[14]; int best = 1;
  for (int k = 1; k <= 13; k++) { uint32_t s = 0; for (int j = 0; j < chRingN; j++) s += chRing[j][k]; avg[k] = s / chRingN; }
  const int pick[3] = {1, 6, 11};
  for (int j = 1; j < 3; j++) if (avg[pick[j]] < avg[best]) best = pick[j];
  ScanH &h = shist[shH];
  h.t = epochNow() ? epochNow() : millis() / 1000; h.n = n > 255 ? 255 : n; h.open = open; h.weak = weak; h.best = best; h.top = top;
  shH = (shH + 1) % 12; if (shN < 12) shN++;
  lastScanEnd = millis();
}

void scanPoll() {  // call from loop: picks up async results without blocking
  if (!scanning) return;
  int n = WiFi.scanComplete();
  if (n == WIFI_SCAN_RUNNING) return;
  scanning = false;
  if (n >= 0) scanIngest(n); else logEvent(1, "Wi-Fi scan failed");
}
void scanAuto() {
  if (!cfg.scanEvery || scanning || !scanAllowed()) return;
  if (cfg.scanSkip && WiFi.softAPgetStationNum() > 0) return;
  if (millis() - lastAutoScan < (uint32_t)cfg.scanEvery * 1000UL) return;
  lastAutoScan = millis();
  scanStart();
}
String chAvgJson() {
  String s = "[0";
  for (int k = 1; k <= 13; k++) { uint32_t t = 0; for (int j = 0; j < chRingN; j++) t += chRing[j][k]; s += ','; s += chRingN ? t / chRingN : 0; }
  return s + "]";
}
