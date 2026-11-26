/*
  ESP-Toolkit: All-in-One Wi-Fi Toolkit for NodeMCU 1.0 (ESP-12E, ESP8266)
  Core: ESP8266 Arduino 3.1.x, lwIP variant "v2 Higher Bandwidth" (needed for NAT repeater)

  Modes (applied at boot; switching saves the choice and restarts = safe switching):
    0 Toolkit      AP + STA : scanner, analyzer, monitors, captive portal, files, OTA
    1 Hotspot only AP       : hotspot, captive portal, files, OTA (no scan / no router)
    2 Repeater     AP + STA + NAPT : shares router internet; scanner and portal disabled
*/
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <DNSServer.h>
#include <LittleFS.h>
#include <Updater.h>
extern "C" {
#include <user_interface.h>
}
#if LWIP_FEATURES && !LWIP_IPV6
#include <lwip/napt.h>
#include <lwip/dns.h>
#include <LwipDhcpServer.h>
#define HAVE_NAPT 1
#else
#define HAVE_NAPT 0
#endif
#include "webui.h"

#define FW_VER "1.0.0"
enum { M_TOOLKIT = 0, M_HOTSPOT = 1, M_REPEATER = 2 };

static const char DEF_SSID[] = "ESP-Toolkit";
static const char DEF_PASS[] = "Toolkit8266";
IPAddress AP_IP(192, 168, 4, 1), AP_MASK(255, 255, 255, 0);

struct Config {
  String apSsid = DEF_SSID;
  String apPass = DEF_PASS;
  uint8_t chan = 6;
  uint8_t mode = M_TOOLKIT;
  String staSsid;
  String staPass;
} cfg;

ESP8266WebServer server(80);
DNSServer dns;
bool fsOK = false, dnsOn = false, naptOn = false, monOn = true;
String naptMsg;
uint32_t restartAt = 0;

/* ---------- helpers ---------- */
String je(const String &s) {  // JSON string escape
  String o; o.reserve(s.length() + 4);
  for (unsigned i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '"' || c == '\\') { o += '\\'; o += c; }
    else if ((uint8_t)c < 0x20) o += ' ';
    else o += c;
  }
  return o;
}
void sendJson(const String &s, int code = 200) {
  server.sendHeader("Cache-Control", "no-store");
  server.send(code, "application/json; charset=utf-8", s);
}
void jerr(int code, const char *msg) { sendJson(String("{\"ok\":false,\"err\":\"") + je(msg) + "\"}", code); }
void jok() { sendJson("{\"ok\":true}"); }
bool authed() { return server.authenticate("admin", cfg.apPass.c_str()); }
#define NEEDAUTH if (!authed()) { server.requestAuthentication(); return; }
bool clean(const String &s) {  // no control characters
  for (unsigned i = 0; i < s.length(); i++) if ((uint8_t)s[i] < 0x20 || s[i] == 0x7F) return false;
  return true;
}
void scheduleRestart(uint32_t ms = 900) { restartAt = millis() + ms; if (!restartAt) restartAt = 1; }

/* ---------- config ---------- */
void cfgLoad() {
  if (!fsOK || !LittleFS.exists("/config.txt")) return;
  File f = LittleFS.open("/config.txt", "r");
  if (!f) return;
  while (f.available()) {
    String l = f.readStringUntil('\n'); l.trim();
    int e = l.indexOf('=');
    if (e < 1) continue;
    String k = l.substring(0, e), v = l.substring(e + 1);
    if (k == "apSsid" && v.length() >= 1 && v.length() <= 32) cfg.apSsid = v;
    else if (k == "apPass" && v.length() >= 8 && v.length() <= 63) cfg.apPass = v;
    else if (k == "chan") { int c = v.toInt(); if (c >= 1 && c <= 13) cfg.chan = c; }
    else if (k == "mode") { int m = v.toInt(); if (m >= 0 && m <= 2) cfg.mode = m; }
    else if (k == "staSsid") cfg.staSsid = v;
    else if (k == "staPass") cfg.staPass = v;
  }
  f.close();
}
bool cfgSave() {
  if (!fsOK) return false;
  File f = LittleFS.open("/config.txt", "w");
  if (!f) return false;
  f.print("apSsid=" + cfg.apSsid + "\napPass=" + cfg.apPass + "\nchan=" + String(cfg.chan) +
          "\nmode=" + String(cfg.mode) + "\nstaSsid=" + cfg.staSsid + "\nstaPass=" + cfg.staPass + "\n");
  f.close();
  return true;
}

