// Traffic layer. Hooks the SoftAP lwIP netif (input = frames FROM clients, linkoutput = frames TO clients).
// Everything here is applied only to the device's own hotspot clients.
#pragma once
#include "sysmon.h"

bool hookOK = false, capHit = false;
uint64_t totRx = 0, totTx = 0, fwdAcc = 0, fwdSaved = 0;  // totRx = upload from clients, totTx = download to clients
uint32_t upstreamIp=0, upstreamMask=0;
uint32_t pktDrop = 0, lastUsageSave = 0, apIpRaw = 0, apMaskRaw = 0;
const int HT = 60;
uint32_t hUp[HT], hDn[HT]; int hTN = 0, hTH = 0;
uint64_t prevRx = 0, prevTx = 0;
uint32_t curUp = 0, curDn = 0;

static inline uint16_t rd16(const uint8_t *p) { return (p[0] << 8) | p[1]; }

Dev *devFind(const uint8_t *mac, bool create) {
  for (int i = 0; i < NDEV; i++) if (devs[i].used && !memcmp(devs[i].mac, mac, 6)) return &devs[i];
  if (!create) return nullptr;
  int slot = -1;
  for (int i = 0; i < NDEV; i++) if (!devs[i].used) { slot = i; break; }
  if (slot < 0) {  // recycle the least recently seen device that has no saved policy
    uint32_t oldest = 0xFFFFFFFF;
    for (int i = 0; i < NDEV; i++) if (!devs[i].pinned && devs[i].lastSeen <= oldest) { oldest = devs[i].lastSeen; slot = i; }
  }
  if (slot < 0) return nullptr;
  memset(&devs[slot], 0, sizeof(Dev));
  memcpy(devs[slot].mac, mac, 6);
  devs[slot].used = true;
  return &devs[slot];
}

static bool takeTokens(uint32_t &tok, uint32_t &last, uint32_t kbps, uint32_t len) {
  uint32_t now = millis(), rate = kbps * 125UL;  // bytes per second
  uint32_t burst = rate / 4 + 3000;
  uint64_t add = (uint64_t)(now - last) * rate / 1000ULL;
  last = now;
  uint64_t t = (uint64_t)tok + add; if (t > burst) t = burst;
  if (t >= len) { tok = t - len; return true; }
  tok = t; return false;
}
static bool inPrefix(uint32_t ip, uint32_t net, uint8_t pfx) {
  if (!pfx) return true;
  uint32_t m = 0;
  for (int i = 0; i < pfx; i++) ((uint8_t *)&m)[i / 8] |= 0x80 >> (i % 8);
  return (ip & m) == (net & m);
}
static bool devOverQuota(Dev *d) { return d && d->quotaMB && (d->rx + d->tx) / 1048576ULL >= d->quotaMB; }

/* Returns true to pass the frame, false to drop it. Runs in the lwIP context: keep it short, no heap, no logging. */
static bool filterIn(struct pbuf *p) {
  if (p->len < 14) return true;
  const uint8_t *d = (const uint8_t *)p->payload;
  uint32_t len = p->tot_len;
  Dev *dv = devFind(d + 6, true);
  if (dv) dv->lastSeen = millis();
  if (dv && dv->blocked) { pktDrop++; return false; }
  if (cfg.macMode == 1 && (!dv || !dv->allowed)) { pktDrop++; return false; }
  bool fwd = false;
  if (rd16(d + 12) == 0x0800 && p->len >= 34) {
    uint32_t dst; memcpy(&dst, d + 30, 4);
    bool self = (dst == apIpRaw) || dst == 0xFFFFFFFFu || (d[30] >= 224);
    if (!self) {
      fwd = true;
      if (cfg.guest && (sameNet(dst, apIpRaw, apMaskRaw) || (upstreamMask && sameNet(dst, upstreamIp, upstreamMask)))) { pktDrop++; return false; }
      if (capHit || devOverQuota(dv)) { pktDrop++; return false; }
      if (cfg.fw) {
        uint8_t proto = d[23], ihl = (d[14] & 0x0F) * 4;
        uint16_t dport = 0;
        if ((proto == 6 || proto == 17) && ihl >= 20 && p->len >= (uint16_t)(14 + ihl + 4)) dport = rd16(d + 14 + ihl + 2);
        for (int i = 0; i < NRULE; i++) {
          Rule &r = cfg.rules[i];
          if (!r.used || !r.en) continue;
          if (r.proto && r.proto != proto) continue;
          if (r.port && r.port != dport) continue;
          if (!inPrefix(dst, r.ip, r.pfx)) continue;
          r.hits++;
          if (r.act == 0) { pktDrop++; return false; }
          break;
        }
      }
      if (dv && dv->upKbps && !takeTokens(dv->upTok, dv->upT, dv->upKbps, len)) { pktDrop++; return false; }
    }
  }
  if (dv) dv->rx += len;
  totRx += len;
  if (fwd) fwdAcc += len;
  return true;
}
static bool filterOut(struct pbuf *p) {
  if (p->len < 14) return true;
  const uint8_t *d = (const uint8_t *)p->payload;
  uint32_t len = p->tot_len;
  bool fwd = false;
  if (rd16(d + 12) == 0x0800 && p->len >= 34) { uint32_t src; memcpy(&src, d + 26, 4); fwd = (src != apIpRaw); }
  if (d[0] & 1) { totTx += len; return true; }  // broadcast / multicast
  Dev *dv = devFind(d, false);
  if (cfg.macMode == 1 && (!dv || !dv->allowed)) return false;
  if (dv) {
    if (dv->blocked) return false;
    if (cfg.macMode == 1 && !dv->allowed) return false;
    if (fwd) {
      if (capHit || devOverQuota(dv)) return false;
      if (dv->downKbps && !takeTokens(dv->dnTok, dv->dnT, dv->downKbps, len)) { pktDrop++; return false; }
    }
    dv->tx += len;
  }
  totTx += len;
  if (fwd) fwdAcc += len;
  return true;
}

