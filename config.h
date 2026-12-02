// ESP-Toolkit PRO v2.1 - shared includes, globals, configuration storage
#pragma once
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266mDNS.h>
#include <DNSServer.h>
#include <WiFiClientSecure.h>
#include <LittleFS.h>
#include <Updater.h>
#include <time.h>
#include <lwip/dns.h>
extern "C" {
#include <user_interface.h>
}
#if LWIP_FEATURES && !LWIP_IPV6
#include <lwip/napt.h>
#include <lwip/dns.h>
#include <lwip/netif.h>
#include <lwip/pbuf.h>
#include <LwipDhcpServer.h>
#define HAVE_NAPT 1
#else
#define HAVE_NAPT 0
#endif

#define FW_LABEL "ESP-Toolkit PRO v2.1"
#define FW_VER "2.1.0"
enum { M_TOOLKIT = 0, M_HOTSPOT = 1, M_REPEATER = 2 };
#define NDEV 12
#define NRULE 12
#define NPROF 5
#define NTGT 6
#define NAPT_ENTRIES 400

static const char DEF_SSID[] = "ESP-Toolkit";
static const char DEF_PASS[] = "Toolkit8266";

struct Prof { String ssid, pass; };
struct Rule { bool used = false, en = false; uint8_t act = 0, proto = 0, pfx = 0; uint16_t port = 0; uint32_t ip = 0, hits = 0; };  // act 0 block, 1 allow

struct Dev {
  uint8_t mac[6]; bool used, pinned, blocked, allowed, online; char name[17];
  uint32_t downKbps, upKbps, quotaMB, ip, lastSeen;
  uint64_t rx, tx, rxP, txP;           // rx = sent by device (upload), tx = sent to device (download)
  uint32_t rxRate, txRate, upTok, upT, dnTok, dnT;
};

struct Cfg {
  String apSsid = DEF_SSID, apPass = DEF_PASS, adminPass = DEF_PASS;
  uint8_t chan = 6, mode = M_TOOLKIT;
  uint32_t apIp = 0, apMask = 0;
  bool staStatic = false; uint32_t sIp = 0, sGw = 0, sMask = 0, sDns = 0;
  uint32_t dns1 = 0, dns2 = 0;
  Prof prof[NPROF]; int8_t active = 0; bool roam = true;
  uint16_t scanEvery = 0; bool scanSkip = true; int16_t weakDbm = -80; bool weakAlert = true;
  bool guest = false, fw = false; uint8_t macMode = 0;  // macMode 0 = block list, 1 = allow list only
  Rule rules[NRULE];
  uint32_t capMB = 0; uint8_t capDay = 1; uint64_t usedBytes = 0; uint32_t capKey = 0;
  String tgToken, tgChat; bool tgOn = false; uint8_t tgMask = 0x3F;
  int16_t tzMin = 360; bool ntpOn = true;
  uint16_t restartH = 0; int16_t restartAt = -1;
  int16_t hsFrom = -1, hsTo = -1;
  uint8_t led = 2; bool memRec = true, mon = true;
  String targets[NTGT];
  String speedUrl = "http://speed.hetzner.de/1MB.bin";
  String lastVer;
} cfg;

Dev devs[NDEV];
ESP8266WebServer server(80);
DNSServer dns;
bool fsOK = false, dnsOn = false, naptOn = false, apOn = true, inetUp = false, safeBoot = false;
String naptMsg;
uint32_t restartAt = 0;
bool cfgDirty = false; uint32_t cfgDirtyAt = 0;