/* ---------- network start (runs once per boot) ---------- */
void startNetwork() {
  WiFi.persistent(false);
  WiFi.setAutoReconnect(true);
  WiFi.mode(cfg.mode == M_HOTSPOT ? WIFI_AP : WIFI_AP_STA);
  WiFi.softAPConfig(AP_IP, AP_IP, AP_MASK);
  WiFi.softAP(cfg.apSsid.c_str(), cfg.apPass.c_str(), cfg.chan, false, 8);
  if (cfg.mode != M_HOTSPOT && cfg.staSsid.length()) WiFi.begin(cfg.staSsid.c_str(), cfg.staPass.c_str());
  if (cfg.mode != M_REPEATER) {  // captive portal DNS; a repeater must hand out real DNS instead
    dns.setErrorReplyCode(DNSReplyCode::NoError);
    dns.start(53, "*", AP_IP);
    dnsOn = true;
  }
}

/* ---------- NAT repeater ---------- */
bool wasUp = false;
void enableNapt() {
#if HAVE_NAPT
  if (cfg.mode != M_REPEATER || WiFi.status() != WL_CONNECTED) return;
  uint32_t mask = (uint32_t)WiFi.subnetMask();
  if (((uint32_t)WiFi.localIP() & mask) == ((uint32_t)AP_IP & mask)) {
    naptMsg = "Router uses 192.168.4.x, which clashes with the hotspot";
    return;
  }
  WiFi.softAPDhcpServer().setDns(WiFi.dnsIP(0));
  if (naptOn) return;  // DNS refreshed after a reconnect; NAT already running
  err_t r = ip_napt_init(1000, 10);
  if (r == ERR_OK) r = ip_napt_enable_no(SOFTAP_IF, 1);
  naptOn = (r == ERR_OK);
  naptMsg = naptOn ? "" : "NAT failed to start";
#else
  naptMsg = "Firmware built without NAT (lwIP variant must be Higher Bandwidth)";
#endif
}

/* ---------- monitoring ---------- */
const int HN = 48;
int16_t hR[HN], hG[HN], hI[HN];
int hCount = 0, hHead = 0;
int gwMs = -1, inetMs = -2, dnsMs = -2;
bool inetUp = false;
uint32_t inetChecks = 0, inetFails = 0, outages = 0, lastInet = 0, lastSample = 0, lastSec = 0, loopCount = 0, loopsPerSec = 0, loopMax = 1;
uint8_t inetCycle = 0;

int probe(IPAddress ip, uint16_t port, uint16_t to, bool refusedIsReply) {
  WiFiClient c;
  c.setTimeout(to);
  uint32_t t = millis();
  bool ok = c.connect(ip, port);
  uint32_t el = millis() - t;
  if (ok) { c.stop(); return el ? el : 1; }
  if (refusedIsReply && el + 100 < to) return el ? el : 1;  // fast refusal still proves the host answered
  return -1;
}
void hPush(int r, int g, int i) {
  hR[hHead] = r; hG[hHead] = g; hI[hHead] = i;
  hHead = (hHead + 1) % HN;
  if (hCount < HN) hCount++;
}
String hJson(int16_t *a) {
  String s = "[";
  for (int k = 0; k < hCount; k++) {
    if (k) s += ',';
    s += a[(hHead - hCount + k + HN) % HN];
  }
  return s + "]";
}
void sample() {
  bool up = WiFi.status() == WL_CONNECTED;
  if (!up) { gwMs = -1; hPush(0, -1, -1); return; }
  gwMs = probe(WiFi.gatewayIP(), 80, 500, true);
  if (monOn && millis() - lastInet >= 15000) {
    lastInet = millis();
    bool ok = false; int ms = probe(IPAddress(1, 1, 1, 1), 53, 800, false);
    if (ms < 0) ms = probe(IPAddress(8, 8, 8, 8), 53, 800, false);
    ok = ms >= 0;
    if (++inetCycle >= 4 || dnsMs == -2) {  // DNS check once a minute
      inetCycle = 0;
      IPAddress r; uint32_t t = millis();
      dnsMs = WiFi.hostByName("example.com", r, 1500) == 1 ? (int)(millis() - t) : -1;
    }
    inetChecks++;
    if (!ok) { inetFails++; if (inetUp || inetMs == -2) outages += inetUp ? 1 : 0; }
    inetUp = ok; inetMs = ok ? ms : -1;
  }
  hPush(WiFi.RSSI(), gwMs, inetMs);
}

