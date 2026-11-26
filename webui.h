// Offline dashboard: one self-contained page, no external fonts/scripts/images.
// Stored in flash (PROGMEM) so a single .bin at 0x0 contains everything.
#pragma once
#include <pgmspace.h>

static const char WELCOME_HTML[] PROGMEM = R"HTML(<!doctype html><html lang="en"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover"><title>Welcome</title>
<style>body{margin:0;min-height:100vh;display:grid;place-items:center;background:#0f1a22;color:#e8eef2;font:17px/1.5 system-ui,-apple-system,Segoe UI,Roboto,sans-serif;padding:24px}
main{max-width:420px}h1{font-size:28px;margin:0 0 8px}p{color:#8ea3b3}a{display:inline-block;margin:8px 8px 0 0;padding:13px 20px;border-radius:12px;background:#ffb454;color:#1a1200;text-decoration:none;font-weight:600}
a.s{background:#26394a;color:#e8eef2}</style></head><body><main><h1>Welcome to ESP-Toolkit</h1>
<p>You are connected to a local Wi-Fi toolkit. Nothing here needs internet access.</p>
<a href="/accept">Continue</a><a class="s" href="/">Open dashboard</a></main></body></html>)HTML";

static const char INDEX_HTML[] PROGMEM = R"HTML(<!doctype html>
<html lang="en" data-theme="dark"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="color-scheme" content="dark light"><title>ESP-Toolkit</title>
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
</style></head><body>
<header><h1>ESP-Toolkit</h1><span class="badge" id="badge">connecting</span><button id="themeBtn" aria-label="Switch dark or light mode">Theme</button></header>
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
<p class="note">Admin actions ask for a login: user admin, password is the hotspot password. If your router is joined, the hotspot follows the router's channel.</p></div>
<div class="card"><h2>Appearance</h2><button id="theme2">Switch dark or light</button></div>
<div class="card"><h2>Firmware update</h2><input type="file" id="otaF" accept=".bin"><button class="p" id="otaGo">Install firmware</button><progress id="otaP" value="0" max="100" style="display:none"></progress><p class="note" id="otaMsg">Choose a .bin built for this board. The device restarts when done.</p></div>
<div class="card"><h2>Restart and reset</h2><button id="rst">Restart</button>
<label style="display:flex;gap:10px;align-items:center;margin-top:12px"><input type="checkbox" id="wipe" style="width:auto;min-height:auto;margin:0"> Also erase stored files</label>
<button class="d" id="fct" style="margin-top:8px">Factory reset</button>
<p class="note">Factory reset restores the default hotspot (ESP-Toolkit) and Toolkit mode and forgets your router.</p></div>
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
const TABS=[['home','Overview'],['scan','Scanner'],['chan','Channels'],['sig','Signal'],['net','Network'],['cli','Devices'],['sys','System'],['files','Files'],['set','Settings']];
let S={},NETS=[],tab='home',trk=null,sigBuf=[],maxHeap=0,lastNet=0,pre=false,NET={};
function toast(m){const t=$('#toast');t.textContent=m;t.style.display='block';clearTimeout(t._t);t._t=setTimeout(()=>t.style.display='none',3500)}
async function api(p,o){const r=await fetch(p,o);let j=null;try{j=await r.json()}catch(e){}
 if(!r.ok)throw new Error((j&&j.err)||(r.status==401?'Login needed: user admin, password is the hotspot password':'Request failed ('+r.status+')'));return j}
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
 if(t=='files')loadFiles();if(t=='cli')loadClients();if(t=='net'||t=='sig')loadNet();if(t=='scan'&&!NETS.length)scan();if(t=='chan')renderChan();redraw()}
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
 try{await api('/api/scan/start');for(let i=0;i<20;i++){await sleep(900);const r=await api('/api/scan');if(!r.busy){NETS=r.nets||[];break}}}catch(e){toast(e.message)}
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
async function trackLoop(){if(!trk)return;try{await api('/api/scan/start');for(let i=0;i<20&&trk;i++){await sleep(900);const r=await api('/api/scan');if(!r.busy){const n=(r.nets||[]).find(x=>x.b==trk.b);trk.r=n?n.r:null;pushSig();if(tab=='sig')renderSig();break}}}catch(e){toast(e.message)}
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

/* main loop */
async function tick(){try{S=await api('/api/status');renderStatus();pushSig();if(tab=='sig')renderSig();
 if((tab=='net'||tab=='sig')&&Date.now()-lastNet>4500)loadNet();if(tab=='cli')loadClients()}
 catch(e){$('#badge').textContent='offline';$('#badge').className='badge bad'}
 setTimeout(tick,tab=='sig'?1500:2500)}
addEventListener('resize',redraw);
go(TABS.some(t=>t[0]==location.hash.slice(1))?location.hash.slice(1):'home');tick();
</script></body></html>)HTML";