/* ---------- small helpers ---------- */
String je(const String &s) {
  String o; o.reserve(s.length() + 4);
  for (unsigned i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '"' || c == '\\') { o += '\\'; o += c; }
    else if ((uint8_t)c < 0x20) o += ' ';
    else o += c;
  }
  return o;
}
String ipStr(uint32_t v) { return IPAddress(v).toString(); }
String macStr(const uint8_t *m) {
  char b[18];
  snprintf(b, sizeof b, "%02X:%02X:%02X:%02X:%02X:%02X", m[0], m[1], m[2], m[3], m[4], m[5]);
  return String(b);
}
int hexv(char c) { if (c >= '0' && c <= '9') return c - '0'; if (c >= 'a' && c <= 'f') return c - 'a' + 10; if (c >= 'A' && c <= 'F') return c - 'A' + 10; return -1; }
bool parseMac(const String &s, uint8_t *o) {
  if (s.length() != 17) return false;
  for (int i = 0; i < 6; i++) {
    int a = hexv(s[i * 3]), b = hexv(s[i * 3 + 1]);
    if (a < 0 || b < 0 || (i < 5 && s[i * 3 + 2] != ':')) return false;
    o[i] = (a << 4) | b;
  }
  return true;
}
bool clean(const String &s) {
  for (unsigned i = 0; i < s.length(); i++) if ((uint8_t)s[i] < 0x20 || s[i] == 0x7F) return false;
  return true;
}
bool isNum(const String &s) {
  if (!s.length()) return false;
  for (unsigned i = 0; i < s.length(); i++) if (!isdigit((unsigned char)s[i])) return false;
  return true;
}
int split(const String &s, char sep, String *out, int mx) {
  int n = 0, st = 0, L = s.length();
  for (int i = 0; i <= L && n < mx; i++) if (i == L || s[i] == sep) { out[n++] = s.substring(st, i); st = i + 1; }
  return n;
}
bool pIp(const String &v, uint32_t &o) { IPAddress a; if (!a.fromString(v)) return false; o = (uint32_t)a; return true; }
uint32_t swap32(uint32_t v) { return ((v & 0xFF) << 24) | ((v & 0xFF00) << 8) | ((v >> 8) & 0xFF00) | (v >> 24); }
bool isPrivate(uint32_t ip) { uint8_t a = ip & 0xFF, b = (ip >> 8) & 0xFF; return a == 10 || (a == 172 && b >= 16 && b <= 31) || (a == 192 && b == 168); }
bool validMask(uint32_t m) { uint32_t h = swap32(m), n = ~h; return h && (n & (n + 1)) == 0 && h <= 0xFFFFFFFCu && h >= 0xFFFF0000u; }
bool sameNet(uint32_t a, uint32_t b, uint32_t m) { return (a & m) == (b & m); }

void sendJson(const String &s, int code = 200) {
  server.sendHeader("Cache-Control", "no-store");
  server.send(code, "application/json; charset=utf-8", s);
}
void jerr(int code, const String &msg) { sendJson("{\"ok\":false,\"err\":\"" + je(msg) + "\"}", code); }
void jok() { sendJson("{\"ok\":true}"); }
void scheduleRestart(uint32_t ms = 900) { if(restartAt)return; restartAt = millis() + ms; if (!restartAt) restartAt = 1; }

void cfgDefaults() {
  cfg.apIp = (uint32_t)IPAddress(192, 168, 4, 1);
  cfg.apMask = (uint32_t)IPAddress(255, 255, 255, 0);
  cfg.targets[0] = "1.1.1.1"; cfg.targets[1] = "8.8.8.8"; cfg.targets[2] = "example.com"; cfg.targets[3] = "speed.hetzner.de";
}
void cfgMark() { cfgDirty = true; cfgDirtyAt = millis(); }