/* ---------- JSON endpoints ---------- */
void hStatus() {
  bool c = WiFi.status() == WL_CONNECTED;
  FSInfo fi; fi.totalBytes = 0; fi.usedBytes = 0;
  if (fsOK) LittleFS.info(fi);
  uint32_t load = loopMax ? 100 - (100UL * loopsPerSec / loopMax) : 0;
  if (load > 100) load = 0;
  String s; s.reserve(1100);
  s += "{\"fw\":\"" FW_VER "\",\"mode\":" + String(cfg.mode);
  s += ",\"napt\":" + String(naptOn ? "true" : "false") + ",\"naptMsg\":\"" + je(naptMsg) + "\"";
  s += ",\"apSsid\":\"" + je(cfg.apSsid) + "\",\"apIp\":\"" + WiFi.softAPIP().toString() + "\",\"apChan\":" + String(WiFi.channel() ? cfg.chan : cfg.chan);
  s += ",\"clients\":" + String(WiFi.softAPgetStationNum());
  s += ",\"staSsid\":\"" + je(cfg.staSsid) + "\",\"connected\":" + String(c ? "true" : "false");
  s += ",\"staIp\":\"" + WiFi.localIP().toString() + "\",\"rssi\":" + String(c ? WiFi.RSSI() : 0);
  s += ",\"staChan\":" + String(WiFi.channel()) + ",\"mon\":" + String(monOn ? "true" : "false");
  s += ",\"heap\":" + String(ESP.getFreeHeap()) + ",\"maxBlock\":" + String(ESP.getMaxFreeBlockSize()) + ",\"frag\":" + String(ESP.getHeapFragmentation());
  s += ",\"cpu\":" + String(ESP.getCpuFreqMHz()) + ",\"loops\":" + String(loopsPerSec) + ",\"load\":" + String(load);
  s += ",\"flashReal\":" + String(ESP.getFlashChipRealSize()) + ",\"flashCfg\":" + String(ESP.getFlashChipSize()) + ",\"flashSpeed\":" + String(ESP.getFlashChipSpeed());
  s += ",\"sketch\":" + String(ESP.getSketchSize()) + ",\"sketchFree\":" + String(ESP.getFreeSketchSpace());
  s += ",\"fsOK\":" + String(fsOK ? "true" : "false") + ",\"fsTotal\":" + String((uint32_t)fi.totalBytes) + ",\"fsUsed\":" + String((uint32_t)fi.usedBytes);
  s += ",\"up\":" + String(millis() / 1000) + ",\"reset\":\"" + je(ESP.getResetReason()) + "\",\"chip\":\"" + String(ESP.getChipId(), HEX) + "\"";
  s += ",\"mac\":\"" + WiFi.macAddress() + "\",\"apMac\":\"" + WiFi.softAPmacAddress() + "\"";
  s += ",\"core\":\"" + je(ESP.getCoreVersion()) + "\",\"sdk\":\"" + je(ESP.getSdkVersion()) + "\"}";
  sendJson(s);
}

