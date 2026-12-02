// Offline dashboard: one self-contained page, no external fonts/scripts/images.
// Stored in flash (PROGMEM) so a single .bin at 0x0 contains everything.
#pragma once
#include <pgmspace.h>

static const char WELCOME_HTML[] PROGMEM = R"HTML(<!doctype html><html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover"><title>Welcome</title>
<style>body{margin:0;min-height:100vh;display:grid;place-items:center;background:#0f1a22;color:#e8eef2;font:17px/1.5 system-ui,-apple-system,Segoe UI,Roboto,sans-serif;padding:24px}
main{max-width:420px}h1{font-size:28px;margin:0 0 8px}p{color:#8ea3b3}a{display:inline-block;margin:8px 8px 0 0;padding:13px 20px;border-radius:12px;background:#ffb454;color:#1a1200;text-decoration:none;font-weight:600}
a.s{background:#26394a;color:#e8eef2}</style></head><body><main><h1>Welcome to ESP-Toolkit PRO v2.1</h1>
<p>You are connected to a local Wi-Fi toolkit. Nothing here needs internet access.</p>
<a href="/accept">Continue</a><a class="s" href="/">Open dashboard</a></main></body></html>)HTML";

static const char INDEX_HTML[] PROGMEM = R"HTML(<!doctype html>
<html lang="en" data-theme="dark"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="color-scheme" content="dark light"><title>ESP-Toolkit PRO v2.1</title>
<style>
:root{--bg:#0f1a22;--card:#17262f;--line:#26394a;--tx:#e8eef2;--mu:#8ea3b3;--ac:#ffb454;--acx:#1a1200;--ok:#6fd3a0;--bad:#ff6b6b;--warn:#f5d06b;--r:14px}
:root[data-theme=light]{--bg:#f2f4f1;--card:#fff;--line:#d9dfd9;--tx:#16202a;--mu:#5b6b78;--ac:#a85a00;--acx:#fff;--ok:#1b8a57;--bad:#c53030;--warn:#946b00}
*{box-sizing:border-box}
body{margin:0;background:var(--bg);color:var(--tx);font:16px/1.45 system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;padding:env(safe-area-inset-top) env(safe-area-inset-right) env(safe-area-inset-bottom) env(safe-area-inset-left)}
header{display:flex;align-items:center;gap:10px;padding:14px 16px 6px;max-width:1000px;margin:0 auto}
header h1{font-size:21px;margin:0;flex:1}
.badge{font-size:13px;padding:4px 10px;border-radius:99px;border:1px solid var(--line);color:var(--mu)}
nav{position:sticky;top:0;z-index:5;background:var(--bg);border-bottom:1px solid var(--line);overflow-x:auto;white-space:nowrap;-webkit-overflow-scrolling:touch}
nav div{max-width:1000px;margin:0 auto;padding:0 10px}
nav button{background:none;border:0;border-bottom:3px solid transparent;color:var(--mu);font:inherit;padding:12px 12px 9px;min-height:44px;cursor:pointer}
nav button.on{color:var(--tx);border-color:var(--ac)}
main{max-width:1000px;margin:0 auto;padding:14px 16px 40px}
.tab{display:none}.tab.on{display:block}
.grid{display:grid;gap:14px;grid-template-columns:repeat(auto-fit,minmax(270px,1fr))}
.card{background:var(--card);border:1px solid var(--line);border-radius:var(--r);padding:16px}
.card h2{font-size:16px;margin:0 0 10px}
.mu{color:var(--mu);font-size:14px}.ok{color:var(--ok)}.bad{color:var(--bad)}.warn{color:var(--warn)}
.kv{display:flex;justify-content:space-between;gap:12px;padding:6px 0;border-bottom:1px solid var(--line)}.kv:last-child{border:0}.kv span:last-child{text-align:right;word-break:break-all}
button,.btn{font:inherit;min-height:44px;padding:9px 16px;border-radius:11px;border:1px solid var(--line);background:var(--card);color:var(--tx);cursor:pointer;text-decoration:none;display:inline-flex;align-items:center;justify-content:center}
button.p{background:var(--ac);border-color:var(--ac);color:var(--acx);font-weight:600}
button.d{border-color:var(--bad);color:var(--bad)}
button:disabled{opacity:.5}
button:focus-visible,input:focus-visible,select:focus-visible,nav button:focus-visible{outline:2px solid var(--ac);outline-offset:2px}
input,select{font:inherit;width:100%;min-height:44px;padding:9px 12px;border-radius:11px;border:1px solid var(--line);background:var(--bg);color:var(--tx);margin:4px 0 10px}
label{font-size:14px;color:var(--mu)}
.row{display:grid;grid-template-columns:1fr auto;gap:4px 12px;align-items:center;padding:12px 0;border-bottom:1px solid var(--line)}
.row:last-child{border:0}.row .bar{grid-column:1/-1}.row .acts{grid-column:1/-1;display:flex;gap:8px}.row .acts button{min-height:36px;padding:4px 12px;font-size:14px}
.bar{height:8px;border-radius:6px;background:var(--line);overflow:hidden}.bar i{display:block;height:100%;background:var(--ac);border-radius:6px}
.modes{display:grid;gap:10px}.mode{text-align:left;flex-direction:column;align-items:flex-start;gap:2px}.mode.on{border-color:var(--ac);box-shadow:inset 0 0 0 1px var(--ac)}.mode small{color:var(--mu)}
canvas.sp{width:100%;height:72px;display:block}
.cols{display:flex;align-items:flex-end;gap:4px;height:150px;margin:8px 0}.cols div{flex:1;display:flex;flex-direction:column;justify-content:flex-end;align-items:center;height:100%;font-size:12px;color:var(--mu)}.cols i{width:100%;border-radius:5px 5px 0 0;background:var(--ac);min-height:2px;display:block}
.gauge{width:100%;max-width:340px;display:block;margin:0 auto}
.big{font-size:40px;font-weight:700;text-align:center;line-height:1}
.toast{position:fixed;left:50%;bottom:calc(20px + env(safe-area-inset-bottom));transform:translateX(-50%);background:var(--tx);color:var(--bg);padding:11px 18px;border-radius:12px;max-width:90vw;z-index:9;display:none}
.note{font-size:14px;color:var(--mu);margin:8px 0 0}
progress{width:100%;height:10px}
@media(prefers-reduced-motion:no-preference){.bar i,.cols i{transition:height .4s,width .4s}}
/* lightweight glass aesthetic, no external assets */
body{background:radial-gradient(ellipse at top right,#28475d 0,transparent 55%),var(--bg);background-attachment:fixed} .card{box-shadow:0 8px 25px #0002;border-color:var(--line);background:color-mix(in srgb,var(--card) 94%,transparent)} header h1{letter-spacing:-.5px} nav{backdrop-filter:blur(10px)} #healthScore{color:var(--ac)}
</style></head><body>
<header><h1>ESP-Toolkit PRO v2.1</h1><button id="langBtn">বাংলা</button><span class="badge" id="badge">connecting</span><button id="themeBtn" aria-label="Switch dark or light mode">Theme</button></header>
<nav><div id="tabs"></div></nav>
<main>

<section class="tab" id="t-home"><div class="grid">
<div class="card"><h2>Operating mode</h2><div class="modes" id="modes"></div><p class="note">Changing mode restarts the device. Only one mode runs at a time.</p></div>
<div class="card"><h2>Hotspot</h2><div id="apInfo"></div></div>
<div class="card"><h2>Router link</h2><div id="staInfo"></div></div>
<div class="card"><h2>At a glance</h2><div id="glance"></div></div>
</div></section>

<section class="tab" id="t-scan"><div class="card">
<div style="display:flex;gap:10px;align-items:center"><button class="p" id="scanBtn">Scan networks</button><span class="mu" id="scanMsg"></span></div>
<div id="scanList"></div>
<p class="note">Scanning briefly pauses the hotspot radio, so connected phones may stall for a second or two.</p></div></section>

<section class="tab" id="t-chan"><div class="card"><h2>2.4 GHz channel load</h2>
<div class="cols" id="chanCols"></div><div id="chanTip"></div>
<p class="note">Estimated from the access points the scan can see, weighted by signal strength and neighbouring-channel overlap. The ESP8266 cannot measure real airtime use.</p>
<button id="chanScan">Scan again</button></div></section>

<section class="tab" id="t-sig"><div class="grid">
<div class="card"><h2 id="sigTitle">Signal to your router</h2>
<svg class="gauge" viewBox="0 0 200 120" aria-hidden="true"><path d="M20 100A80 80 0 0 1 180 100" fill="none" stroke="var(--line)" stroke-width="14" stroke-linecap="round"/>
<path id="arc" d="M20 100A80 80 0 0 1 180 100" fill="none" stroke="var(--ac)" stroke-width="14" stroke-linecap="round" stroke-dasharray="0 252"/></svg>
<div class="big" id="sigDbm">-</div><div class="mu" style="text-align:center" id="sigTxt">Not connected</div>
<canvas class="sp" id="spSig"></canvas>
<p class="note" id="sigNote"></p><button id="trkStop" style="display:none">Stop tracking</button></div>
<div class="card"><h2>About this meter</h2><p class="mu">By default the meter reads the link between this device and your router. Choose Track on a network in Scanner to follow any nearby access point; that mode rescans every few seconds and can interrupt hotspot clients.</p></div>
</div></section>

<section class="tab" id="t-net"><div class="grid">
<div class="card"><h2>Join your router</h2>
<label for="cSsid">Network name</label><input id="cSsid" maxlength="32" autocomplete="off" autocapitalize="none">
<label for="cPw">Password</label><input id="cPw" type="password" maxlength="63" autocomplete="off">
<div style="display:flex;gap:10px;flex-wrap:wrap"><button class="p" id="cGo">Save and connect</button><button id="cForget">Forget</button></div>
<p class="note" id="cNote"></p></div>
<div class="card"><h2>Network monitor</h2><div id="netInfo"></div></div>
<div class="card"><h2>Signal history</h2><canvas class="sp" id="spR"></canvas><h2 style="margin-top:14px">Router latency (ms)</h2><canvas class="sp" id="spG"></canvas></div>
<div class="card"><h2>Internet connectivity</h2><div id="inetInfo"></div><canvas class="sp" id="spI"></canvas>
<label style="display:flex;gap:10px;align-items:center;margin-top:10px"><input type="checkbox" id="monOn" style="width:auto;min-height:auto;margin:0"> Check automatically every 15 seconds</label></div>
</div></section>

<section class="tab" id="t-cli"><div class="card"><h2>Devices on the hotspot</h2><div id="cliList"></div></div></section>

<section class="tab" id="t-sys"><div class="grid" id="sysGrid"></div></section>

<section class="tab" id="t-files"><div class="grid">
<div class="card"><h2>Stored files</h2><div id="fileList"></div><div class="mu" id="fsInfo"></div></div>
<div class="card"><h2>Upload</h2><input type="file" id="upf"><button class="p" id="upGo">Upload file</button>
<p class="note">File names use letters, numbers, dot, dash and underscore. Upload welcome.html to replace the captive portal welcome page.</p></div>
</div></section>

<section class="tab" id="t-set"><div class="grid">
<div class="card"><h2>Hotspot name and password</h2>
<label for="sSsid">Name</label><input id="sSsid" maxlength="32">
<label for="sPass">Password (8 to 63 characters)</label><input id="sPass" type="password" maxlength="63" autocomplete="new-password">
<label for="sChan">Channel</label><select id="sChan"></select>
<button class="p" id="sGo">Save and restart</button>
<p class="note">Admin actions ask for a login: user admin, use the configured admin password (default Toolkit8266). If your router is joined, the hotspot follows the router's channel.</p></div>
<div class="card"><h2>Appearance</h2><button id="theme2">Switch dark or light</button></div>
<div class="card"><h2>Firmware update</h2><input type="file" id="otaF" accept=".bin"><button class="p" id="otaGo">Install firmware</button><progress id="otaP" value="0" max="100" style="display:none"></progress><p class="note" id="otaMsg">Choose a .bin built for this board. The device restarts when done.</p></div>
<div class="card"><h2>Restart and reset</h2><button id="rst">Restart</button>
<label style="display:flex;gap:10px;align-items:center;margin-top:12px"><input type="checkbox" id="wipe" style="width:auto;min-height:auto;margin:0"> Also erase stored files</label>
<button class="d" id="fct" style="margin-top:8px">Factory reset</button>
<p class="note">Factory reset restores the default hotspot (ESP-Toolkit) and Toolkit mode and forgets your router.</p></div>
</div></section>
<section class="tab" id="t-pro"><div class="grid">
<div class="card"><h2>Traffic • ট্রাফিক</h2><div id="proStats"></div><canvas class="sp" id="proUp"></canvas><canvas class="sp" id="proDn"></canvas><p class="note">Hotspot bytes including local traffic. Upload/download charts show recent samples; rates are approximate.</p></div>
<div class="card"><h2>Wi-Fi History</h2><button id="proHistBtn">Refresh history</button> <a class="btn" href="/api/pro/csv">CSV</a><div id="proHistory"></div><p class="note">Duplicate names may be legitimate mesh or multiple APs. History is RAM only.</p></div>
<div class="card"><h2>Advanced settings</h2><label>Setting</label><select id="proKey"><option value="scanEvery">Auto scan (seconds; 0 off, 20–3600)</option><option value="scanSkip">Skip scan with clients (0/1)</option><option value="weakDbm">Weak signal (-100 to -40)</option><option value="capMB">Monthly traffic cap MiB (0 off)</option><option value="led">LED (0 off, 1 on, 2 pulse, 3 status)</option><option value="restartH">Restart interval hours (0 off)</option><option value="fw">Firewall (0/1)</option><option value="dns1">Repeater DNS (IP)</option><option value="roam">Auto reconnect (0/1)</option><option value="memRec">Memory guard (0/1)</option><option value="guest">Guest upstream subnet filter (0/1)</option><option value="macMode">MAC policy (0 block list, 1 allow list)</option><option value="capDay">Monthly reset day (1–28)</option><option value="weakAlert">Weak signal alert (0/1)</option><option value="tz">Timezone minutes (BD = 360)</option><option value="ntp">NTP (0/1)</option><option value="rsAt">Daily restart minute (-1 disabled)</option><option value="adminPass">Admin password (6–63 chars)</option></select><input id="proVal" autocomplete="off"><button id="proSave">Save</button><p class="note">DNS applies on reconnect/restart. Data cap is approximate.</p></div>
<div class="card"><h2>Router profiles</h2><select id="proProf"></select><input id="proSsid" placeholder="SSID"><input id="proPass" type="password" placeholder="Router password"><label><input type="checkbox" id="proUse" style="width:auto;min-height:auto"> Use this profile and restart</label><button id="proProfSave">Save profile</button><p class="note">Saving replaces the selected profile, including password.</p></div>
<div class="card"><h2>Own hotspot device policies</h2><div id="proDevs"></div><label>Client MAC</label><input id="proMac" placeholder="AA:BB:CC:DD:EE:FF"><label>Upload / download limits (kbps, 0 unlimited)</label><input id="proUL" value="0" type="number"><input id="proDL" value="0" type="number"><label>Session quota MiB (0 unlimited)</label><input id="proQuota" value="0" type="number"><label><input id="proBlock" type="checkbox" style="width:auto;min-height:auto"> Block forwarding / local traffic</label><label><input type="checkbox" id="proAllow" style="width:auto;min-height:auto"> Add to allow list</label><button id="proDevSave">Apply policy</button><p class="note">Do not block your own admin device. Limits drop excess packets, and quota resets on reboot.</p></div>
<div class="card"><h2>Outbound IPv4 firewall</h2><select id="proRuleIndex"></select><label>Rule: action, protocol, port, destination IP, prefix, enabled</label><input id="proRule" value="0,6,80,0.0.0.0,0,0"><button id="proRuleSave">Save rule</button><p class="note">Action 0 block, 1 allow; protocol 0 any, 1 ICMP, 6 TCP, 17 UDP; port 0 any; enabled 0/1. First match wins. Enable firewall in settings. Not a complete security boundary.</p><div id="proRules"></div></div>
<div class="card"><h2>Diagnostics</h2><input id="proHost" value="example.com"><button id="proDiag">DNS + TCP 443 test</button><div id="proDiagOut"></div><p class="note">Use only authorized targets. TCP latency is not ICMP ping.</p></div>
<div class="card"><h2>System event log</h2><button id="proLogsBtn">Refresh</button><a class="btn" href="/api/pro/backup">Settings backup</a><div id="proLogs"></div><p class="note">Logs are RAM only. Backup excludes passwords.</p></div></div></section><section class="tab" id="t-full"><div class="grid">
<div class="card"><h2 data-bn="নেটওয়ার্ক স্বাস্থ্য">Network health</h2><div class="big" id="healthScore">—</div><p class="note">Heuristic: successful TCP reachability checks and router RSSI; not a service guarantee.</p><button id="fullRefresh" data-bn="রিফ্রেশ">Refresh</button></div>
<div class="card"><h2 data-bn="পিং ও প্যাকেট লস">ICMP ping & packet loss</h2><input id="pingHost" value="1.1.1.1"><button id="pingGo" class="p" data-bn="পিং পরীক্ষা">Run 4 pings</button><div id="pingOut" class="mu"></div><p class="note">Use only targets you are authorized to test. Four samples; not long-term loss.</p></div>
<div class="card"><h2 data-bn="HTTP স্ট্যাটাস">HTTP status</h2><input id="httpUrl" value="http://example.com/"><button id="httpGo" data-bn="পরীক্ষা">Check HTTP HEAD</button><div id="httpOut"></div><p class="note">HTTP only; no passwords or private tokens in URLs.</p></div>
<div class="card"><h2 data-bn="ডাউনলোড গতি পরীক্ষা">Download throughput sample</h2><label>Authorized HTTP file URL</label><input id="speedUrl" placeholder="http://your-server/test.bin"><button id="speedGo" data-bn="গতি পরীক্ষা">Test download</button><div id="speedOut"></div><p class="note">Up to 256 KiB or 2.5 seconds of body transfer. Measures ESP8266 itself, not your broadband maximum.</p></div>
<div class="card"><h2 data-bn="হটস্পট IP ও DNS">Hotspot IP / DHCP / DNS</h2><label>AP address</label><input id="fullIp"><label>Subnet mask</label><input id="fullMask"><label>Primary / secondary DNS (0.0.0.0 = automatic)</label><input id="fullDns1"><input id="fullDns2"><button id="fullNetSave" data-bn="সেভ ও রিস্টার্ট">Save and restart</button><p class="note">DHCP pool is managed by ESP8266 core; hotspot clients get primary DNS in repeater mode. Reconnect using the new AP address.</p></div>
<div class="card"><h2 data-bn="হটস্পট সময়সূচি">Hotspot schedule</h2><label>Off from / until (local time)</label><input type="time" id="hsFrom"><input type="time" id="hsTo"><button id="hsSave" data-bn="সময় সেভ">Save</button> <button id="hsClear" data-bn="বন্ধ">Disable</button><p class="note">Router + NTP required. AP only shuts down when no clients are associated. Safety recovery after a maximum of 1 hour off or router failure; recovery disables the schedule if still in the off window. Three-minute boot grace.</p></div>
<div class="card"><h2 data-bn="ওয়াইফাই QR কোড">Wi-Fi QR code</h2><button id="qrGo" data-bn="QR দেখাও">Show private Wi-Fi QR</button> <button id="qrHide" data-bn="লুকাও">Hide</button><div id="qrOut" style="text-align:center;margin-top:12px"></div><p class="note">Contains hotspot password; show only to trusted people. Generated offline on your phone.</p></div>
<div class="card"><h2 data-bn="টেলিগ্রাম নোটিফিকেশন">Telegram notifications</h2><label>Bot token (blank retains saved token)</label><input type="password" id="tgToken" autocomplete="off"><label>Numeric chat ID</label><input id="tgChat"><label><input type="checkbox" id="tgOn" style="width:auto;min-height:auto"> Enable</label><button id="tgSave" data-bn="সেভ ও টেস্ট">Save and queue test</button><p class="note">Upload a current trusted root CA PEM as telegram-ca.pem under Files. Requires correct NTP time, internet and sufficient free heap. No insecure TLS fallback. Check System event log.</p></div>
<div class="card"><h2 data-bn="সেটিংস রিস্টোর">Restore settings</h2><input type="file" id="restoreFile" accept=".txt"><button id="restoreGo" data-bn="রিস্টোর">Restore preferences</button><p class="note">Restores safe operational settings only. Passwords, IP addresses and access policies stay unchanged.</p></div>
<div class="card"><h2 data-bn="আউটেজ ও ফার্মওয়্যার ইতিহাস">Outage & firmware history</h2><button id="auditGo" data-bn="ইতিহাস দেখুন">Load history</button> <button id="auditOld">Previous log</button><pre id="auditOut" style="white-space:pre-wrap;overflow-wrap:anywhere;max-height:250px;overflow:auto"></pre><p class="note">Persistent rolling log, coalesced to reduce flash wear. Time 0 means clock not yet synced.</p></div>
</div></section>
</main><div class="toast" id="toast" role="status"></div>
<script>
const $=s=>document.querySelector(s),sleep=ms=>new Promise(r=>setTimeout(r,ms));
const esc=s=>String(s).replace(/[&<>"']/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[c]));
const css=v=>getComputedStyle(document.documentElement).getPropertyValue(v).trim();
const kb=b=>b>=1048576?(b/1048576).toFixed(2)+' MB':(b/1024).toFixed(1)+' KB';
const dur=s=>{const d=Math.floor(s/86400),h=Math.floor(s%86400/3600),m=Math.floor(s%3600/60);return(d?d+'d ':'')+(h||d?h+'h ':'')+m+'m '+(s%60)+'s'};
const pct=r=>Math.max(0,Math.min(100,Math.round(2*(r+100))));
const qual=r=>r>=-60?'Excellent':r>=-70?'Good':r>=-80?'Fair':'Weak';
const qcls=r=>r>=-70?'ok':r>=-80?'warn':'bad';
const kv=(k,v)=>`<div class="kv"><span class="mu">${k}</span><span>${v}</span></div>`;
const MODES=[['Toolkit','Hotspot and router link together. Scanner, monitors and portal all work.'],['Hotspot only','Hotspot, portal and files. The radio cannot scan or join a router.'],['Repeater','Shares your router\u2019s internet through the hotspot with NAT. Scanner and portal are off.']];
const TABS=[['home','Overview'],['scan','Scanner'],['chan','Channels'],['sig','Signal'],['net','Network'],['cli','Devices'],['sys','System'],['files','Files'],['set','Settings'],['pro','PRO Tools'],['full','More Tools']];
let S={},NETS=[],tab='home',trk=null,sigBuf=[],maxHeap=0,lastNet=0,pre=false,NET={};
function toast(m){const t=$('#toast');t.textContent=m;t.style.display='block';clearTimeout(t._t);t._t=setTimeout(()=>t.style.display='none',3500)}
async function api(p,o){const r=await fetch(p,o);let j=null;try{j=await r.json()}catch(e){}
 if(!r.ok)throw new Error((j&&j.err)||(r.status==401?'Login needed: user admin, use the configured admin password (default Toolkit8266)':'Request failed ('+r.status+')'));return j}
const post=(p,d)=>api(p,{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:new URLSearchParams(d||{})});
async function act(fn){try{return await fn()}catch(e){toast(e.message)}}
function setTheme(t){document.documentElement.dataset.theme=t;try{localStorage.setItem('th',t)}catch(e){}}
function flipTheme(){setTheme(document.documentElement.dataset.theme=='dark'?'light':'dark');redraw()}
(function(){let t=null;try{t=localStorage.getItem('th')}catch(e){}if(!t)t=matchMedia('(prefers-color-scheme: light)').matches?'light':'dark';setTheme(t)})();
$('#themeBtn').onclick=$('#theme2').onclick=flipTheme;

/* tabs */
$('#tabs').innerHTML=TABS.map(t=>`<button data-t="${t[0]}">${t[1]}</button>`).join('');
$('#tabs').onclick=e=>{const t=e.target.dataset.t;if(t)go(t)};
function go(t){tab=t;location.hash=t;document.querySelectorAll('.tab').forEach(x=>x.classList.toggle('on',x.id=='t-'+t));
 document.querySelectorAll('#tabs button').forEach(b=>b.classList.toggle('on',b.dataset.t==t));
 if(t=='full')fullLoad();if(t!='full'&&$('#qrOut'))$('#qrOut').replaceChildren();if(t=='pro')proLoad();if(t=='files')loadFiles();if(t=='cli')loadClients();if(t=='net'||t=='sig')loadNet();if(t=='scan'&&!NETS.length)scan();if(t=='chan')renderChan();redraw()}
function redraw(){if(tab=='sig')renderSig();if(tab=='net')renderNet()}

/* modes */
$('#modes').innerHTML=MODES.map((m,i)=>`<button class="mode" data-m="${i}"><b>${m[0]}</b><small>${m[1]}</small></button>`).join('');
$('#modes').onclick=e=>{const b=e.target.closest('.mode');if(!b)return;const m=+b.dataset.m;if(m==S.mode)return;
 if(confirm('Switch to '+MODES[m][0]+'? The device restarts and you may need to reconnect to its Wi-Fi.'))act(async()=>{await post('/api/mode',{mode:m});waitBack()})};
async function waitBack(){toast('Restarting. Reconnect to the hotspot if needed.');await sleep(6000);for(let i=0;i<40;i++){try{await api('/api/status');location.reload();return}catch(e){await sleep(2000)}}}

/* status */
function renderStatus(){const s=S;$('#badge').textContent=MODES[s.mode][0];$('#badge').className='badge';
 document.querySelectorAll('.mode').forEach(b=>b.classList.toggle('on',+b.dataset.m==s.mode));
 $('#apInfo').innerHTML=kv('Name',esc(s.apSsid))+kv('Address',s.apIp)+kv('Channel',s.apChan)+kv('Devices',s.clients)+kv('Captive portal',s.mode==2?'Off':'On');
 $('#staInfo').innerHTML=s.mode==1?'<p class="mu">Not available in Hotspot only mode.</p>':kv('Router',esc(s.staSsid)||'Not set')+kv('State',s.connected?'<span class="ok">Connected</span>':'<span class="bad">Not connected</span>')+(s.connected?kv('IP',s.staIp)+kv('Signal',s.rssi+' dBm, '+qual(s.rssi))+kv('Channel',s.staChan):'')+(s.mode==2?kv('NAT',s.napt?'<span class="ok">Active</span>':'<span class="warn">'+esc(s.naptMsg||'Waiting for router')+'</span>'):'');
 $('#glance').innerHTML=kv('Free RAM',kb(s.heap))+kv('Up for',dur(s.up))+kv('Firmware',s.fw);
 maxHeap=Math.max(maxHeap,s.heap);renderSys();
 if(!pre){pre=true;$('#sSsid').value=s.apSsid;$('#sChan').value=s.apChan;$('#cSsid').value=s.staSsid||'';$('#monOn').checked=!!s.mon}
 $('#cNote').textContent=s.mode==1?'Switch to Toolkit or Repeater mode to join a router.':'';}
function renderSys(){const s=S;if(!s.heap)return;const used=s.fsTotal?Math.round(100*s.fsUsed/s.fsTotal):0,fl=Math.round(100*s.sketch/s.flashCfg);
 const bar=p=>`<div class="bar"><i style="width:${p}%"></i></div>`;
 $('#sysGrid').innerHTML=`<div class="card"><h2>Memory</h2>${kv('Free heap',kb(s.heap))}${kv('Largest free block',kb(s.maxBlock))}${kv('Fragmentation',s.frag+'%')}${bar(100-Math.round(100*s.heap/maxHeap))}<p class="note">Bar shows RAM in use compared with the most free RAM seen since this page opened.</p></div>
 <div class="card"><h2>CPU</h2>${kv('Clock',s.cpu+' MHz')}${kv('Main loop speed',s.loops+' per second')}${kv('Activity estimate',s.load+'%')}${bar(s.load)}<p class="note">The ESP8266 has no CPU load counter. The estimate compares loop speed with the fastest speed seen since boot, so it is a rough guide only.</p></div>
 <div class="card"><h2>Flash</h2>${kv('Chip size',kb(s.flashReal))}${kv('Configured size',kb(s.flashCfg))}${kv('Firmware',kb(s.sketch))}${kv('Free for updates',kb(s.sketchFree))}${bar(fl)}${kv('Speed',(s.flashSpeed/1e6)+' MHz')}</div>
 <div class="card"><h2>LittleFS</h2>${s.fsOK?kv('Used',kb(s.fsUsed)+' of '+kb(s.fsTotal))+bar(used):'<p class="bad">Filesystem unavailable</p>'}</div>
 <div class="card"><h2>Device</h2>${kv('Uptime',dur(s.up))}${kv('Last reset',esc(s.reset))}${kv('Chip ID',s.chip)}${kv('Station MAC',s.mac)}${kv('Hotspot MAC',s.apMac)}${kv('Arduino core',esc(s.core))}${kv('SDK',esc(s.sdk))}</div>`}

/* scan */
async function scan(){$('#scanBtn').disabled=true;$('#scanMsg').textContent='Scanning';
 try{await post('/api/scan/start');for(let i=0;i<20;i++){await sleep(900);const r=await api('/api/scan');if(!r.busy){NETS=r.nets||[];break}}}catch(e){toast(e.message)}
 $('#scanBtn').disabled=false;$('#scanMsg').textContent=NETS.length+' found';renderScan();if(tab=='chan')renderChan()}
function renderScan(){const l=[...NETS].sort((a,b)=>b.r-a.r);
 $('#scanList').innerHTML=l.map(n=>`<div class="row"><div><b>${n.s?esc(n.s):'<i>Hidden network</i>'}</b><div class="mu">Channel ${n.c}, ${n.e}, ${esc(n.b)}</div></div><div class="${qcls(n.r)}">${n.r} dBm</div><div class="bar"><i style="width:${pct(n.r)}%"></i></div><div class="acts"><button data-use="${esc(n.s)}">Use as router</button><button data-trk="${esc(n.b)}" data-nm="${esc(n.s)}">Track signal</button></div></div>`).join('')||'<p class="mu">No networks found yet.</p>'}
$('#scanBtn').onclick=$('#chanScan').onclick=scan;
$('#scanList').onclick=e=>{const b=e.target.closest('button');if(!b)return;
 if(b.dataset.use!==undefined){$('#cSsid').value=b.dataset.use;go('net');$('#cPw').focus()}
 else if(b.dataset.trk){startTrack(b.dataset.trk,b.dataset.nm)}};

/* channels */
function renderChan(){const sc=Array(14).fill(0),cn=Array(14).fill(0);
 NETS.forEach(n=>{if(n.c<1||n.c>13)return;cn[n.c]++;const w=Math.max(0,Math.min(1,(n.r+100)/60));for(let k=1;k<=13;k++){const o=1-Math.abs(k-n.c)/5;if(o>0)sc[k]+=w*o}});
 const mx=Math.max(1,...sc.slice(1));let h='';for(let k=1;k<=13;k++)h+=`<div><span>${cn[k]||''}</span><i style="height:${Math.round(sc[k]/mx*100)}%"></i><span>${k}</span></div>`;
 $('#chanCols').innerHTML=h;
 if(!NETS.length){$('#chanTip').innerHTML='<p class="mu">Run a scan to see channel load.</p>';return}
 let best=1;[1,6,11].forEach(k=>{if(sc[k]<sc[best])best=k});
 $('#chanTip').innerHTML=`<p>Least crowded non-overlapping channel: <b class="ok">${best}</b></p>`}

/* signal */
function gauge(r){const f=Math.max(0,Math.min(1,(r+100)/70));$('#arc').setAttribute('stroke-dasharray',(252*f)+' 252');$('#arc').setAttribute('stroke',css(r>=-70?'--ok':r>=-80?'--warn':'--bad'))}
function spark(id,a,lo,hi,col){const c=$('#'+id);if(!c||!c.clientWidth)return;const d=devicePixelRatio||1,w=c.clientWidth,h=c.clientHeight;c.width=w*d;c.height=h*d;const g=c.getContext('2d');g.scale(d,d);g.clearRect(0,0,w,h);
 g.strokeStyle=css('--line');g.lineWidth=1;g.beginPath();g.moveTo(0,h-.5);g.lineTo(w,h-.5);g.stroke();if(a.length<2)return;
 g.strokeStyle=col||css('--ac');g.lineWidth=2;g.lineJoin='round';g.beginPath();let pen=false;
 a.forEach((v,i)=>{if(v==null){pen=false;return}const x=2+i*(w-4)/(a.length-1),y=h-3-(Math.min(Math.max(v,lo),hi)-lo)/(hi-lo)*(h-6);pen?g.lineTo(x,y):g.moveTo(x,y);pen=true});g.stroke()}
function renderSig(){let r=null;
 if(trk){r=trk.r;$('#sigTitle').textContent='Tracking '+(trk.nm||trk.b);$('#sigNote').textContent='Rescanning about every 5 seconds. Hotspot clients may stall.';$('#trkStop').style.display=''}
 else{r=S.connected?S.rssi:null;$('#sigTitle').textContent='Signal to your router';$('#sigNote').textContent=S.connected?'':'Join a router in Network to use the live meter.';$('#trkStop').style.display='none'}
 if(r==null){$('#sigDbm').textContent='-';$('#sigTxt').textContent=trk?'Network not seen':'Not connected';gauge(-100)}
 else{$('#sigDbm').textContent=r+' dBm';$('#sigTxt').textContent=qual(r)+', '+pct(r)+'%';gauge(r)}
 spark('spSig',sigBuf,-95,-30)}
function pushSig(){const r=trk?trk.r:(S.connected?S.rssi:null);sigBuf.push(r);if(sigBuf.length>60)sigBuf.shift()}
async function trackLoop(){if(!trk)return;try{await post('/api/scan/start');for(let i=0;i<20&&trk;i++){await sleep(900);const r=await api('/api/scan');if(!r.busy){const n=(r.nets||[]).find(x=>x.b==trk.b);trk.r=n?n.r:null;pushSig();if(tab=='sig')renderSig();break}}}catch(e){toast(e.message)}
 if(trk){await sleep(2500);trackLoop()}}
function startTrack(b,nm){trk={b:b,nm:nm,r:null};sigBuf=[];go('sig');trackLoop()}
$('#trkStop').onclick=()=>{trk=null;sigBuf=[];renderSig()};

/* network monitor */
async function loadNet(){try{NET=await api('/api/net');lastNet=Date.now();renderNet()}catch(e){}}
function renderNet(){const n=NET;if(!n||n.hist===undefined)return;const i=n.inet;
 $('#netInfo').innerHTML=n.connected?kv('Router',esc(n.ssid))+kv('Signal',n.rssi+' dBm')+kv('Gateway',n.gw)+kv('Subnet mask',n.mask)+kv('DNS',n.dns)+kv('Gateway reply',n.gwMs>=0?n.gwMs+' ms':'No reply'):'<p class="mu">Not connected to a router.</p>';
 $('#inetInfo').innerHTML=n.connected?kv('Status',i.ms==-2?'Waiting':i.up?'<span class="ok">Online</span>':'<span class="bad">Offline</span>')+kv('Latency',i.ms>=0?i.ms+' ms':'-')+kv('DNS lookup',i.dns>=0?i.dns+' ms':(i.dns==-1?'Failed':'-'))+kv('Checks, failures',i.checks+', '+i.fails)+kv('Outages',i.outages):'<p class="mu">Connect to a router first.</p>';
 spark('spR',n.hist.r.map(v=>v===0?null:v),-95,-30);spark('spG',n.hist.g.map(v=>v<0?null:v),0,Math.max(50,...n.hist.g));spark('spI',n.hist.i.map(v=>v<0?null:v),0,Math.max(100,...n.hist.i));$('#monOn').checked=!!n.mon}
$('#monOn').onchange=e=>act(()=>post('/api/monitor',{on:e.target.checked?1:0}));
$('#cGo').onclick=()=>act(async()=>{const s=$('#cSsid').value.trim();if(!s)return toast('Enter the network name');await post('/api/connect',{ssid:s,pw:$('#cPw').value});toast('Connecting');$('#cPw').value=''});
$('#cForget').onclick=()=>act(async()=>{await post('/api/connect',{ssid:'',pw:''});$('#cSsid').value='';toast('Router forgotten')});

/* devices */
async function loadClients(){try{const r=await api('/api/clients');$('#cliList').innerHTML=r.clients.map(c=>kv(esc(c.ip),esc(c.m))).join('')||'<p class="mu">No devices connected besides this one, or none have received an address yet.</p>'}catch(e){}}

/* files */
async function loadFiles(){try{const r=await api('/api/files');$('#fileList').innerHTML=r.files.map(f=>`<div class="row"><div><b>${esc(f.n)}</b><div class="mu">${kb(f.s)}</div></div><div class="acts" style="grid-column:auto"><a class="btn" style="min-height:36px;padding:4px 12px;font-size:14px" href="/f?name=${encodeURIComponent(f.n)}">Download</a><button class="d" data-del="${esc(f.n)}">Delete</button></div></div>`).join('')||'<p class="mu">No files yet.</p>';
 $('#fsInfo').textContent=kb(r.used)+' used of '+kb(r.total)}catch(e){toast(e.message)}}
$('#fileList').onclick=e=>{const n=e.target.dataset.del;if(n&&confirm('Delete '+n+'?'))act(async()=>{await post('/api/delete',{name:n});loadFiles()})};
$('#upGo').onclick=()=>act(async()=>{const f=$('#upf').files[0];if(!f)return toast('Choose a file first');await api('/api/auth');
 const fd=new FormData();fd.append('file',f,f.name);const r=await fetch('/api/upload',{method:'POST',body:fd});const j=await r.json().catch(()=>({}));if(!r.ok||!j.ok)throw new Error(j.err||'Upload failed');toast('Uploaded');$('#upf').value='';loadFiles()});

/* settings */
$('#sChan').innerHTML=Array.from({length:13},(_,i)=>`<option>${i+1}</option>`).join('');
$('#sGo').onclick=()=>act(async()=>{const p=$('#sPass').value;if(p.length&&(p.length<8))return toast('Password must be at least 8 characters');
 if(!confirm('Save and restart? Reconnect with the new name and password.'))return;await post('/api/settings',{ssid:$('#sSsid').value.trim(),pass:p,chan:$('#sChan').value});toast('Saved. Restarting. Join the hotspot again.')});
$('#rst').onclick=()=>{if(confirm('Restart the device?'))act(async()=>{await post('/api/restart');waitBack()})};
$('#fct').onclick=()=>{if(confirm('Factory reset? Hotspot name, password, mode and router are erased.'))act(async()=>{await post('/api/reset',{wipe:$('#wipe').checked?1:0});toast('Reset. Join ESP-Toolkit again.')})};
$('#otaGo').onclick=()=>act(async()=>{const f=$('#otaF').files[0];if(!f)return toast('Choose a .bin file');if(!confirm('Install '+f.name+'? A wrong file can make the device unbootable until reflashed by cable.'))return;
 await api('/api/auth');const p=$('#otaP');p.style.display='';p.value=0;
 const x=new XMLHttpRequest();x.open('POST','/api/ota');x.upload.onprogress=e=>{if(e.lengthComputable)p.value=100*e.loaded/e.total};
 x.onload=()=>{let j={};try{j=JSON.parse(x.responseText)}catch(e){}if(j.ok){$('#otaMsg').textContent='Installed. Restarting.';waitBack()}else $('#otaMsg').textContent='Update failed: '+(j.err||x.status)};
 x.onerror=()=>{$('#otaMsg').textContent='Connection lost during update'};
 const fd=new FormData();fd.append('firmware',f,f.name);x.send(fd)});


async function proLive(){try{const x=await api('/api/pro/stats');$('#proStats').innerHTML=kv('Traffic hook',x.hook?'Active':'Unavailable')+kv('Upload',kb(x.up)+'/sample')+kv('Download',kb(x.down)+'/sample')+kv('Forwarded total',kb(x.used))+kv('Data cap',x.capHit?'Reached':'Not reached')+kv('Dropped frames',x.drop)+kv('Boots',x.boots)+kv('Safe mode',x.safe?'Yes':'No');spark('proUp',x.hUp,0,Math.max(1,...x.hUp));spark('proDn',x.hDn,0,Math.max(1,...x.hDn));$('#proDevs').innerHTML=x.devices.map(d=>kv(esc(d.mac),esc(d.name)+' '+(d.online?'online':'offline')+(d.blocked?' / blocked':'')+' · '+kb(d.rx+d.tx))).join('')}catch(e){$('#proStats').textContent=e.message}}
async function proHist(){const x=await api('/api/pro/history');$('#proHistory').innerHTML=x.seen.map(n=>kv(esc(n.ssid||'Hidden'),n.rssi+' dBm · '+esc(n.security)+(n.duplicate?' · shared SSID':''))).join('')+kv('Scan reports',x.reports.length)}
async function proLogs(){const x=await api('/api/pro/logs');$('#proLogs').innerHTML=x.map(e=>kv(e.uptime+'s',esc(e.message))).join('')}
async function proRules(){const x=await api('/api/pro/rules');$('#proRules').innerHTML=x.map((r,i)=>r.used?kv('Rule '+i,esc(r.rule)+' · hits '+r.hits):'').join('')}
let pc={};async function proLoad(){await proLive();await act(async()=>{pc=Object.assign(await api('/api/pro/config'),await api('/api/full/info'));$('#proProf').innerHTML=pc.profiles.map((n,i)=>`<option value="${i}">${i}: ${esc(n||'Empty')}</option>`).join('');$('#proProf').value=pc.active;$('#proSsid').value=pc.profiles[pc.active];$('#proVal').value=pc[$('#proKey').value]??'';await proHist();await proLogs();await proRules()})}
$('#proKey').onchange=()=>{$('#proVal').type=$('#proKey').value=='adminPass'?'password':'text';$('#proVal').value=pc[$('#proKey').value]??''};$('#proProf').onchange=()=>{$('#proSsid').value=pc.profiles[$('#proProf').value]||'';$('#proPass').value=''};
$('#proSave').onclick=()=>act(async()=>{await post('/api/pro/set',{key:$('#proKey').value,value:$('#proVal').value});toast('Saved');if($('#proKey').value=='adminPass')location.reload();else proLoad()});
$('#proProfSave').onclick=()=>act(async()=>{await post('/api/pro/profile',{index:$('#proProf').value,ssid:$('#proSsid').value,pass:$('#proPass').value,use:$('#proUse').checked?1:0});$('#proPass').value='';toast('Saved');if($('#proUse').checked)waitBack();else proLoad()});
$('#proDevSave').onclick=()=>act(async()=>{if(!confirm('Apply policy? Blocking your own device can prevent admin access.'))return;await post('/api/pro/device',{mac:$('#proMac').value,up:$('#proUL').value,down:$('#proDL').value,quota:$('#proQuota').value,block:$('#proBlock').checked?1:0,allow:$('#proAllow').checked?1:0});toast('Saved');proLive()});
$('#proRuleIndex').innerHTML=Array.from({length:12},(_,i)=>`<option>${i}</option>`).join('');$('#proRuleSave').onclick=()=>act(async()=>{await post('/api/pro/rule',{index:$('#proRuleIndex').value,rule:$('#proRule').value});toast('Saved');proRules()});
$('#proDiag').onclick=()=>act(async()=>{const x=await post('/api/pro/diag',{host:$('#proHost').value});$('#proDiagOut').innerHTML=kv('IP',esc(x.ip||'Unresolved'))+kv('DNS',x.dnsMs<0?'Failed':x.dnsMs+' ms')+kv('TCP 443',x.tcp443Ms<0?'No connection':x.tcp443Ms+' ms')});
$('#proHistBtn').onclick=()=>act(proHist);$('#proLogsBtn').onclick=()=>act(proLogs);

/* main loop */
async function tick(){try{S=await api('/api/status');renderStatus();pushSig();if(tab=='sig')renderSig();
 if((tab=='net'||tab=='sig')&&Date.now()-lastNet>4500)loadNet();if(tab=='cli')loadClients();if(tab=='pro')proLive()}
 catch(e){$('#badge').textContent='offline';$('#badge').className='badge bad'}
 setTimeout(tick,tab=='sig'?1500:2500)}
addEventListener('resize',redraw);
// QRCode for JavaScript, Kazuhiko Arase (MIT). See LICENSE-QR.txt.
const qrModules={
"QR8bitByte":function(module,exports,require){
var QRMode = require('./QRMode');

function QR8bitByte(data) {
	this.mode = QRMode.MODE_8BIT_BYTE;
	this.data = data;
}

QR8bitByte.prototype = {

	getLength : function() {
		return this.data.length;
	},
	
	write : function(buffer) {
		for (var i = 0; i < this.data.length; i++) {
			// not JIS ...
			buffer.put(this.data.charCodeAt(i), 8);
		}
	}
};

module.exports = QR8bitByte;

},
"QRBitBuffer":function(module,exports,require){
function QRBitBuffer() {
	this.buffer = [];
	this.length = 0;
}

QRBitBuffer.prototype = {

	get : function(index) {
		var bufIndex = Math.floor(index / 8);
		return ( (this.buffer[bufIndex] >>> (7 - index % 8) ) & 1) == 1;
	},
	
	put : function(num, length) {
		for (var i = 0; i < length; i++) {
			this.putBit( ( (num >>> (length - i - 1) ) & 1) == 1);
		}
	},
	
	getLengthInBits : function() {
		return this.length;
	},
	
	putBit : function(bit) {
	
		var bufIndex = Math.floor(this.length / 8);
		if (this.buffer.length <= bufIndex) {
			this.buffer.push(0);
		}
	
		if (bit) {
			this.buffer[bufIndex] |= (0x80 >>> (this.length % 8) );
		}
	
		this.length++;
	}
};

module.exports = QRBitBuffer;

},
"QRErrorCorrectLevel":function(module,exports,require){
module.exports = {
	L : 1,
	M : 0,
	Q : 3,
	H : 2
};


},
"QRMaskPattern":function(module,exports,require){
module.exports = {
	PATTERN000 : 0,
	PATTERN001 : 1,
	PATTERN010 : 2,
	PATTERN011 : 3,
	PATTERN100 : 4,
	PATTERN101 : 5,
	PATTERN110 : 6,
	PATTERN111 : 7
};

},
"QRMath":function(module,exports,require){
var QRMath = {

	glog : function(n) {
	
		if (n < 1) {
			throw new Error("glog(" + n + ")");
		}
		
		return QRMath.LOG_TABLE[n];
	},
	
	gexp : function(n) {
	
		while (n < 0) {
			n += 255;
		}
	
		while (n >= 256) {
			n -= 255;
		}
	
		return QRMath.EXP_TABLE[n];
	},
	
	EXP_TABLE : new Array(256),
	
	LOG_TABLE : new Array(256)

};
	
for (var i = 0; i < 8; i++) {
	QRMath.EXP_TABLE[i] = 1 << i;
}
for (var i = 8; i < 256; i++) {
	QRMath.EXP_TABLE[i] = QRMath.EXP_TABLE[i - 4]
		^ QRMath.EXP_TABLE[i - 5]
		^ QRMath.EXP_TABLE[i - 6]
		^ QRMath.EXP_TABLE[i - 8];
}
for (var i = 0; i < 255; i++) {
	QRMath.LOG_TABLE[QRMath.EXP_TABLE[i] ] = i;
}

module.exports = QRMath;

},
"QRMode":function(module,exports,require){
module.exports = {
    MODE_NUMBER :       1 << 0,
    MODE_ALPHA_NUM :    1 << 1,
    MODE_8BIT_BYTE :    1 << 2,
    MODE_KANJI :        1 << 3
};

},
"QRPolynomial":function(module,exports,require){
var QRMath = require('./QRMath');

function QRPolynomial(num, shift) {
	if (num.length === undefined) {
		throw new Error(num.length + "/" + shift);
	}

	var offset = 0;

	while (offset < num.length && num[offset] === 0) {
		offset++;
	}

	this.num = new Array(num.length - offset + shift);
	for (var i = 0; i < num.length - offset; i++) {
		this.num[i] = num[i + offset];
	}
}

QRPolynomial.prototype = {

	get : function(index) {
		return this.num[index];
	},
	
	getLength : function() {
		return this.num.length;
	},
	
	multiply : function(e) {
	
		var num = new Array(this.getLength() + e.getLength() - 1);
	
		for (var i = 0; i < this.getLength(); i++) {
			for (var j = 0; j < e.getLength(); j++) {
				num[i + j] ^= QRMath.gexp(QRMath.glog(this.get(i) ) + QRMath.glog(e.get(j) ) );
			}
		}
	
		return new QRPolynomial(num, 0);
	},
	
	mod : function(e) {
	
		if (this.getLength() - e.getLength() < 0) {
			return this;
		}
	
		var ratio = QRMath.glog(this.get(0) ) - QRMath.glog(e.get(0) );
	
		var num = new Array(this.getLength() );
		
		for (var i = 0; i < this.getLength(); i++) {
			num[i] = this.get(i);
		}
		
		for (var x = 0; x < e.getLength(); x++) {
			num[x] ^= QRMath.gexp(QRMath.glog(e.get(x) ) + ratio);
		}
	
		// recursive call
		return new QRPolynomial(num, 0).mod(e);
	}
};

module.exports = QRPolynomial;

},
"QRRSBlock":function(module,exports,require){
var QRErrorCorrectLevel = require('./QRErrorCorrectLevel');

function QRRSBlock(totalCount, dataCount) {
	this.totalCount = totalCount;
	this.dataCount  = dataCount;
}

QRRSBlock.RS_BLOCK_TABLE = [

	// L
	// M
	// Q
	// H

	// 1
	[1, 26, 19],
	[1, 26, 16],
	[1, 26, 13],
	[1, 26, 9],
	
	// 2
	[1, 44, 34],
	[1, 44, 28],
	[1, 44, 22],
	[1, 44, 16],

	// 3
	[1, 70, 55],
	[1, 70, 44],
	[2, 35, 17],
	[2, 35, 13],

	// 4		
	[1, 100, 80],
	[2, 50, 32],
	[2, 50, 24],
	[4, 25, 9],
	
	// 5
	[1, 134, 108],
	[2, 67, 43],
	[2, 33, 15, 2, 34, 16],
	[2, 33, 11, 2, 34, 12],
	
	// 6
	[2, 86, 68],
	[4, 43, 27],
	[4, 43, 19],
	[4, 43, 15],
	
	// 7		
	[2, 98, 78],
	[4, 49, 31],
	[2, 32, 14, 4, 33, 15],
	[4, 39, 13, 1, 40, 14],
	
	// 8
	[2, 121, 97],
	[2, 60, 38, 2, 61, 39],
	[4, 40, 18, 2, 41, 19],
	[4, 40, 14, 2, 41, 15],
	
	// 9
	[2, 146, 116],
	[3, 58, 36, 2, 59, 37],
	[4, 36, 16, 4, 37, 17],
	[4, 36, 12, 4, 37, 13],
	
	// 10		
	[2, 86, 68, 2, 87, 69],
	[4, 69, 43, 1, 70, 44],
	[6, 43, 19, 2, 44, 20],
	[6, 43, 15, 2, 44, 16],

	// 11
	[4, 101, 81],
	[1, 80, 50, 4, 81, 51],
	[4, 50, 22, 4, 51, 23],
	[3, 36, 12, 8, 37, 13],

	// 12
	[2, 116, 92, 2, 117, 93],
	[6, 58, 36, 2, 59, 37],
	[4, 46, 20, 6, 47, 21],
	[7, 42, 14, 4, 43, 15],

	// 13
	[4, 133, 107],
	[8, 59, 37, 1, 60, 38],
	[8, 44, 20, 4, 45, 21],
	[12, 33, 11, 4, 34, 12],

	// 14
	[3, 145, 115, 1, 146, 116],
	[4, 64, 40, 5, 65, 41],
	[11, 36, 16, 5, 37, 17],
	[11, 36, 12, 5, 37, 13],

	// 15
	[5, 109, 87, 1, 110, 88],
	[5, 65, 41, 5, 66, 42],
	[5, 54, 24, 7, 55, 25],
	[11, 36, 12],

	// 16
	[5, 122, 98, 1, 123, 99],
	[7, 73, 45, 3, 74, 46],
	[15, 43, 19, 2, 44, 20],
	[3, 45, 15, 13, 46, 16],

	// 17
	[1, 135, 107, 5, 136, 108],
	[10, 74, 46, 1, 75, 47],
	[1, 50, 22, 15, 51, 23],
	[2, 42, 14, 17, 43, 15],

	// 18
	[5, 150, 120, 1, 151, 121],
	[9, 69, 43, 4, 70, 44],
	[17, 50, 22, 1, 51, 23],
	[2, 42, 14, 19, 43, 15],

	// 19
	[3, 141, 113, 4, 142, 114],
	[3, 70, 44, 11, 71, 45],
	[17, 47, 21, 4, 48, 22],
	[9, 39, 13, 16, 40, 14],

	// 20
	[3, 135, 107, 5, 136, 108],
	[3, 67, 41, 13, 68, 42],
	[15, 54, 24, 5, 55, 25],
	[15, 43, 15, 10, 44, 16],

	// 21
	[4, 144, 116, 4, 145, 117],
	[17, 68, 42],
	[17, 50, 22, 6, 51, 23],
	[19, 46, 16, 6, 47, 17],

	// 22
	[2, 139, 111, 7, 140, 112],
	[17, 74, 46],
	[7, 54, 24, 16, 55, 25],
	[34, 37, 13],

	// 23
	[4, 151, 121, 5, 152, 122],
	[4, 75, 47, 14, 76, 48],
	[11, 54, 24, 14, 55, 25],
	[16, 45, 15, 14, 46, 16],

	// 24
	[6, 147, 117, 4, 148, 118],
	[6, 73, 45, 14, 74, 46],
	[11, 54, 24, 16, 55, 25],
	[30, 46, 16, 2, 47, 17],

	// 25
	[8, 132, 106, 4, 133, 107],
	[8, 75, 47, 13, 76, 48],
	[7, 54, 24, 22, 55, 25],
	[22, 45, 15, 13, 46, 16],

	// 26
	[10, 142, 114, 2, 143, 115],
	[19, 74, 46, 4, 75, 47],
	[28, 50, 22, 6, 51, 23],
	[33, 46, 16, 4, 47, 17],

	// 27
	[8, 152, 122, 4, 153, 123],
	[22, 73, 45, 3, 74, 46],
	[8, 53, 23, 26, 54, 24],
	[12, 45, 15, 28, 46, 16],

	// 28
	[3, 147, 117, 10, 148, 118],
	[3, 73, 45, 23, 74, 46],
	[4, 54, 24, 31, 55, 25],
	[11, 45, 15, 31, 46, 16],

	// 29
	[7, 146, 116, 7, 147, 117],
	[21, 73, 45, 7, 74, 46],
	[1, 53, 23, 37, 54, 24],
	[19, 45, 15, 26, 46, 16],

	// 30
	[5, 145, 115, 10, 146, 116],
	[19, 75, 47, 10, 76, 48],
	[15, 54, 24, 25, 55, 25],
	[23, 45, 15, 25, 46, 16],

	// 31
	[13, 145, 115, 3, 146, 116],
	[2, 74, 46, 29, 75, 47],
	[42, 54, 24, 1, 55, 25],
	[23, 45, 15, 28, 46, 16],

	// 32
	[17, 145, 115],
	[10, 74, 46, 23, 75, 47],
	[10, 54, 24, 35, 55, 25],
	[19, 45, 15, 35, 46, 16],

	// 33
	[17, 145, 115, 1, 146, 116],
	[14, 74, 46, 21, 75, 47],
	[29, 54, 24, 19, 55, 25],
	[11, 45, 15, 46, 46, 16],

	// 34
	[13, 145, 115, 6, 146, 116],
	[14, 74, 46, 23, 75, 47],
	[44, 54, 24, 7, 55, 25],
	[59, 46, 16, 1, 47, 17],

	// 35
	[12, 151, 121, 7, 152, 122],
	[12, 75, 47, 26, 76, 48],
	[39, 54, 24, 14, 55, 25],
	[22, 45, 15, 41, 46, 16],

	// 36
	[6, 151, 121, 14, 152, 122],
	[6, 75, 47, 34, 76, 48],
	[46, 54, 24, 10, 55, 25],
	[2, 45, 15, 64, 46, 16],

	// 37
	[17, 152, 122, 4, 153, 123],
	[29, 74, 46, 14, 75, 47],
	[49, 54, 24, 10, 55, 25],
	[24, 45, 15, 46, 46, 16],

	// 38
	[4, 152, 122, 18, 153, 123],
	[13, 74, 46, 32, 75, 47],
	[48, 54, 24, 14, 55, 25],
	[42, 45, 15, 32, 46, 16],

	// 39
	[20, 147, 117, 4, 148, 118],
	[40, 75, 47, 7, 76, 48],
	[43, 54, 24, 22, 55, 25],
	[10, 45, 15, 67, 46, 16],

	// 40
	[19, 148, 118, 6, 149, 119],
	[18, 75, 47, 31, 76, 48],
	[34, 54, 24, 34, 55, 25],
	[20, 45, 15, 61, 46, 16]
];

QRRSBlock.getRSBlocks = function(typeNumber, errorCorrectLevel) {
	
	var rsBlock = QRRSBlock.getRsBlockTable(typeNumber, errorCorrectLevel);
	
	if (rsBlock === undefined) {
		throw new Error("bad rs block @ typeNumber:" + typeNumber + "/errorCorrectLevel:" + errorCorrectLevel);
	}

	var length = rsBlock.length / 3;
	
	var list = [];
	
	for (var i = 0; i < length; i++) {

		var count = rsBlock[i * 3 + 0];
		var totalCount = rsBlock[i * 3 + 1];
		var dataCount  = rsBlock[i * 3 + 2];

		for (var j = 0; j < count; j++) {
			list.push(new QRRSBlock(totalCount, dataCount) );	
		}
	}
	
	return list;
};

QRRSBlock.getRsBlockTable = function(typeNumber, errorCorrectLevel) {

	switch(errorCorrectLevel) {
	case QRErrorCorrectLevel.L :
		return QRRSBlock.RS_BLOCK_TABLE[(typeNumber - 1) * 4 + 0];
	case QRErrorCorrectLevel.M :
		return QRRSBlock.RS_BLOCK_TABLE[(typeNumber - 1) * 4 + 1];
	case QRErrorCorrectLevel.Q :
		return QRRSBlock.RS_BLOCK_TABLE[(typeNumber - 1) * 4 + 2];
	case QRErrorCorrectLevel.H :
		return QRRSBlock.RS_BLOCK_TABLE[(typeNumber - 1) * 4 + 3];
	default :
		return undefined;
	}
};

module.exports = QRRSBlock;

},
"QRUtil":function(module,exports,require){
var QRMode = require('./QRMode');
var QRPolynomial = require('./QRPolynomial');
var QRMath = require('./QRMath');
var QRMaskPattern = require('./QRMaskPattern');

var QRUtil = {

    PATTERN_POSITION_TABLE : [
        [],
        [6, 18],
        [6, 22],
        [6, 26],
        [6, 30],
        [6, 34],
        [6, 22, 38],
        [6, 24, 42],
        [6, 26, 46],
        [6, 28, 50],
        [6, 30, 54],        
        [6, 32, 58],
        [6, 34, 62],
        [6, 26, 46, 66],
        [6, 26, 48, 70],
        [6, 26, 50, 74],
        [6, 30, 54, 78],
        [6, 30, 56, 82],
        [6, 30, 58, 86],
        [6, 34, 62, 90],
        [6, 28, 50, 72, 94],
        [6, 26, 50, 74, 98],
        [6, 30, 54, 78, 102],
        [6, 28, 54, 80, 106],
        [6, 32, 58, 84, 110],
        [6, 30, 58, 86, 114],
        [6, 34, 62, 90, 118],
        [6, 26, 50, 74, 98, 122],
        [6, 30, 54, 78, 102, 126],
        [6, 26, 52, 78, 104, 130],
        [6, 30, 56, 82, 108, 134],
        [6, 34, 60, 86, 112, 138],
        [6, 30, 58, 86, 114, 142],
        [6, 34, 62, 90, 118, 146],
        [6, 30, 54, 78, 102, 126, 150],
        [6, 24, 50, 76, 102, 128, 154],
        [6, 28, 54, 80, 106, 132, 158],
        [6, 32, 58, 84, 110, 136, 162],
        [6, 26, 54, 82, 110, 138, 166],
        [6, 30, 58, 86, 114, 142, 170]
    ],

    G15 : (1 << 10) | (1 << 8) | (1 << 5) | (1 << 4) | (1 << 2) | (1 << 1) | (1 << 0),
    G18 : (1 << 12) | (1 << 11) | (1 << 10) | (1 << 9) | (1 << 8) | (1 << 5) | (1 << 2) | (1 << 0),
    G15_MASK : (1 << 14) | (1 << 12) | (1 << 10)    | (1 << 4) | (1 << 1),

    getBCHTypeInfo : function(data) {
        var d = data << 10;
        while (QRUtil.getBCHDigit(d) - QRUtil.getBCHDigit(QRUtil.G15) >= 0) {
            d ^= (QRUtil.G15 << (QRUtil.getBCHDigit(d) - QRUtil.getBCHDigit(QRUtil.G15) ) );    
        }
        return ( (data << 10) | d) ^ QRUtil.G15_MASK;
    },

    getBCHTypeNumber : function(data) {
        var d = data << 12;
        while (QRUtil.getBCHDigit(d) - QRUtil.getBCHDigit(QRUtil.G18) >= 0) {
            d ^= (QRUtil.G18 << (QRUtil.getBCHDigit(d) - QRUtil.getBCHDigit(QRUtil.G18) ) );    
        }
        return (data << 12) | d;
    },

    getBCHDigit : function(data) {

        var digit = 0;

        while (data !== 0) {
            digit++;
            data >>>= 1;
        }

        return digit;
    },

    getPatternPosition : function(typeNumber) {
        return QRUtil.PATTERN_POSITION_TABLE[typeNumber - 1];
    },

    getMask : function(maskPattern, i, j) {
        
        switch (maskPattern) {
            
        case QRMaskPattern.PATTERN000 : return (i + j) % 2 === 0;
        case QRMaskPattern.PATTERN001 : return i % 2 === 0;
        case QRMaskPattern.PATTERN010 : return j % 3 === 0;
        case QRMaskPattern.PATTERN011 : return (i + j) % 3 === 0;
        case QRMaskPattern.PATTERN100 : return (Math.floor(i / 2) + Math.floor(j / 3) ) % 2 === 0;
        case QRMaskPattern.PATTERN101 : return (i * j) % 2 + (i * j) % 3 === 0;
        case QRMaskPattern.PATTERN110 : return ( (i * j) % 2 + (i * j) % 3) % 2 === 0;
        case QRMaskPattern.PATTERN111 : return ( (i * j) % 3 + (i + j) % 2) % 2 === 0;

        default :
            throw new Error("bad maskPattern:" + maskPattern);
        }
    },

    getErrorCorrectPolynomial : function(errorCorrectLength) {

        var a = new QRPolynomial([1], 0);

        for (var i = 0; i < errorCorrectLength; i++) {
            a = a.multiply(new QRPolynomial([1, QRMath.gexp(i)], 0) );
        }

        return a;
    },

    getLengthInBits : function(mode, type) {

        if (1 <= type && type < 10) {

            // 1 - 9

            switch(mode) {
            case QRMode.MODE_NUMBER     : return 10;
            case QRMode.MODE_ALPHA_NUM  : return 9;
            case QRMode.MODE_8BIT_BYTE  : return 8;
            case QRMode.MODE_KANJI      : return 8;
            default :
                throw new Error("mode:" + mode);
            }

        } else if (type < 27) {

            // 10 - 26

            switch(mode) {
            case QRMode.MODE_NUMBER     : return 12;
            case QRMode.MODE_ALPHA_NUM  : return 11;
            case QRMode.MODE_8BIT_BYTE  : return 16;
            case QRMode.MODE_KANJI      : return 10;
            default :
                throw new Error("mode:" + mode);
            }

        } else if (type < 41) {

            // 27 - 40

            switch(mode) {
            case QRMode.MODE_NUMBER     : return 14;
            case QRMode.MODE_ALPHA_NUM  : return 13;
            case QRMode.MODE_8BIT_BYTE  : return 16;
            case QRMode.MODE_KANJI      : return 12;
            default :
                throw new Error("mode:" + mode);
            }

        } else {
            throw new Error("type:" + type);
        }
    },

    getLostPoint : function(qrCode) {
        
        var moduleCount = qrCode.getModuleCount();
        var lostPoint = 0;
        var row = 0; 
        var col = 0;

        
        // LEVEL1
        
        for (row = 0; row < moduleCount; row++) {

            for (col = 0; col < moduleCount; col++) {

                var sameCount = 0;
                var dark = qrCode.isDark(row, col);

                for (var r = -1; r <= 1; r++) {

                    if (row + r < 0 || moduleCount <= row + r) {
                        continue;
                    }

                    for (var c = -1; c <= 1; c++) {

                        if (col + c < 0 || moduleCount <= col + c) {
                            continue;
                        }

                        if (r === 0 && c === 0) {
                            continue;
                        }

                        if (dark === qrCode.isDark(row + r, col + c) ) {
                            sameCount++;
                        }
                    }
                }

                if (sameCount > 5) {
                    lostPoint += (3 + sameCount - 5);
                }
            }
        }

        // LEVEL2

        for (row = 0; row < moduleCount - 1; row++) {
            for (col = 0; col < moduleCount - 1; col++) {
                var count = 0;
                if (qrCode.isDark(row,     col    ) ) count++;
                if (qrCode.isDark(row + 1, col    ) ) count++;
                if (qrCode.isDark(row,     col + 1) ) count++;
                if (qrCode.isDark(row + 1, col + 1) ) count++;
                if (count === 0 || count === 4) {
                    lostPoint += 3;
                }
            }
        }

        // LEVEL3

        for (row = 0; row < moduleCount; row++) {
            for (col = 0; col < moduleCount - 6; col++) {
                if (qrCode.isDark(row, col) && 
                        !qrCode.isDark(row, col + 1) && 
                         qrCode.isDark(row, col + 2) && 
                         qrCode.isDark(row, col + 3) && 
                         qrCode.isDark(row, col + 4) && 
                        !qrCode.isDark(row, col + 5) && 
                         qrCode.isDark(row, col + 6) ) {
                    lostPoint += 40;
                }
            }
        }

        for (col = 0; col < moduleCount; col++) {
            for (row = 0; row < moduleCount - 6; row++) {
                if (qrCode.isDark(row, col) &&
                        !qrCode.isDark(row + 1, col) &&
                         qrCode.isDark(row + 2, col) &&
                         qrCode.isDark(row + 3, col) &&
                         qrCode.isDark(row + 4, col) &&
                        !qrCode.isDark(row + 5, col) &&
                         qrCode.isDark(row + 6, col) ) {
                    lostPoint += 40;
                }
            }
        }

        // LEVEL4
        
        var darkCount = 0;

        for (col = 0; col < moduleCount; col++) {
            for (row = 0; row < moduleCount; row++) {
                if (qrCode.isDark(row, col) ) {
                    darkCount++;
                }
            }
        }
        
        var ratio = Math.abs(100 * darkCount / moduleCount / moduleCount - 50) / 5;
        lostPoint += ratio * 10;

        return lostPoint;       
    }

};

module.exports = QRUtil;

},
"index":function(module,exports,require){
//---------------------------------------------------------------------
// QRCode for JavaScript
//
// Copyright (c) 2009 Kazuhiko Arase
//
// URL: http://www.d-project.com/
//
// Licensed under the MIT license:
//   http://www.opensource.org/licenses/mit-license.php
//
// The word "QR Code" is registered trademark of 
// DENSO WAVE INCORPORATED
//   http://www.denso-wave.com/qrcode/faqpatent-e.html
//
//---------------------------------------------------------------------
// Modified to work in node for this project (and some refactoring)
//---------------------------------------------------------------------

var QR8bitByte = require('./QR8bitByte');
var QRUtil = require('./QRUtil');
var QRPolynomial = require('./QRPolynomial');
var QRRSBlock = require('./QRRSBlock');
var QRBitBuffer = require('./QRBitBuffer');

function QRCode(typeNumber, errorCorrectLevel) {
	this.typeNumber = typeNumber;
	this.errorCorrectLevel = errorCorrectLevel;
	this.modules = null;
	this.moduleCount = 0;
	this.dataCache = null;
	this.dataList = [];
}

QRCode.prototype = {
	
	addData : function(data) {
		var newData = new QR8bitByte(data);
		this.dataList.push(newData);
		this.dataCache = null;
	},
	
	isDark : function(row, col) {
		if (row < 0 || this.moduleCount <= row || col < 0 || this.moduleCount <= col) {
			throw new Error(row + "," + col);
		}
		return this.modules[row][col];
	},

	getModuleCount : function() {
		return this.moduleCount;
	},
	
	make : function() {
		// Calculate automatically typeNumber if provided is < 1
		if (this.typeNumber < 1 ){
			var typeNumber = 1;
			for (typeNumber = 1; typeNumber < 40; typeNumber++) {
				var rsBlocks = QRRSBlock.getRSBlocks(typeNumber, this.errorCorrectLevel);

				var buffer = new QRBitBuffer();
				var totalDataCount = 0;
				for (var i = 0; i < rsBlocks.length; i++) {
					totalDataCount += rsBlocks[i].dataCount;
				}

				for (var x = 0; x < this.dataList.length; x++) {
					var data = this.dataList[x];
					buffer.put(data.mode, 4);
					buffer.put(data.getLength(), QRUtil.getLengthInBits(data.mode, typeNumber) );
					data.write(buffer);
				}
				if (buffer.getLengthInBits() <= totalDataCount * 8)
					break;
			}
			this.typeNumber = typeNumber;
		}
		this.makeImpl(false, this.getBestMaskPattern() );
	},
	
	makeImpl : function(test, maskPattern) {
		
		this.moduleCount = this.typeNumber * 4 + 17;
		this.modules = new Array(this.moduleCount);
		
		for (var row = 0; row < this.moduleCount; row++) {
			
			this.modules[row] = new Array(this.moduleCount);
			
			for (var col = 0; col < this.moduleCount; col++) {
				this.modules[row][col] = null;//(col + row) % 3;
			}
		}
	
		this.setupPositionProbePattern(0, 0);
		this.setupPositionProbePattern(this.moduleCount - 7, 0);
		this.setupPositionProbePattern(0, this.moduleCount - 7);
		this.setupPositionAdjustPattern();
		this.setupTimingPattern();
		this.setupTypeInfo(test, maskPattern);
		
		if (this.typeNumber >= 7) {
			this.setupTypeNumber(test);
		}
	
		if (this.dataCache === null) {
			this.dataCache = QRCode.createData(this.typeNumber, this.errorCorrectLevel, this.dataList);
		}
	
		this.mapData(this.dataCache, maskPattern);
	},

	setupPositionProbePattern : function(row, col)  {
		
		for (var r = -1; r <= 7; r++) {
			
			if (row + r <= -1 || this.moduleCount <= row + r) continue;
			
			for (var c = -1; c <= 7; c++) {
				
				if (col + c <= -1 || this.moduleCount <= col + c) continue;
				
				if ( (0 <= r && r <= 6 && (c === 0 || c === 6) ) || 
                     (0 <= c && c <= 6 && (r === 0 || r === 6) ) || 
                     (2 <= r && r <= 4 && 2 <= c && c <= 4) ) {
					this.modules[row + r][col + c] = true;
				} else {
					this.modules[row + r][col + c] = false;
				}
			}		
		}		
	},
	
	getBestMaskPattern : function() {
	
		var minLostPoint = 0;
		var pattern = 0;
	
		for (var i = 0; i < 8; i++) {
			
			this.makeImpl(true, i);
	
			var lostPoint = QRUtil.getLostPoint(this);
	
			if (i === 0 || minLostPoint >  lostPoint) {
				minLostPoint = lostPoint;
				pattern = i;
			}
		}
	
		return pattern;
	},
	
	createMovieClip : function(target_mc, instance_name, depth) {
	
		var qr_mc = target_mc.createEmptyMovieClip(instance_name, depth);
		var cs = 1;
	
		this.make();

		for (var row = 0; row < this.modules.length; row++) {
			
			var y = row * cs;
			
			for (var col = 0; col < this.modules[row].length; col++) {
	
				var x = col * cs;
				var dark = this.modules[row][col];
			
				if (dark) {
					qr_mc.beginFill(0, 100);
					qr_mc.moveTo(x, y);
					qr_mc.lineTo(x + cs, y);
					qr_mc.lineTo(x + cs, y + cs);
					qr_mc.lineTo(x, y + cs);
					qr_mc.endFill();
				}
			}
		}
		
		return qr_mc;
	},

	setupTimingPattern : function() {
		
		for (var r = 8; r < this.moduleCount - 8; r++) {
			if (this.modules[r][6] !== null) {
				continue;
			}
			this.modules[r][6] = (r % 2 === 0);
		}
	
		for (var c = 8; c < this.moduleCount - 8; c++) {
			if (this.modules[6][c] !== null) {
				continue;
			}
			this.modules[6][c] = (c % 2 === 0);
		}
	},
	
	setupPositionAdjustPattern : function() {
	
		var pos = QRUtil.getPatternPosition(this.typeNumber);
		
		for (var i = 0; i < pos.length; i++) {
		
			for (var j = 0; j < pos.length; j++) {
			
				var row = pos[i];
				var col = pos[j];
				
				if (this.modules[row][col] !== null) {
					continue;
				}
				
				for (var r = -2; r <= 2; r++) {
				
					for (var c = -2; c <= 2; c++) {
					
						if (Math.abs(r) === 2 || 
                            Math.abs(c) === 2 ||
                            (r === 0 && c === 0) ) {
							this.modules[row + r][col + c] = true;
						} else {
							this.modules[row + r][col + c] = false;
						}
					}
				}
			}
		}
	},
	
	setupTypeNumber : function(test) {
	
		var bits = QRUtil.getBCHTypeNumber(this.typeNumber);
        var mod;
	
		for (var i = 0; i < 18; i++) {
			mod = (!test && ( (bits >> i) & 1) === 1);
			this.modules[Math.floor(i / 3)][i % 3 + this.moduleCount - 8 - 3] = mod;
		}
	
		for (var x = 0; x < 18; x++) {
			mod = (!test && ( (bits >> x) & 1) === 1);
			this.modules[x % 3 + this.moduleCount - 8 - 3][Math.floor(x / 3)] = mod;
		}
	},
	
	setupTypeInfo : function(test, maskPattern) {
	
		var data = (this.errorCorrectLevel << 3) | maskPattern;
		var bits = QRUtil.getBCHTypeInfo(data);
        var mod;
	
		// vertical		
		for (var v = 0; v < 15; v++) {
	
			mod = (!test && ( (bits >> v) & 1) === 1);
	
			if (v < 6) {
				this.modules[v][8] = mod;
			} else if (v < 8) {
				this.modules[v + 1][8] = mod;
			} else {
				this.modules[this.moduleCount - 15 + v][8] = mod;
			}
		}
	
		// horizontal
		for (var h = 0; h < 15; h++) {
	
			mod = (!test && ( (bits >> h) & 1) === 1);
			
			if (h < 8) {
				this.modules[8][this.moduleCount - h - 1] = mod;
			} else if (h < 9) {
				this.modules[8][15 - h - 1 + 1] = mod;
			} else {
				this.modules[8][15 - h - 1] = mod;
			}
		}
	
		// fixed module
		this.modules[this.moduleCount - 8][8] = (!test);
	
	},
	
	mapData : function(data, maskPattern) {
		
		var inc = -1;
		var row = this.moduleCount - 1;
		var bitIndex = 7;
		var byteIndex = 0;
		
		for (var col = this.moduleCount - 1; col > 0; col -= 2) {
	
			if (col === 6) col--;
	
			while (true) {
	
				for (var c = 0; c < 2; c++) {
					
					if (this.modules[row][col - c] === null) {
						
						var dark = false;
	
						if (byteIndex < data.length) {
							dark = ( ( (data[byteIndex] >>> bitIndex) & 1) === 1);
						}
	
						var mask = QRUtil.getMask(maskPattern, row, col - c);
	
						if (mask) {
							dark = !dark;
						}
						
						this.modules[row][col - c] = dark;
						bitIndex--;
	
						if (bitIndex === -1) {
							byteIndex++;
							bitIndex = 7;
						}
					}
				}
								
				row += inc;
	
				if (row < 0 || this.moduleCount <= row) {
					row -= inc;
					inc = -inc;
					break;
				}
			}
		}
		
	}

};

QRCode.PAD0 = 0xEC;
QRCode.PAD1 = 0x11;

QRCode.createData = function(typeNumber, errorCorrectLevel, dataList) {
	
	var rsBlocks = QRRSBlock.getRSBlocks(typeNumber, errorCorrectLevel);
	
	var buffer = new QRBitBuffer();
	
	for (var i = 0; i < dataList.length; i++) {
		var data = dataList[i];
		buffer.put(data.mode, 4);
		buffer.put(data.getLength(), QRUtil.getLengthInBits(data.mode, typeNumber) );
		data.write(buffer);
	}

	// calc num max data.
	var totalDataCount = 0;
	for (var x = 0; x < rsBlocks.length; x++) {
		totalDataCount += rsBlocks[x].dataCount;
	}

	if (buffer.getLengthInBits() > totalDataCount * 8) {
		throw new Error("code length overflow. (" + 
            buffer.getLengthInBits() + 
            ">" +  
            totalDataCount * 8 + 
            ")");
	}

	// end code
	if (buffer.getLengthInBits() + 4 <= totalDataCount * 8) {
		buffer.put(0, 4);
	}

	// padding
	while (buffer.getLengthInBits() % 8 !== 0) {
		buffer.putBit(false);
	}

	// padding
	while (true) {
		
		if (buffer.getLengthInBits() >= totalDataCount * 8) {
			break;
		}
		buffer.put(QRCode.PAD0, 8);
		
		if (buffer.getLengthInBits() >= totalDataCount * 8) {
			break;
		}
		buffer.put(QRCode.PAD1, 8);
	}

	return QRCode.createBytes(buffer, rsBlocks);
};

QRCode.createBytes = function(buffer, rsBlocks) {

	var offset = 0;
	
	var maxDcCount = 0;
	var maxEcCount = 0;
	
	var dcdata = new Array(rsBlocks.length);
	var ecdata = new Array(rsBlocks.length);
	
	for (var r = 0; r < rsBlocks.length; r++) {

		var dcCount = rsBlocks[r].dataCount;
		var ecCount = rsBlocks[r].totalCount - dcCount;

		maxDcCount = Math.max(maxDcCount, dcCount);
		maxEcCount = Math.max(maxEcCount, ecCount);
		
		dcdata[r] = new Array(dcCount);
		
		for (var i = 0; i < dcdata[r].length; i++) {
			dcdata[r][i] = 0xff & buffer.buffer[i + offset];
		}
		offset += dcCount;
		
		var rsPoly = QRUtil.getErrorCorrectPolynomial(ecCount);
		var rawPoly = new QRPolynomial(dcdata[r], rsPoly.getLength() - 1);

		var modPoly = rawPoly.mod(rsPoly);
		ecdata[r] = new Array(rsPoly.getLength() - 1);
		for (var x = 0; x < ecdata[r].length; x++) {
            var modIndex = x + modPoly.getLength() - ecdata[r].length;
			ecdata[r][x] = (modIndex >= 0)? modPoly.get(modIndex) : 0;
		}

	}
	
	var totalCodeCount = 0;
	for (var y = 0; y < rsBlocks.length; y++) {
		totalCodeCount += rsBlocks[y].totalCount;
	}

	var data = new Array(totalCodeCount);
	var index = 0;

	for (var z = 0; z < maxDcCount; z++) {
		for (var s = 0; s < rsBlocks.length; s++) {
			if (z < dcdata[s].length) {
				data[index++] = dcdata[s][z];
			}
		}
	}

	for (var xx = 0; xx < maxEcCount; xx++) {
		for (var t = 0; t < rsBlocks.length; t++) {
			if (xx < ecdata[t].length) {
				data[index++] = ecdata[t][xx];
			}
		}
	}

	return data;

};

module.exports = QRCode;

}
};const qrCache={};function qrRequire(n){n=n.replace(/^\.\//,'');if(!qrCache[n]){let m={exports:{}};qrModules[n](m,m.exports,qrRequire);qrCache[n]=m.exports;}return qrCache[n];}
let fullLoaded=false;
const asClock=n=>n<0?'':String(Math.floor(n/60)).padStart(2,'0')+':'+String(n%60).padStart(2,'0');
const asMin=s=>s?Number(s.slice(0,2))*60+Number(s.slice(3,5)):-1;
async function fullLoad(force=false){await act(async()=>{const x=await api('/api/full/info');$('#healthScore').textContent=x.health<0?'N/A':x.health+'/100';if(fullLoaded&&!force)return;fullLoaded=true;$('#fullIp').value=x.apIp;$('#fullMask').value=x.apMask;$('#fullDns1').value=x.dns1;$('#fullDns2').value=x.dns2;$('#hsFrom').value=asClock(x.hsFrom);$('#hsTo').value=asClock(x.hsTo);$('#tgChat').value=x.tgChat;$('#tgOn').checked=!!x.tgOn})}
$('#fullRefresh').onclick=()=>fullLoad(true);
$('#pingGo').onclick=()=>act(async()=>{const b=$('#pingGo');b.disabled=true;try{await post('/api/full/ping',{host:$('#pingHost').value});for(let i=0;i<30;i++){await sleep(1000);const x=await api('/api/full/ping');$('#pingOut').textContent=`Replies: ${x.received}/${x.sent} | Loss: ${x.loss}% | Avg: ${x.avg<0?'N/A':x.avg+' ms'}`;if(!x.busy)return;}toast('Ping still running; retry later')}finally{b.disabled=false}});
$('#httpGo').onclick=()=>act(async()=>{const x=await post('/api/full/http',{url:$('#httpUrl').value});$('#httpOut').textContent=`HTTP result: ${x.status}, ${x.ms} ms`});
$('#speedGo').onclick=()=>act(async()=>{const b=$('#speedGo');b.disabled=true;try{const x=await post('/api/full/speed',{url:$('#speedUrl').value});$('#speedOut').textContent=`${x.kbps} kbps • ${kb(x.bytes)} in ${x.ms} ms`}finally{b.disabled=false}});
$('#fullNetSave').onclick=()=>act(async()=>{if(!confirm('Change IP and restart? Reconnect using the new IP.'))return;await post('/api/full/network',{ip:$('#fullIp').value,mask:$('#fullMask').value,dns1:$('#fullDns1').value,dns2:$('#fullDns2').value});toast('Saved; reconnect after restart')});
async function saveSchedule(clear){await post('/api/full/schedule',{from:clear?-1:asMin($('#hsFrom').value),to:clear?-1:asMin($('#hsTo').value)});toast('Saved');fullLoad(true)}
$('#hsSave').onclick=()=>act(()=>saveSchedule(false));$('#hsClear').onclick=()=>act(()=>saveSchedule(true));
$('#tgSave').onclick=()=>act(async()=>{await post('/api/full/telegram',{token:$('#tgToken').value,chat:$('#tgChat').value,on:$('#tgOn').checked?1:0});$('#tgToken').value='';toast('Saved. Check log for delivery.');fullLoad(true)});
$('#restoreGo').onclick=()=>act(async()=>{const f=$('#restoreFile').files[0];if(!f||f.size>6000)return toast('Select a backup under 6 KB');if(!confirm('Restore safe settings and restart?'))return;await post('/api/full/restore',{data:await f.text()});waitBack()});
async function getAudit(old){const r=await fetch('/api/full/audit'+(old?'?old=1':''));if(!r.ok)throw Error('History unavailable');$('#auditOut').textContent=await r.text()}
$('#auditGo').onclick=()=>act(()=>getAudit(false));$('#auditOld').onclick=()=>act(()=>getAudit(true));
const qEscape=s=>s.replace(/[\\;,:"]/g,'\\$&');
$('#qrGo').onclick=()=>act(async()=>{const x=await post('/api/full/qr');const raw=`WIFI:T:WPA;S:${qEscape(x.ssid)};P:${qEscape(x.pass)};;`;const bytes=new TextEncoder().encode(raw);const QR=qrRequire('index');const q=new QR(-1,1);q.addData(Array.from(bytes,c=>String.fromCharCode(c)).join(''));q.make();const n=q.getModuleCount(),c=document.createElement('canvas');c.width=c.height=(n+8)*5;c.style.maxWidth='100%';const g=c.getContext('2d');g.fillStyle='#fff';g.fillRect(0,0,c.width,c.height);g.fillStyle='#000';for(let y=0;y<n;y++)for(let x=0;x<n;x++)if(q.isDark(y,x))g.fillRect((x+4)*5,(y+4)*5,5,5);$('#qrOut').replaceChildren(c)});
$('#qrHide').onclick=()=>$('#qrOut').replaceChildren();
const bnTabs=['ওভারভিউ','স্ক্যানার','চ্যানেল','সিগন্যাল','নেটওয়ার্ক','ডিভাইস','সিস্টেম','ফাইল','সেটিংস','প্রো টুলস','আরও টুলস'];
const bnStatic={'Operating mode':'অপারেটিং মোড','Hotspot':'হটস্পট','Router link':'রাউটার সংযোগ','At a glance':'এক নজরে','Scan networks':'নেটওয়ার্ক স্ক্যান','Scan again':'আবার স্ক্যান','Network monitor':'নেটওয়ার্ক মনিটর','Signal history':'সিগন্যাল ইতিহাস','Internet connectivity':'ইন্টারনেট সংযোগ','Devices on the hotspot':'সংযুক্ত ডিভাইস','Stored files':'সংরক্ষিত ফাইল','Upload':'আপলোড','Upload file':'ফাইল আপলোড','Appearance':'থিম','Firmware update':'ফার্মওয়্যার আপডেট','Restart and reset':'রিস্টার্ট ও রিসেট','Restart':'রিস্টার্ট','Factory reset':'ফ্যাক্টরি রিসেট','Save and restart':'সেভ ও রিস্টার্ট','Wi-Fi History':'ওয়াইফাই ইতিহাস','Advanced settings':'উন্নত সেটিংস','Router profiles':'রাউটার প্রোফাইল','Diagnostics':'ডায়াগনস্টিকস','System event log':'সিস্টেম লগ','Settings backup':'সেটিংস ব্যাকআপ','Save':'সেভ','Refresh':'রিফ্রেশ','Theme':'থিম','Join your router':'রাউটারে সংযোগ','Network name':'নেটওয়ার্ক নাম','Password':'পাসওয়ার্ড','Save and connect':'সেভ ও সংযোগ','Forget':'ভুলে যান','Hotspot name and password':'হটস্পট নাম ও পাসওয়ার্ড','Install firmware':'ফার্মওয়্যার ইনস্টল','Traffic • ট্রাফিক':'ট্রাফিক','Own hotspot device policies':'ডিভাইস নিয়ন্ত্রণ','Outbound IPv4 firewall':'IPv4 ফায়ারওয়াল','About this meter':'মিটার সম্পর্কে'};
let lang='en';try{lang=localStorage.getItem('lang')||'en'}catch(e){}
function setLang(){document.documentElement.lang=lang;document.querySelectorAll('h2,button,label,a.btn').forEach(el=>{if(el.children.length)return;const en=el.dataset.en||el.textContent.trim(),bn=el.dataset.bn||bnStatic[en];if(bn){el.dataset.en=en;el.textContent=lang==='bn'?bn:en}});document.querySelectorAll('#tabs button').forEach((el,i)=>el.textContent=lang==='bn'?bnTabs[i]:TABS[i][1]);$('#langBtn').textContent=lang==='bn'?'EN':'বাংলা';try{localStorage.setItem('lang',lang)}catch(e){}}
$('#langBtn').onclick=()=>{lang=lang==='bn'?'en':'bn';setLang()};

setLang();go(TABS.some(t=>t[0]==location.hash.slice(1))?location.hash.slice(1):'home');tick();
</script></body></html>)HTML";