/* ---------- key/value settings (used by file load, restore and API) ---------- */
bool applyKV(const String &k, const String &v, bool restore) {
  if (!clean(v)) return false;
  bool b = (v == "1");
  long n = v.toInt();
  if (k == "apSsid") { if (v.length() < 1 || v.length() > 32) return false; cfg.apSsid = v; }
  else if (k == "apPass" && !restore) { if (v.length() < 8 || v.length() > 63) return false; cfg.apPass = v; }
  else if (k == "adminPass" && !restore) { if (v.length() < 6 || v.length() > 63) return false; cfg.adminPass = v; }
  else if (k == "tgToken" && !restore) { if (v.length() > 80) return false; cfg.tgToken = v; }
  else if (k == "chan") { if (n < 1 || n > 13) return false; cfg.chan = n; }
  else if (k == "mode") { if (n < 0 || n > 2) return false; cfg.mode = n; }
  else if (k == "apIp") { uint32_t x; if (!pIp(v, x) || !isPrivate(x)) return false; cfg.apIp = x; }
  else if (k == "apMask") { uint32_t x; if (!pIp(v, x) || !validMask(x)) return false; cfg.apMask = x; }
  else if (k == "staStatic") cfg.staStatic = b;
  else if (k == "sIp") { uint32_t x; if (!pIp(v, x)) return false; cfg.sIp = x; }
  else if (k == "sGw") { uint32_t x; if (!pIp(v, x)) return false; cfg.sGw = x; }
  else if (k == "sMask") { uint32_t x; if (!pIp(v, x)) return false; cfg.sMask = x; }
  else if (k == "sDns") { uint32_t x; if (!pIp(v, x)) return false; cfg.sDns = x; }
  else if (k == "dns1") { uint32_t x; if (!pIp(v, x)) return false; cfg.dns1 = x; }
  else if (k == "dns2") { uint32_t x; if (!pIp(v, x)) return false; cfg.dns2 = x; }
  else if (k.length() == 3 && k[0] == 'p' && k[1] >= '0' && k[1] < '0' + NPROF && (k[2] == 's' || k[2] == 'p')) {
    int i = k[1] - '0';
    if (k[2] == 's') { if (v.length() > 32) return false; cfg.prof[i].ssid = v; }
    else if (!restore) { if (v.length() > 63) return false; cfg.prof[i].pass = v; }
  }
  else if (k == "active") { if (n < 0 || n >= NPROF) return false; cfg.active = n; }
  else if (k == "roam") cfg.roam = b;
  else if (k == "scanEvery") { if (n < 0 || n > 3600 || (n > 0 && n < 20)) return false; cfg.scanEvery = n; }
  else if (k == "scanSkip") cfg.scanSkip = b;
  else if (k == "weakDbm") { if (n < -100 || n > -40) return false; cfg.weakDbm = n; }
  else if (k == "weakAlert") cfg.weakAlert = b;
  else if (k == "guest") cfg.guest = b;
  else if (k == "macMode") { if (n < 0 || n > 1) return false; cfg.macMode = n; }
  else if (k == "fw") cfg.fw = b;
  else if (k.length() >= 2 && k[0] == 'r' && isNum(k.substring(1))) {
    int i = k.substring(1).toInt(); if (i < 0 || i >= NRULE) return false;
    String f[6]; if (split(v, ',', f, 6) != 6) return false;
    uint32_t ip; if (!pIp(f[3], ip)) return false;
    long act = f[0].toInt(), pr = f[1].toInt(), po = f[2].toInt(), pf = f[4].toInt();
    if (act < 0 || act > 1 || !(pr == 0 || pr == 1 || pr == 6 || pr == 17) || po < 0 || po > 65535 || pf < 0 || pf > 32) return false;
    Rule &r = cfg.rules[i]; r.used = true; r.act = act; r.proto = pr; r.port = po; r.ip = ip; r.pfx = pf; r.en = (f[5] == "1"); r.hits = 0;
  }
  else if (k.length() >= 2 && k[0] == 'd' && isNum(k.substring(1))) {
    int i = k.substring(1).toInt(); if (i < 0 || i >= NDEV) return false;
    String f[7]; if (split(v, ',', f, 7) != 7) return false;
    uint8_t mac[6]; if (!parseMac(f[0], mac) || f[6].length() > 16) return false;
    int slot = -1;
    for (int j = 0; j < NDEV; j++) if (devs[j].used && !memcmp(devs[j].mac, mac, 6)) slot = j;
    if (slot < 0) for (int j = 0; j < NDEV; j++) if (!devs[j].used) { slot = j; break; }
    if (slot < 0) return false;
    Dev &d = devs[slot]; if (!d.used) memset(&d, 0, sizeof d);
    memcpy(d.mac, mac, 6); d.used = true; d.pinned = true; d.blocked = (f[1] == "1"); d.allowed = (f[2] == "1");
    d.downKbps = f[3].toInt(); d.upKbps = f[4].toInt(); d.quotaMB = f[5].toInt();
    memset(d.name, 0, sizeof d.name); strncpy(d.name, f[6].c_str(), 16);
  }
  else if (k == "capMB") { if (n < 0 || n > 1000000) return false; cfg.capMB = n; }
  else if (k == "capDay") { if (n < 1 || n > 28) return false; cfg.capDay = n; }
  else if (k == "used" && !restore) cfg.usedBytes = (uint64_t)strtoul(v.c_str(), nullptr, 10) * 1024ULL;
  else if (k == "capKey" && !restore) cfg.capKey = strtoul(v.c_str(), nullptr, 10);
  else if (k == "tgChat") { if (v.length() > 24) return false; cfg.tgChat = v; }
  else if (k == "tgOn") cfg.tgOn = b;
  else if (k == "tgMask") cfg.tgMask = n & 0x3F;
  else if (k == "tz") { if (n < -720 || n > 840) return false; cfg.tzMin = n; }
  else if (k == "ntp") cfg.ntpOn = b;
  else if (k == "rsH") { if (n < 0 || n > 720) return false; cfg.restartH = n; }
  else if (k == "rsAt") { if (n < -1 || n > 1439) return false; cfg.restartAt = n; }
  else if (k == "hsFrom") { if (n < -1 || n > 1439) return false; cfg.hsFrom = n; }
  else if (k == "hsTo") { if (n < -1 || n > 1439) return false; cfg.hsTo = n; }
  else if (k == "led") { if (n < 0 || n > 3) return false; cfg.led = n; }
  else if (k == "memRec") cfg.memRec = b;
  else if (k == "mon") cfg.mon = b;
  else if (k.length() >= 2 && k[0] == 't' && isNum(k.substring(1))) {
    int i = k.substring(1).toInt(); if (i < 0 || i >= NTGT || v.length() > 40) return false;
    for (unsigned j = 0; j < v.length(); j++) if (!(isalnum((unsigned char)v[j]) || v[j] == '.' || v[j] == '-')) return false;
    cfg.targets[i] = v;
  }
  else if (k == "speedUrl") { if (v.length() > 100 || !v.startsWith("http://")) return false; cfg.speedUrl = v; }
  else if (k == "lastVer" && !restore) cfg.lastVer = v;
  else return false;
  return true;
}