void hNet() {
  bool c = WiFi.status() == WL_CONNECTED;
  String s; s.reserve(900);
  s += "{\"connected\":" + String(c ? "true" : "false") + ",\"ssid\":\"" + je(WiFi.SSID()) + "\",\"rssi\":" + String(c ? WiFi.RSSI() : 0);
  s += ",\"gw\":\"" + WiFi.gatewayIP().toString() + "\",\"mask\":\"" + WiFi.subnetMask().toString() + "\",\"dns\":\"" + WiFi.dnsIP(0).toString() + "\"";
  s += ",\"gwMs\":" + String(gwMs) + ",\"mon\":" + String(monOn ? "true" : "false");
  s += ",\"inet\":{\"up\":" + String(inetUp ? "true" : "false") + ",\"ms\":" + String(inetMs) + ",\"dns\":" + String(dnsMs);
  s += ",\"checks\":" + String(inetChecks) + ",\"fails\":" + String(inetFails) + ",\"outages\":" + String(outages) + "}";
  s += ",\"hist\":{\"r\":" + hJson(hR) + ",\"g\":" + hJson(hG) + ",\"i\":" + hJson(hI) + "}}";
  sendJson(s);
}

void hMonitor() { monOn = server.arg("on") == "1"; if (monOn) lastInet = 0; jok(); }

const char *encStr(uint8_t e) {
  switch (e) {
    case ENC_TYPE_NONE: return "Open";
    case ENC_TYPE_WEP: return "WEP";
    case ENC_TYPE_TKIP: return "WPA";
    case ENC_TYPE_CCMP: return "WPA2";
    case ENC_TYPE_AUTO: return "WPA/WPA2";
    default: return "Secured";
  }
}
bool scanAllowed() { return cfg.mode == M_TOOLKIT; }
void hScanStart() {
  if (!scanAllowed()) { jerr(409, cfg.mode == M_REPEATER ? "Scanning would interrupt repeated traffic. Switch to Toolkit mode." : "Scanner needs Toolkit mode."); return; }
  if (WiFi.scanComplete() != WIFI_SCAN_RUNNING) {
    WiFi.scanDelete();
    WiFi.scanNetworksAsync([](int) {}, true);
  }
  jok();
}
void hScan() {
  if (!scanAllowed()) { jerr(409, "Scanner needs Toolkit mode."); return; }
  int n = WiFi.scanComplete();
  if (n == WIFI_SCAN_RUNNING) { sendJson("{\"busy\":true}"); return; }
  if (n < 0) { jerr(500, "Scan failed. Try again."); return; }
  if (n > 40) n = 40;
  String s = "{\"busy\":false,\"nets\":["; s.reserve(n * 110 + 40);
  for (int i = 0; i < n; i++) {
    if (i) s += ',';
    s += "{\"s\":\"" + je(WiFi.SSID(i)) + "\",\"b\":\"" + WiFi.BSSIDstr(i) + "\",\"c\":" + String(WiFi.channel(i)) +
         ",\"r\":" + String(WiFi.RSSI(i)) + ",\"e\":\"" + encStr(WiFi.encryptionType(i)) + "\"}";
  }
  sendJson(s + "]}");
}

void hClients() {
  String s = "{\"clients\":[";
  struct station_info *si = wifi_softap_get_station_info();
  bool first = true;
  while (si) {
    char mac[18];
    snprintf(mac, sizeof mac, "%02X:%02X:%02X:%02X:%02X:%02X", si->bssid[0], si->bssid[1], si->bssid[2], si->bssid[3], si->bssid[4], si->bssid[5]);
    IPAddress ip(si->ip.addr);
    if (!first) s += ',';
    first = false;
    s += "{\"m\":\"" + String(mac) + "\",\"ip\":\"" + ip.toString() + "\"}";
    si = STAILQ_NEXT(si, next);
  }
  wifi_softap_free_station_info();
  sendJson(s + "]}");
}

/* ---------- admin actions (all need login admin / hotspot password) ---------- */
void hAuth() { NEEDAUTH; jok(); }

void hConnect() {
  NEEDAUTH;
  if (cfg.mode == M_HOTSPOT) { jerr(409, "Not available in Hotspot only mode."); return; }
  String s = server.arg("ssid"), p = server.arg("pw");
  if (s.length() > 32 || p.length() > 63 || !clean(s) || !clean(p)) { jerr(400, "Invalid name or password."); return; }
  cfg.staSsid = s; cfg.staPass = p;
  cfgSave();
  WiFi.disconnect();
  if (s.length()) WiFi.begin(s.c_str(), p.c_str());
  jok();
}