#if HAVE_NAPT
static netif_input_fn origIn = nullptr;
static netif_linkoutput_fn origOut = nullptr;
static err_t hookIn(struct pbuf *p, struct netif *n) {
  if (!filterIn(p)) { pbuf_free(p); return ERR_OK; }
  return origIn(p, n);
}
static err_t hookOut(struct netif *n, struct pbuf *p) {
  if (!filterOut(p)) return ERR_OK;
  return origOut(n, p);
}
#endif

void trafficAttach() {
  apIpRaw = (uint32_t)WiFi.softAPIP();
  apMaskRaw = cfg.apMask;
  hookOK = false;
#if HAVE_NAPT
  if (!apIpRaw) return;
  for (struct netif *n = netif_list; n; n = n->next) {
    if (netif_ip4_addr(n)->addr == apIpRaw) {
      if (n->input != hookIn) { origIn = n->input; n->input = hookIn; }
      if (n->linkoutput != hookOut) { origOut = n->linkoutput; n->linkoutput = hookOut; }
      hookOK = true;
      return;
    }
  }
#endif
}

/* Online flags and IPs from the SDK station table (also tells us who is really associated). */
void devRefresh() {
  for (int i = 0; i < NDEV; i++) devs[i].online = false;
  struct station_info *si = wifi_softap_get_station_info();
  while (si) {
    Dev *d = devFind(si->bssid, true);
    if (d) { d->online = true; d->ip = si->ip.addr; d->lastSeen = millis(); }
    si = STAILQ_NEXT(si, next);
  }
  wifi_softap_free_station_info();
}

void capCheckPeriod() {
  struct tm t;
  if (!localTm(t) || !cfg.capMB) return;
  uint32_t key = (uint32_t)t.tm_year * 400 + t.tm_yday;
  if (t.tm_mday == cfg.capDay && key != cfg.capKey) {
    cfg.capKey = key; cfg.usedBytes = 0; capHit = false; cfgMark();
    logEvent(0, "Data usage period reset");
  }
}

void trafficSample() {  // once per second
  upstreamIp=(uint32_t)WiFi.localIP(); upstreamMask=(uint32_t)WiFi.subnetMask();
  uint32_t dUp = (uint32_t)(totRx - prevRx), dDn = (uint32_t)(totTx - prevTx);
  prevRx = totRx; prevTx = totTx; curUp = dUp; curDn = dDn;
  hUp[hTH] = dUp; hDn[hTH] = dDn; hTH = (hTH + 1) % HT; if (hTN < HT) hTN++;
  for (int i = 0; i < NDEV; i++) {
    Dev &d = devs[i]; if (!d.used) continue;
    d.rxRate = (uint32_t)(d.rx - d.rxP); d.txRate = (uint32_t)(d.tx - d.txP); d.rxP = d.rx; d.txP = d.tx;
  }
  uint64_t f = fwdAcc; fwdAcc = 0;
  cfg.usedBytes += f;
  if (cfg.capMB) {
    bool hit = cfg.usedBytes >= (uint64_t)cfg.capMB * 1048576ULL;
    if (hit && !capHit) { evt(1, EV_SYSTEM, "Data cap reached: forwarding paused"); }
    capHit = hit;
  } else capHit = false;
  uint32_t now = millis();
  if (now - lastUsageSave > 1800000UL) {  // at most every 30 min, and only if usage moved
    lastUsageSave = now;
    if (cfg.usedBytes / 1048576ULL != fwdSaved / 1048576ULL) { fwdSaved = cfg.usedBytes; cfgMark(); }
  }
}
String histJson(uint32_t *a) {
  String s = "[";
  for (int k = 0; k < hTN; k++) { if (k) s += ','; s += a[(hTH - hTN + k + HT) % HT]; }
  return s + "]";
}