String dumpCfg(bool sec) {
  String s; s.reserve(2400);
  auto L = [&](const String &k, const String &v) { s += k; s += '='; s += v; s += '\n'; };
  L("apSsid", cfg.apSsid); L("chan", String(cfg.chan)); L("mode", String(cfg.mode));
  if (sec) { L("apPass", cfg.apPass); L("adminPass", cfg.adminPass); L("tgToken", cfg.tgToken); }
  L("apIp", ipStr(cfg.apIp)); L("apMask", ipStr(cfg.apMask));
  L("staStatic", cfg.staStatic ? "1" : "0"); L("sIp", ipStr(cfg.sIp)); L("sGw", ipStr(cfg.sGw)); L("sMask", ipStr(cfg.sMask)); L("sDns", ipStr(cfg.sDns));
  L("dns1", ipStr(cfg.dns1)); L("dns2", ipStr(cfg.dns2));
  for (int i = 0; i < NPROF; i++) {
    L("p" + String(i) + "s", cfg.prof[i].ssid);
    if (sec) L("p" + String(i) + "p", cfg.prof[i].pass);
  }
  L("active", String(cfg.active)); L("roam", cfg.roam ? "1" : "0");
  L("scanEvery", String(cfg.scanEvery)); L("scanSkip", cfg.scanSkip ? "1" : "0"); L("weakDbm", String(cfg.weakDbm)); L("weakAlert", cfg.weakAlert ? "1" : "0");
  L("guest", cfg.guest ? "1" : "0"); L("macMode", String(cfg.macMode)); L("fw", cfg.fw ? "1" : "0");
  for (int i = 0; i < NRULE; i++) {
    Rule &r = cfg.rules[i]; if (!r.used) continue;
    L("r" + String(i), String(r.act) + "," + String(r.proto) + "," + String(r.port) + "," + ipStr(r.ip) + "," + String(r.pfx) + "," + (r.en ? "1" : "0"));
  }
  for (int i = 0; i < NDEV; i++) {
    Dev &d = devs[i]; if (!d.used || !d.pinned) continue;
    L("d" + String(i), macStr(d.mac) + "," + (d.blocked ? "1" : "0") + "," + (d.allowed ? "1" : "0") + "," + String(d.downKbps) + "," + String(d.upKbps) + "," + String(d.quotaMB) + "," + String(d.name));
  }
  L("capMB", String(cfg.capMB)); L("capDay", String(cfg.capDay));
  if (sec) { L("used", String((uint32_t)(cfg.usedBytes / 1024))); L("capKey", String(cfg.capKey)); L("lastVer", cfg.lastVer); }
  L("tgChat", cfg.tgChat); L("tgOn", cfg.tgOn ? "1" : "0"); L("tgMask", String(cfg.tgMask));
  L("tz", String(cfg.tzMin)); L("ntp", cfg.ntpOn ? "1" : "0");
  L("rsH", String(cfg.restartH)); L("rsAt", String(cfg.restartAt)); L("hsFrom", String(cfg.hsFrom)); L("hsTo", String(cfg.hsTo));
  L("led", String(cfg.led)); L("memRec", cfg.memRec ? "1" : "0"); L("mon", cfg.mon ? "1" : "0");
  for (int i = 0; i < NTGT; i++) if (cfg.targets[i].length()) L("t" + String(i), cfg.targets[i]);
  L("speedUrl", cfg.speedUrl);
  return s;
}