void hMode() {
  NEEDAUTH;
  int m = server.arg("mode").toInt();
  if (m < 0 || m > 2 || server.arg("mode").length() != 1) { jerr(400, "Invalid mode."); return; }
  if (m == M_REPEATER) {
    if (!HAVE_NAPT) { jerr(409, "This firmware was built without NAT support."); return; }
    if (!cfg.staSsid.length()) { jerr(409, "Join your router first (Network tab), then enable Repeater."); return; }
  }
  cfg.mode = m;
  if (!cfgSave()) { jerr(500, "Could not save settings."); return; }
  jok(); scheduleRestart();
}

void hSettings() {
  NEEDAUTH;
  String s = server.arg("ssid"), p = server.arg("pass");
  int ch = server.arg("chan").toInt();
  if (s.length() < 1 || s.length() > 32 || !clean(s)) { jerr(400, "Name must be 1 to 32 characters."); return; }
  if (p.length() && (p.length() < 8 || p.length() > 63 || !clean(p))) { jerr(400, "Password must be 8 to 63 characters."); return; }
  if (ch < 1 || ch > 13) { jerr(400, "Channel must be 1 to 13."); return; }
  cfg.apSsid = s; cfg.chan = ch;
  if (p.length()) cfg.apPass = p;
  if (!cfgSave()) { jerr(500, "Could not save settings."); return; }
  jok(); scheduleRestart();
}

void hRestart() { NEEDAUTH; jok(); scheduleRestart(); }

void hReset() {
  NEEDAUTH;
  if (fsOK) {
    LittleFS.remove("/config.txt");
    if (server.arg("wipe") == "1") LittleFS.format();
  }
  jok(); scheduleRestart();
}

/* ---------- LittleFS file server ---------- */
String safeName(String n) {
  if (!n.length() || n.length() > 31 || n[0] == '.') return "";
  for (unsigned i = 0; i < n.length(); i++) {
    char c = n[i];
    if (!(isalnum((unsigned char)c) || c == '.' || c == '_' || c == '-')) return "";
  }
  if (n == "config.txt") return "";  // holds Wi-Fi passwords: never exposed
  return "/" + n;
}
void hFiles() {
  if (!fsOK) { jerr(500, "Filesystem unavailable."); return; }
  FSInfo fi; LittleFS.info(fi);
  String s = "{\"total\":" + String((uint32_t)fi.totalBytes) + ",\"used\":" + String((uint32_t)fi.usedBytes) + ",\"files\":[";
  Dir d = LittleFS.openDir("/");
  bool first = true;
  while (d.next()) {
    String n = d.fileName();
    if (d.isDirectory() || !safeName(n).length()) continue;
    if (!first) s += ',';
    first = false;
    s += "{\"n\":\"" + je(n) + "\",\"s\":" + String((uint32_t)d.fileSize()) + "}";
  }
  sendJson(s + "]}");
}
const char *mimeFor(const String &n) {
  if (n.endsWith(".html")) return "text/html";
  if (n.endsWith(".txt") || n.endsWith(".md") || n.endsWith(".csv")) return "text/plain";
  if (n.endsWith(".json")) return "application/json";
  return "application/octet-stream";
}
void hDownload() {
  String p = safeName(server.arg("name"));
  if (!fsOK || !p.length() || !LittleFS.exists(p)) { server.send(404, "text/plain", "Not found"); return; }
  File f = LittleFS.open(p, "r");
  server.sendHeader("Content-Disposition", "attachment; filename=\"" + p.substring(1) + "\"");
  server.sendHeader("X-Content-Type-Options", "nosniff");
  server.streamFile(f, mimeFor(p));
  f.close();
}
void hDelete() {
  NEEDAUTH;
  String p = safeName(server.arg("name"));
  if (!fsOK || !p.length() || !LittleFS.exists(p)) { jerr(404, "File not found."); return; }
  LittleFS.remove(p); jok();
}
File upFile; bool upOK = false; String upPath, upErr; size_t upTotal = 0, upLimit = 0;
void upChunk() {
  HTTPUpload &u = server.upload();
  if (u.status == UPLOAD_FILE_START) {
    upOK = false; upErr = ""; upTotal = 0;
    if (!authed()) { upErr = "Login needed."; return; }
    if (!fsOK) { upErr = "Filesystem unavailable."; return; }
    upPath = safeName(u.filename);
    if (!upPath.length()) { upErr = "Invalid file name."; return; }
    FSInfo fi; LittleFS.info(fi);
    upLimit = fi.totalBytes > fi.usedBytes + 8192 ? fi.totalBytes - fi.usedBytes - 8192 : 0;
    upFile = LittleFS.open("/.up.tmp", "w");
    upOK = (bool)upFile;
    if (!upOK) upErr = "Cannot create file.";
  } else if (u.status == UPLOAD_FILE_WRITE && upOK) {
    upTotal += u.currentSize;
    if (upTotal > upLimit || upFile.write(u.buf, u.currentSize) != u.currentSize) {
      upFile.close(); LittleFS.remove("/.up.tmp"); upOK = false; upErr = "Not enough space.";
    }
  } else if (u.status == UPLOAD_FILE_END && upOK) {
    upFile.close();
    LittleFS.remove(upPath);
    upOK = LittleFS.rename("/.up.tmp", upPath);
    if (!upOK) upErr = "Could not store file.";
  } else if (u.status == UPLOAD_FILE_ABORTED) {
    if (upFile) upFile.close();
    LittleFS.remove("/.up.tmp"); upOK = false; upErr = "Upload aborted.";
  }
}
void hUploadDone() {
  if (!authed()) { server.requestAuthentication(); return; }
  if (upOK) jok(); else jerr(400, upErr.length() ? upErr.c_str() : "Upload failed.");
}

/* ---------- OTA firmware update ---------- */
bool otaOK = false; String otaErr;
void otaChunk() {
  HTTPUpload &u = server.upload();
  if (u.status == UPLOAD_FILE_START) {
    otaOK = false; otaErr = "";
    if (!authed()) { otaErr = "Login needed."; return; }
    WiFiUDP::stopAll();
    uint32_t maxSpace = (ESP.getFreeSketchSpace() - 0x1000) & 0xFFFFF000;
    otaOK = Update.begin(maxSpace);
    if (!otaOK) otaErr = "Not enough space for this image.";
  } else if (u.status == UPLOAD_FILE_WRITE && otaOK) {
    if (Update.write(u.buf, u.currentSize) != u.currentSize) { otaOK = false; otaErr = "Write failed."; Update.end(); }
  } else if (u.status == UPLOAD_FILE_END && otaOK) {
    otaOK = Update.end(true);
    if (!otaOK) otaErr = "Image rejected (is it a valid .bin?).";
  } else if (u.status == UPLOAD_FILE_ABORTED) {
    Update.end(); otaOK = false; otaErr = "Upload aborted.";
  }
}
void hOtaDone() {
  if (!authed()) { server.requestAuthentication(); return; }
  if (otaOK) { jok(); scheduleRestart(1200); }
  else jerr(400, otaErr.length() ? otaErr.c_str() : "Update failed.");
}