void cfgLoad() {
  if (!fsOK) return;
  if (!LittleFS.exists("/config.txt") && LittleFS.exists("/config.bak")) LittleFS.rename("/config.bak", "/config.txt");
  if (!LittleFS.exists("/config.txt")) return;
  File f = LittleFS.open("/config.txt", "r");
  if (!f) return;
  for (int i = 0; i < NTGT; i++) cfg.targets[i] = "";
  while (f.available()) {
    String l = f.readStringUntil('\n'); l.trim();
    int e = l.indexOf('=');
    if (e < 1) continue;
    String k = l.substring(0,e), v = l.substring(e+1);
    if (k == "staSsid" && !cfg.prof[0].ssid.length()) cfg.prof[0].ssid = v;
    else if (k == "staPass" && !cfg.prof[0].pass.length()) cfg.prof[0].pass = v;
    else applyKV(k,v,false);
  }
  f.close();
}
bool cfgSave() {
  if (!fsOK) return false;
  File f = LittleFS.open("/config.tmp", "w");
  if (!f) return false;
  String d = dumpCfg(true);
  bool ok = f.print(d) == d.length();
  f.close();
  if (!ok) { LittleFS.remove("/config.tmp"); return false; }
  LittleFS.remove("/config.bak");
  if (LittleFS.exists("/config.txt") && !LittleFS.rename("/config.txt", "/config.bak")) return false;
  if (!LittleFS.rename("/config.tmp", "/config.txt")) { LittleFS.rename("/config.bak", "/config.txt"); return false; }
  LittleFS.remove("/config.bak");
  cfgDirty = false;
  return true;
}
void cfgFlush() {  // debounced save: bursts of changes cost one flash write
  if (cfgDirty && millis() - cfgDirtyAt > 3000) cfgSave();
}