/* ---------- captive portal ---------- */
uint32_t accepted[8]; uint8_t accPos = 0;
bool isAccepted(IPAddress ip) { for (int i = 0; i < 8; i++) if (accepted[i] == (uint32_t)ip) return true; return false; }
void portalRedirect() {
  server.sendHeader("Location", "http://192.168.4.1/welcome", true);
  server.sendHeader("Cache-Control", "no-store");
  server.send(302, "text/plain", "");
}
void hProbe() {  // OS connectivity checks: redirect until the client taps Continue
  if (cfg.mode == M_REPEATER) { server.send(404, "text/plain", ""); return; }
  if (!isAccepted(server.client().remoteIP())) { portalRedirect(); return; }
  String u = server.uri();
  if (u == "/generate_204" || u == "/gen_204") server.send(204, "text/plain", "");
  else if (u == "/ncsi.txt") server.send(200, "text/plain", "Microsoft NCSI");
  else if (u == "/connecttest.txt") server.send(200, "text/plain", "Microsoft Connect Test");
  else server.send(200, "text/html", "<HTML><HEAD><TITLE>Success</TITLE></HEAD><BODY>Success</BODY></HTML>");
}
void hAccept() {
  uint32_t ip = (uint32_t)server.client().remoteIP();
  if (!isAccepted(ip)) { accepted[accPos] = ip; accPos = (accPos + 1) % 8; }
  server.sendHeader("Location", "/", true);
  server.send(302, "text/plain", "");
}
void hWelcome() {
  if (fsOK && LittleFS.exists("/welcome.html")) {
    File f = LittleFS.open("/welcome.html", "r");
    server.sendHeader("X-Content-Type-Options", "nosniff");
    server.streamFile(f, "text/html");
    f.close();
  } else server.send_P(200, "text/html; charset=utf-8", WELCOME_HTML);
}
void hIndex() {
  server.sendHeader("Cache-Control", "no-cache");
  server.send_P(200, "text/html; charset=utf-8", INDEX_HTML);
}
void hNotFound() {
  String h = server.hostHeader();
  if (cfg.mode != M_REPEATER && h.length() && h != "192.168.4.1") { portalRedirect(); return; }
  server.send(404, "text/plain", "Not found");
}

/* ---------- setup / loop ---------- */
void setup() {
  Serial.begin(115200);
  fsOK = LittleFS.begin();
  if (!fsOK) { LittleFS.format(); fsOK = LittleFS.begin(); }
  cfgLoad();
  startNetwork();

  server.on("/", HTTP_GET, hIndex);
  server.on("/welcome", HTTP_GET, hWelcome);
  server.on("/accept", HTTP_GET, hAccept);
  const char *probes[] = {"/generate_204", "/gen_204", "/hotspot-detect.html", "/library/test/success.html",
                          "/connecttest.txt", "/ncsi.txt", "/redirect", "/canonical.html", "/success.txt"};
  for (auto p : probes) server.on(p, HTTP_GET, hProbe);
  server.on("/api/status", HTTP_GET, hStatus);
  server.on("/api/net", HTTP_GET, hNet);
  server.on("/api/monitor", HTTP_POST, hMonitor);
  server.on("/api/scan/start", HTTP_GET, hScanStart);
  server.on("/api/scan", HTTP_GET, hScan);
  server.on("/api/clients", HTTP_GET, hClients);
  server.on("/api/auth", HTTP_GET, hAuth);
  server.on("/api/connect", HTTP_POST, hConnect);
  server.on("/api/mode", HTTP_POST, hMode);
  server.on("/api/settings", HTTP_POST, hSettings);
  server.on("/api/restart", HTTP_POST, hRestart);
  server.on("/api/reset", HTTP_POST, hReset);
  server.on("/api/files", HTTP_GET, hFiles);
  server.on("/api/delete", HTTP_POST, hDelete);
  server.on("/api/upload", HTTP_POST, hUploadDone, upChunk);
  server.on("/api/ota", HTTP_POST, hOtaDone, otaChunk);
  server.on("/f", HTTP_GET, hDownload);
  server.onNotFound(hNotFound);
  server.begin();
}

void loop() {
  if (dnsOn) dns.processNextRequest();
  server.handleClient();
  uint32_t now = millis();
  loopCount++;
  if (now - lastSec >= 1000) {
    lastSec = now; loopsPerSec = loopCount; loopCount = 0;
    if (loopsPerSec > loopMax) loopMax = loopsPerSec;
    bool up = WiFi.status() == WL_CONNECTED;
    if (cfg.mode == M_REPEATER && up && (!naptOn || !wasUp)) enableNapt();
    wasUp = up;
  }
  if (now - lastSample >= 5000) { lastSample = now; sample(); }
  if (restartAt && (int32_t)(now - restartAt) >= 0) { delay(50); ESP.restart(); }
}
