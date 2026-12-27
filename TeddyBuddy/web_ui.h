#pragma once
// =====================================================================
//  TeddyBuddy – Web-Oberfläche (komplett offline, keine externen Dateien)
// =====================================================================

// ---------------------------------------------------------------------
//  Gemeinsames CSS
// ---------------------------------------------------------------------
#define TB_CSS R"CSS(
:root{--bg:#f7f2ea;--card:#fff;--card2:#f2ece3;--line:#e8e0d4;--text:#3b3447;--mut:#8c849a;--acc:#5ccbb9;--acc-d:#43b3a1;--acc-t:#0f3a33;--lav:#b9a6e6;--lav-l:#efe9fb;--warn:#e0604f;--r:22px;--sh:0 1px 0 rgba(80,60,40,.05),0 10px 28px -12px rgba(80,60,110,.22)}
@media(prefers-color-scheme:dark){:root{--bg:#1c1926;--card:#272235;--card2:#312b42;--line:#3b3452;--text:#f2eef8;--mut:#a69fb8;--acc:#7fdccc;--acc-d:#63c4b3;--acc-t:#0f3a33;--lav:#a991e6;--lav-l:#352d4d;--sh:0 10px 30px -14px rgba(0,0,0,.6)}}
*{box-sizing:border-box}html{-webkit-text-size-adjust:100%}
body{margin:0;background:var(--bg);color:var(--text);font:15px/1.5 ui-rounded,"SF Pro Rounded","Nunito","Quicksand","Segoe UI Variable Text","Segoe UI",system-ui,sans-serif}
body:before{content:"";position:fixed;inset:0 0 auto 0;height:220px;z-index:-1;background:radial-gradient(120% 140% at 15% -20%,rgba(92,203,185,.30),transparent 60%),radial-gradient(90% 120% at 95% -30%,rgba(185,166,230,.35),transparent 60%)}
header{max-width:1040px;margin:0 auto;padding:22px 18px 14px;display:flex;align-items:center;gap:14px}
.logo{width:56px;height:52px;flex:none;filter:drop-shadow(0 6px 10px rgba(80,60,110,.18))}.logo svg{width:100%;height:100%;display:block}
.logo .eye{transform-box:fill-box;transform-origin:center;animation:bl 5s infinite}
@keyframes bl{0%,93%,100%{transform:scaleY(1)}96%{transform:scaleY(.1)}}
h1{font-size:23px;margin:0;font-weight:800;letter-spacing:-.01em}.sub{color:var(--mut);font-size:13px;display:inline-flex;align-items:center;margin-top:4px;padding:3px 11px 3px 9px;border-radius:999px;background:var(--card);box-shadow:var(--sh)}
.dot{display:inline-block;width:8px;height:8px;border-radius:50%;background:#e0604f;margin-right:7px}.dot.on{background:var(--acc);box-shadow:0 0 0 3px rgba(92,203,185,.25)}
main{max-width:1040px;margin:0 auto;padding:8px 18px 40px;display:grid;gap:16px;grid-template-columns:repeat(auto-fit,minmax(300px,1fr))}
.card{background:var(--card);border:0;border-radius:var(--r);padding:20px;min-width:0;box-shadow:var(--sh)}
.wide{grid-column:1/-1}
h2{font-size:16px;margin:0 0 14px;color:var(--text);font-weight:800;display:flex;align-items:center;gap:9px}
h2:before{content:"";width:9px;height:9px;border-radius:3px;background:var(--lav);flex:none;transform:rotate(45deg)}
h3{font-size:14px;margin:18px 0 8px;color:var(--text);font-weight:800}
label{display:block;font-size:13px;color:var(--mut);margin:12px 0 6px;font-weight:600}
input,select,button,textarea{font:inherit;color:var(--text)}
input[type=text],input[type=password],input[type=number],input[type=time],input[type=date],select{width:100%;padding:10px 14px;background:var(--bg);border:2px solid var(--line);border-radius:14px;outline:none;transition:border-color .15s}
input:focus,select:focus,textarea:focus{border-color:var(--acc)}
input[type=time],input[type=date]{font:inherit;color:inherit;min-height:44px}
@media(prefers-color-scheme:dark){input[type=time],input[type=date]{color-scheme:dark}}
input[type=range]{width:100%;accent-color:var(--acc);height:26px}
.btn{display:inline-flex;align-items:center;justify-content:center;gap:7px;padding:10px 16px;border-radius:999px;border:0;background:var(--card2);cursor:pointer;font-weight:700;font-size:14px;white-space:nowrap;transition:transform .1s,background .15s,box-shadow .15s}
.btn:hover{background:var(--lav-l);box-shadow:inset 0 0 0 2px var(--lav)}.btn:active{transform:scale(.97)}
.btn.pri{background:var(--acc);color:var(--acc-t);box-shadow:0 6px 16px -8px rgba(67,179,161,.9)}.btn.pri:hover{background:var(--acc-d)}
.btn.bad{background:transparent;box-shadow:inset 0 0 0 2px var(--warn);color:var(--warn)}
.btn:disabled{opacity:.45;cursor:default;transform:none}
.grid{display:grid;gap:9px;grid-template-columns:repeat(auto-fill,minmax(104px,1fr))}
.row{display:grid;gap:12px;grid-template-columns:1fr 1fr}
.row3{display:grid;gap:12px;grid-template-columns:2fr 1fr 1fr}
.seg{display:grid;grid-template-columns:repeat(4,1fr);gap:7px;margin-top:8px}.btn.on{background:var(--lav-l);box-shadow:inset 0 0 0 2px var(--lav);color:var(--text)}
.flex{display:flex;gap:9px;flex-wrap:wrap;align-items:center}
.kv{display:grid;grid-template-columns:auto 1fr;gap:0 14px;font-size:14px}.kv b{color:var(--mut);font-weight:600;padding:7px 0;border-bottom:2px dotted var(--line)}
.kv span{text-align:right;overflow:hidden;text-overflow:ellipsis;white-space:nowrap;padding:7px 0;border-bottom:2px dotted var(--line);font-weight:600}
.tg{display:flex;align-items:center;justify-content:space-between;gap:12px;padding:10px 0;border-bottom:2px dotted var(--line);cursor:pointer}
.tg:last-child{border-bottom:0}.tg span{font-size:14.5px;font-weight:600}.tg small{display:block;color:var(--mut);font-size:12.5px;font-weight:500}
.tg input{appearance:none;-webkit-appearance:none;width:46px;height:28px;flex:none;border-radius:14px;background:var(--line);position:relative;cursor:pointer;transition:.2s}
.tg input:after{content:"";position:absolute;top:4px;left:4px;width:20px;height:20px;border-radius:50%;background:#fff;box-shadow:0 1px 3px rgba(0,0,0,.25);transition:.2s}
.tg input:checked{background:var(--acc)}.tg input:checked:after{left:22px}
.chip{display:inline-block;padding:7px 13px;margin:5px 6px 0 0;border:0;border-radius:999px;background:var(--lav-l);font-size:13px;font-weight:600;cursor:pointer;color:var(--text)}
.chip:hover{box-shadow:inset 0 0 0 2px var(--lav)}
.hint{color:var(--mut);font-size:12.5px;margin-top:7px}
pre{background:var(--bg);border:0;border-radius:14px;padding:12px;overflow:auto;font-size:12px;margin:6px 0 0;white-space:pre-wrap;word-break:break-all}
code{font-family:ui-monospace,"Cascadia Code",Consolas,monospace}
#toast{position:fixed;left:50%;bottom:22px;transform:translateX(-50%) translateY(90px);background:var(--text);color:var(--bg);border:0;padding:11px 18px;border-radius:999px;transition:.25s;font-size:14px;font-weight:700;z-index:30;box-shadow:var(--sh)}
#toast.show{transform:translateX(-50%) translateY(0)}#toast.err{background:var(--warn);color:#fff}
footer{text-align:center;color:var(--mut);font-size:12.5px;padding:6px 0 26px}
@media(max-width:520px){.row,.row3{grid-template-columns:1fr}header{padding:16px 14px 10px}h1{font-size:20px}.card{padding:16px}}
body:before{height:300px;-webkit-mask-image:linear-gradient(#000 40%,transparent);mask-image:linear-gradient(#000 40%,transparent)}
.seg .btn{padding:10px 4px}
#cyList{grid-template-columns:repeat(auto-fill,minmax(150px,1fr))!important}
@media(min-width:760px){.tabs>div{flex-wrap:wrap;overflow:visible}}
)CSS"

// ---------------------------------------------------------------------
//  WLAN-Setup-Portal (Access-Point-Modus)
// ---------------------------------------------------------------------
const char PORTAL_HTML[] PROGMEM = R"HTML(<!doctype html><html lang="de"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>TeddyBuddy · Einrichtung</title><link rel="icon" href="data:image/svg+xml,%3Csvg xmlns=%27http://www.w3.org/2000/svg%27 viewBox=%270 0 64 60%27%3E%3Ccircle cx=%2713%27 cy=%2713%27 r=%2710%27 fill=%27%238fdccf%27/%3E%3Ccircle cx=%2751%27 cy=%2713%27 r=%2710%27 fill=%27%238fdccf%27/%3E%3Crect x=%275%27 y=%279%27 width=%2754%27 height=%2748%27 rx=%2721%27 fill=%27%238fdccf%27/%3E%3Crect x=%2715%27 y=%2721%27 width=%2734%27 height=%2723%27 rx=%277.5%27 fill=%27%231a1d2b%27/%3E%3Crect x=%2722%27 y=%2726%27 width=%275.5%27 height=%278%27 rx=%272.75%27 fill=%27%236ee6f5%27/%3E%3Crect x=%2736.5%27 y=%2726%27 width=%275.5%27 height=%278%27 rx=%272.75%27 fill=%27%236ee6f5%27/%3E%3C/svg%3E">
<style>)HTML" TB_CSS R"HTML(main{max-width:480px;grid-template-columns:1fr}</style></head><body>
<header><div class="logo"><svg viewBox="0 0 64 60" aria-hidden="true"><circle cx="13" cy="13" r="10" fill="#8fdccf"/><circle cx="51" cy="13" r="10" fill="#8fdccf"/><circle cx="13" cy="13" r="5.5" fill="#c9b8f0"/><circle cx="51" cy="13" r="5.5" fill="#c9b8f0"/><rect x="5" y="9" width="54" height="48" rx="21" fill="#8fdccf"/><rect x="12" y="18" width="40" height="29" rx="10" fill="#c9b8f0"/><rect x="15" y="21" width="34" height="23" rx="7.5" fill="#1a1d2b"/><rect class="eye" x="22" y="26" width="5.5" height="8" rx="2.75" fill="#6ee6f5"/><rect class="eye" x="36.5" y="26" width="5.5" height="8" rx="2.75" fill="#6ee6f5"/><path d="M28.5 38.5q3.5 3 7 0" stroke="#6ee6f5" stroke-width="2" fill="none" stroke-linecap="round"/></svg></div><div><h1>Hallo, ich bin TeddyBuddy!</h1><div class="sub">🐾 Lass uns mein WLAN einrichten</div></div></header>
<main><div class="card">
<div id="fail" style="display:none;margin-bottom:16px;padding:12px 14px;border-radius:14px;background:rgba(224,96,79,.12);color:var(--warn);font-weight:600"></div><h2>Mit welchem WLAN soll ich mich verbinden?</h2>
<div class="flex"><button class="btn" id="scanBtn" type="button" onclick="scan()">WLAN suchen</button><span class="hint" id="scanInfo"></span></div>
<div id="nets"></div>
<form id="f">
<label>WLAN-Name (SSID)</label><input type="text" name="ssid" id="ssid" required autocomplete="off">
<label>Passwort</label><input type="password" name="pass" id="pass" autocomplete="off">
<label class="tg" style="border:0;padding:4px 0"><span>Passwort anzeigen</span><input type="checkbox" onchange="pass.type=this.checked?'text':'password'"></label>
<h2 style="margin-top:22px">Wie soll ich heißen?</h2>
<label>Name im Netzwerk (.local)</label><input type="text" name="host" id="host" placeholder="teddybuddy">
<div class="hint">Danach erreichbar unter <b id="hostUrl">http://teddybuddy.local</b></div>
<label>Display-Typ</label><select name="oled" id="oled"><option value="2" selected>automatisch erkennen</option><option value="0">0,96" OLED I2C (SSD1306)</option><option value="1">1,3" OLED I2C (SH1106)</option></select>
<h2 style="margin-top:22px">Passwort für meine Seite <span style="font-weight:500;color:var(--mut)">(optional)</span></h2>
<label>Benutzer</label><input type="text" value="admin" readonly style="opacity:.7">
<label>Passwort</label><input type="password" name="webpw" id="webpw" maxlength="32" autocomplete="new-password" placeholder="leer = kein Passwort">
<div class="hint" id="wpHint">Leer lassen, wenn jeder in deinem WLAN das Dashboard öffnen darf. Mit Passwort fragt der Browser beim Öffnen nach Benutzer <b>admin</b> und Passwort. Später änderbar unter System → Zugang.</div>
<label class="tg" id="wpClearRow" style="display:none;border:0;padding:4px 0"><span>Bisheriges Passwort entfernen</span><input type="checkbox" name="webpw_clear" value="1"></label>
<div style="margin-top:16px"><button class="btn pri" style="width:100%" type="submit">🐻 Los geht's – verbinden</button></div>
</form></div>
<div class="card" id="done" style="display:none"><h2>Super, gespeichert!</h2><p id="doneTxt"></p></div>
</main><footer>TeddyBuddy 🐻</footer><div id="toast"></div>
<script>
const $=s=>document.querySelector(s);
function toast(t,e){const x=$('#toast');x.textContent=t;x.className='show'+(e?' err':'');clearTimeout(x._t);x._t=setTimeout(()=>x.className='',2200)}
function bars(r){return r>-55?'▂▄▆█':r>-67?'▂▄▆':r>-78?'▂▄':'▂'}
async function scan(){const b=$('#scanBtn');b.disabled=true;$('#scanInfo').textContent='Suche…';
 try{for(let i=0;i<25;i++){const j=await (await fetch('/api/scan')).json();
  if(j.status==='done'){const n=$('#nets');n.innerHTML='';(j.networks||[]).forEach(w=>{const c=document.createElement('span');c.className='chip';c.textContent=w.ssid+'  '+bars(w.rssi)+(w.open?'':' 🔒');c.onclick=()=>{$('#ssid').value=w.ssid;$('#pass').focus()};n.appendChild(c)});
   $('#scanInfo').textContent=(j.networks||[]).length+' Netze gefunden';break}
  await new Promise(r=>setTimeout(r,700))}}catch(e){$('#scanInfo').textContent='Fehler beim Suchen'}b.disabled=false}
function upd(){const h=($('#host').value||'teddybuddy').toLowerCase().replace(/[^a-z0-9-]/g,'')||'teddybuddy';$('#hostUrl').textContent='http://'+h+'.local'}
$('#host').oninput=upd;
fetch('/api/settings').then(r=>r.json()).then(s=>{$('#host').value=s.host||'teddybuddy';$('#oled').value=s.oled;if(s.ssid)$('#ssid').value=s.ssid;upd();
 if(s.web_pw){$('#webpw').placeholder='leer = bisheriges Passwort behalten';$('#wpHint').innerHTML='Es ist bereits ein Passwort gesetzt. Ein neues eintragen, um es zu ändern (z.&nbsp;B. wenn du es vergessen hast).';$('#wpClearRow').style.display=''}}).catch(()=>{});
fetch('/api/status').then(r=>r.json()).then(s=>{if(s.wifi_fail){$('#fail').textContent='Das letzte WLAN hat nicht geklappt. Meist ist das Passwort vertippt oder es ist ein reines 5-GHz-Netz. TeddyBuddy braucht 2,4 GHz.';$('#fail').style.display=''}}).catch(()=>{});
$('#webpw').oninput=function(){if(this.value&&this.value.length<4)this.setCustomValidity('mindestens 4 Zeichen');else this.setCustomValidity('')};
$('#f').onsubmit=async e=>{e.preventDefault();try{const r=await fetch('/api/wifi',{method:'POST',body:new URLSearchParams(new FormData($('#f')))});const j=await r.json();
 if(j.ok){$('#done').style.display='';$('#doneTxt').innerHTML='TeddyBuddy startet neu und verbindet sich mit <b>'+$('#ssid').value.replace(/</g,'&lt;')+'</b>.<br><br>Verbinde dein Handy/PC wieder mit deinem normalen WLAN und öffne <b>http://'+j.host+'.local</b> oder die IP, die auf dem Display angezeigt wird.';$('#f').style.display='none'}else toast(j.err||'Fehler',1)}catch(e){toast('Fehler',1)}};
scan();
</script></body></html>)HTML";

// ---------------------------------------------------------------------
//  Dashboard (normaler Betrieb im Heimnetz) – in Kategorien (Tabs)
// ---------------------------------------------------------------------
#define DASH_CSS R"CSS(
.tabs{position:sticky;top:0;z-index:5;background:color-mix(in srgb,var(--bg) 88%,transparent);backdrop-filter:blur(10px);-webkit-backdrop-filter:blur(10px)}
.tabs>div{max-width:1040px;margin:0 auto;padding:8px 18px 12px;display:flex;gap:6px;overflow-x:auto;scrollbar-width:none}
.tabs>div::-webkit-scrollbar{display:none}
.tab{display:inline-flex;align-items:center;gap:6px;padding:7px 12px 7px 10px;border:0;border-radius:999px;background:var(--card);box-shadow:var(--sh);color:var(--mut);font-weight:700;font-size:13.5px;cursor:pointer;white-space:nowrap;transition:.15s}
.tab:before{font-size:15px}.tab[data-t=start]:before{content:"🏠"}.tab[data-t=face]:before{content:"🐻"}.tab[data-t=text]:before{content:"💬"}.tab[data-t=plan]:before{content:"⏰"}.tab[data-t=disp]:before{content:"🖼️"}.tab[data-t=quiet]:before{content:"🌙"}.tab[data-t=place]:before{content:"📍"}.tab[data-t=wifi]:before{content:"📶"}.tab[data-t=sys]:before{content:"🧰"}
.tab:hover{color:var(--text)}.tab.on{background:var(--acc);color:var(--acc-t)}
.wrap{max-width:1040px;margin:0 auto;padding:10px 18px 96px}
.panel{display:none;gap:16px;grid-template-columns:repeat(auto-fit,minmax(300px,1fr))}.panel.on{display:grid}
.ptitle{grid-column:1/-1;margin:2px 0 -4px;font-size:13px;color:var(--mut)}
.savebar{display:none;position:fixed;left:50%;bottom:18px;transform:translateX(-50%);z-index:8;background:var(--text);color:var(--bg);border:0;border-radius:999px;padding:7px 7px 7px 20px;gap:8px;align-items:center;box-shadow:0 14px 34px -10px rgba(40,30,60,.55);width:min(560px,calc(100% - 32px))}
.savebar span{flex:1;font-size:14px;font-weight:700}.savebar .btn:not(.pri){background:transparent;color:var(--bg);box-shadow:inset 0 0 0 2px color-mix(in srgb,var(--bg) 40%,transparent)}.savebar.show{display:flex}
.emo{display:grid;gap:10px;grid-template-columns:repeat(auto-fill,minmax(98px,1fr))}
.emo .btn{flex-direction:column;gap:7px;padding:9px 9px 10px;border-radius:18px;white-space:normal;text-align:center;line-height:1.15;font-size:12.5px;background:var(--bg)}
.fc{display:block;width:100%;aspect-ratio:2;border-radius:11px;background:#10131d url(/faces.png) 0 0/100% auto;image-rendering:pixelated;flex:none}.emo .ck .fc{width:58px;border-radius:7px}.emo .btn:hover .fc{box-shadow:0 0 0 3px var(--lav)}
@media(min-width:1040px){.panel[data-p=start] .st{grid-row:span 2}}
.bearface{position:relative;max-width:330px;margin:20px auto 0;padding:20px;border-radius:44% 44% 40% 40%/52% 52% 44% 44%;background:#8fdccf}
.bearface:before,.bearface:after{content:"";position:absolute;top:-15px;width:58px;height:58px;border-radius:50%;background:radial-gradient(circle,#c9b8f0 0 48%,#8fdccf 50%);z-index:0}.bearface:before{left:8px}.bearface:after{right:8px}
.bearface canvas{position:relative;z-index:1;display:block;width:100%;border:9px solid #c9b8f0;border-radius:26px;background:#10131d;image-rendering:pixelated;box-sizing:border-box}
.plates{display:grid;gap:10px;grid-template-columns:repeat(auto-fill,minmax(92px,1fr))}.plates .btn{flex-direction:column;gap:6px;border-radius:18px;padding:12px 6px;white-space:normal;font-size:12.5px;background:var(--bg)}.plates i{font-style:normal;display:flex;align-items:center;justify-content:center;width:50px;height:50px;border-radius:50%;background:#fff;box-shadow:inset 0 -3px 0 #e9e2f7,0 2px 6px rgba(80,60,110,.18);font-size:24px}
.speed{display:flex;align-items:center;gap:10px}.speed b{min-width:24px;text-align:right}
.ck{display:flex;align-items:center;gap:7px;padding:9px 12px;border:0;border-radius:14px;line-height:1.15;cursor:pointer;font-size:13px;background:var(--card2);user-select:none}
.ck input{accent-color:var(--acc);margin:0}
.bar{height:10px;border-radius:6px;background:var(--bg);border:2px solid var(--line);overflow:hidden;margin-top:10px}.bar i{display:block;height:100%;width:0;background:var(--acc);transition:width .2s}
.warn{border:0;background:color-mix(in srgb,var(--warn) 12%,transparent);color:var(--warn);border-radius:14px;padding:10px;font-size:12.5px;margin-top:8px}
.sptoday{margin:14px 0 10px;padding:12px 14px;border:2px solid var(--line);border-radius:14px;background:rgba(127,127,127,.06)}
.sptoday small{display:block;color:var(--mut);font-size:11.5px;margin-bottom:4px}.sptoday b{font-size:15px;font-weight:600;line-height:1.4}
#spOwn{margin-top:14px}#spOwn summary{cursor:pointer;color:var(--acc);font-size:13.5px;padding:4px 0}
#spList{width:100%;box-sizing:border-box;margin-top:8px;font:inherit;font-size:13.5px;color:inherit;background:var(--bg);border:2px solid var(--line);border-radius:14px;padding:10px 11px;resize:vertical;outline:none}#spList:focus{border-color:var(--acc)}
a.btn{color:inherit;text-decoration:none}.logbox{max-height:340px;overflow:auto;border:2px solid var(--line);border-radius:14px;background:var(--bg);font:12.5px/1.55 ui-monospace,SFMono-Regular,Menlo,Consolas,monospace;padding:6px 0}
.logbox .lr{display:flex;gap:12px;padding:2px 12px;white-space:nowrap}.logbox .lr:hover{background:rgba(127,127,127,.08)}
.logbox .lt{color:var(--mut);flex:none;min-width:112px}.logbox .lm{overflow:hidden;text-overflow:ellipsis}.logbox .lm b{color:var(--acc);font-weight:600}
.logbox .lr.st{border-top:1px dashed var(--line);margin-top:4px;padding-top:6px}.logbox .lr.st:not(.lx) .lm b{color:#9aa7b8}
.logbox .lv{flex:none;width:14px;text-align:center}.logbox .l1 .lv{color:#e6b35a}.logbox .l2 .lv{color:#ef6461}.logbox .l1 .lm b{color:#e6b35a}.logbox .l2 .lm b{color:#ef6461}.logbox .l2{background:rgba(239,100,97,.07)}
.logbox .lrE .lm{white-space:normal;overflow:visible}.logbox .lrE{padding:7px 12px;border-top:1px dashed var(--line)}.logbox .lm small{display:block;color:var(--mut);font-size:11.5px}.logbox .lm small.hp{font-family:inherit;color:inherit;opacity:.85}@media(max-width:560px){.logbox .lrE{flex-wrap:wrap;gap:2px 10px}.logbox .lrE .lm{flex:1 1 100%}}.logbox .ln{flex:none;color:var(--mut);font-size:11.5px}
.errstats{display:grid;grid-template-columns:repeat(4,1fr);gap:8px;margin-bottom:12px}.errstats div{border:2px solid var(--line);border-radius:14px;padding:8px 10px;background:var(--bg)}
.errstats b{display:block;font-size:20px;font-variant-numeric:tabular-nums}.errstats span{font-size:11.5px;color:var(--mut);hyphens:auto}
@media(max-width:520px){.errstats{grid-template-columns:repeat(2,1fr)}}
.fbest{display:grid;grid-template-columns:1fr 1fr;gap:10px;margin:6px 0 12px}.fbest div{border:2px solid var(--line);border-radius:14px;padding:10px 12px;background:var(--bg)}
.fbest small{display:block;color:var(--mut);font-size:11.5px}.fbest b{font-size:26px;font-variant-numeric:tabular-nums;letter-spacing:.5px}.fbest b sup{font-size:14px;margin-left:1px}.fbest span{display:block;font-size:12.5px;color:var(--mut);margin-top:2px}
.ftab{width:100%;border-collapse:collapse;font-size:13px}.ftab th{text-align:left;color:var(--mut);font-weight:500;font-size:11.5px;padding:4px 6px;border-bottom:1px solid var(--line)}
.ftab td{padding:5px 6px;border-bottom:1px solid var(--line);font-variant-numeric:tabular-nums}.ftab td.n,.ftab th.n{text-align:right}.ftab tr.zu td{opacity:.45}.ftab .best{color:var(--acc);font-weight:700}
.pl{display:flex;align-items:center;gap:12px;padding:11px 0;border-top:1px solid var(--line)}.pl:first-child{border-top:0}
.pl .tm{font-size:22px;font-weight:700;font-variant-numeric:tabular-nums;min-width:66px;line-height:1.1}.pl .tm small{display:block;font-size:11.5px;font-weight:500;color:var(--mut)}
.pl .tx{flex:1;min-width:0;cursor:pointer}.pl .tx b{display:block;overflow:hidden;text-overflow:ellipsis;white-space:nowrap;font-size:14px}
.pl .tx small{display:block;color:var(--mut);font-size:12px;overflow:hidden;text-overflow:ellipsis;white-space:nowrap}.pl.off .tm,.pl.off .tx{opacity:.45}
.tg.sw{border:0;padding:0}.pl .tb{padding:6px 9px;font-size:12px;flex:none}@media(max-width:520px){.pl .tb span{display:none}.pl .tb{padding:7px 10px}.pl{gap:9px}}.empty{color:var(--mut);font-size:13px;padding:10px 0}
.days{display:grid;grid-template-columns:repeat(7,1fr);gap:5px}.days .btn{padding:9px 0}
.quick{display:flex;gap:6px;flex-wrap:wrap;margin-top:6px}.quick .chip{margin:0}
.modal{position:fixed;inset:0;z-index:20;background:rgba(40,30,60,.45);backdrop-filter:blur(3px);display:none;align-items:flex-start;justify-content:center;padding:28px 12px;overflow-y:auto}
.modal.open{display:flex}.modal .card{width:min(520px,100%);box-shadow:0 12px 40px rgba(0,0,0,.5)}
.dlgh{display:flex;align-items:center;justify-content:space-between;margin-bottom:4px}.dlgh h2{margin:0}.dlgh .x{padding:6px 10px}
.sndrow{display:flex;gap:6px}.sndrow select{flex:1}.sndrow .btn{padding:9px 12px}
#ringBar{display:none;margin-bottom:16px;background:var(--lav-l);align-items:center;gap:12px;flex-wrap:wrap}#ringBar.open{display:flex}
#ringBar b{flex:1;font-size:15px;min-width:160px}
input[type=file]{width:100%;padding:8px;background:var(--bg);border:1px dashed var(--line);border-radius:14px;color:var(--mut)}.ck i{font-style:normal}.ck.off{opacity:.45}
)CSS"

const char DASH_HTML[] PROGMEM = R"HTML(<!doctype html><html lang="de"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><meta name="theme-color" content="#f7f2ea"><title>TeddyBuddy</title><link rel="icon" href="data:image/svg+xml,%3Csvg xmlns=%27http://www.w3.org/2000/svg%27 viewBox=%270 0 64 60%27%3E%3Ccircle cx=%2713%27 cy=%2713%27 r=%2710%27 fill=%27%238fdccf%27/%3E%3Ccircle cx=%2751%27 cy=%2713%27 r=%2710%27 fill=%27%238fdccf%27/%3E%3Crect x=%275%27 y=%279%27 width=%2754%27 height=%2748%27 rx=%2721%27 fill=%27%238fdccf%27/%3E%3Crect x=%2715%27 y=%2721%27 width=%2734%27 height=%2723%27 rx=%277.5%27 fill=%27%231a1d2b%27/%3E%3Crect x=%2722%27 y=%2726%27 width=%275.5%27 height=%278%27 rx=%272.75%27 fill=%27%236ee6f5%27/%3E%3Crect x=%2736.5%27 y=%2726%27 width=%275.5%27 height=%278%27 rx=%272.75%27 fill=%27%236ee6f5%27/%3E%3C/svg%3E">
<style>)HTML" TB_CSS DASH_CSS R"HTML(</style></head><body>
<header><div class="logo"><svg viewBox="0 0 64 60" aria-hidden="true"><circle cx="13" cy="13" r="10" fill="#8fdccf"/><circle cx="51" cy="13" r="10" fill="#8fdccf"/><circle cx="13" cy="13" r="5.5" fill="#c9b8f0"/><circle cx="51" cy="13" r="5.5" fill="#c9b8f0"/><rect x="5" y="9" width="54" height="48" rx="21" fill="#8fdccf"/><rect x="12" y="18" width="40" height="29" rx="10" fill="#c9b8f0"/><rect x="15" y="21" width="34" height="23" rx="7.5" fill="#1a1d2b"/><rect class="eye" x="22" y="26" width="5.5" height="8" rx="2.75" fill="#6ee6f5"/><rect class="eye" x="36.5" y="26" width="5.5" height="8" rx="2.75" fill="#6ee6f5"/><path d="M28.5 38.5q3.5 3 7 0" stroke="#6ee6f5" stroke-width="2" fill="none" stroke-linecap="round"/></svg></div><div style="flex:1;min-width:0"><h1 id="title">TeddyBuddy</h1><div class="sub"><span class="dot" id="dot"></span><span id="subline">verbinde…</span></div></div></header>
<nav class="tabs"><div id="tabs">
<button class="tab" data-t="start">Start</button><button class="tab" data-t="face">Gesicht</button><button class="tab" data-t="text">Text</button><button class="tab" data-t="plan">Wecker &amp; Termine</button>
<button class="tab" data-t="disp">Anzeige</button><button class="tab" data-t="quiet">Ruhemodus</button><button class="tab" data-t="place">Ort &amp; Zeit</button>
<button class="tab" data-t="wifi">WLAN</button><button class="tab" data-t="sys">System</button></div></nav>
<div class="wrap">
<div class="card" id="ringBar"><b id="ringTxt">⏰ Wecker klingelt</b><button class="btn" id="ringSn" onclick="ringAct('snooze')">Schlummern</button><button class="btn pri" id="ringOff" onclick="ringAct('stop')">Ausschalten</button></div>

<!-- ============ START ============ -->
<section class="panel" data-p="start">
<div class="card wide" id="newFw" style="display:none;margin:0"><div class="flex"><b>Neue Version <span id="newFwV"></span> ist da.</b><button class="btn pri" type="button" onclick="document.querySelector('.tab[data-t=sys]').click();$('#o_card').scrollIntoView()">Zum Update</button></div></div>
<div class="card wide warn" id="noOled" style="display:none;margin:0"><b>Ich finde mein Display nicht.</b> USB abziehen und die vier Kabel prüfen: VCC an 3V3, GND an GND, SDA an GPIO 8, SCL an GPIO 9. Es zählt der Aufdruck auf der Platine. Danach erkenne ich es von selbst.</div>
<div class="card" id="liveCard"><h2>Das zeige ich gerade</h2><div class="bearface"><canvas id="live" width="128" height="64" role="img" aria-label="Aktuelles Displaybild"></canvas></div>
<div class="seg" style="margin-top:14px"><button class="btn" onclick="act('/api/tap',1)">Tippen</button><button class="btn" onclick="act('/api/double',1)">2×</button><button class="btn" onclick="quiet('toggle')">3×</button><button class="btn" onclick="act('/api/long',1)">Halten</button></div></div>
<div class="card" id="fcCard" style="display:none"><h2>Vorhersage</h2><div id="fc" style="display:grid;grid-template-columns:repeat(4,1fr);gap:8px;text-align:center"></div>
<div class="flex" style="margin-top:12px"><button class="btn" onclick="act('/api/forecast')">Auf dem Display zeigen</button></div></div>
<div class="card st"><h2>Status</h2><div class="kv">
<b>Modus</b><span id="s_mode">–</span><b>Emotion</b><span id="s_emo">–</span><b>Uhrzeit</b><span id="s_time">–</span>
<b>Wetter</b><span id="s_wx">–</span><b>Ruhemodus</b><span id="s_quiet">–</span><b>Helligkeit</b><span id="s_br">–</span>
<b>Besonderer Tag</b><span id="s_fest">–</span><b>Nächster Wecker</b><span id="s_al">–</span><b>Auto-Wechsel</b><span id="s_cy">–</span><b>WLAN</b><span id="s_wifi">–</span><b>Laufzeit</b><span id="s_up">–</span><b>Seit Start</b><span id="s_err">–</span></div></div>
<div class="card"><h2>Helligkeit</h2>
<label>Jetzt <b id="lbV" style="color:var(--text)"></b></label>
<input type="range" id="liveBr" min="1" max="100" oninput="dimLive(this.value)" onchange="dimLive(this.value,1)">
<div class="seg"><button class="btn" onclick="dimSet(100)">100 %</button><button class="btn" onclick="dimSet(50)">50 %</button><button class="btn" onclick="dimSet(20)">20 %</button><button class="btn" onclick="dimSet(3)">Nacht</button></div>
<p class="hint" id="brHint"></p>
<label style="margin-top:14px">Ruhemodus</label>
<div class="seg" style="grid-template-columns:repeat(3,1fr)"><button class="btn" id="q_on" onclick="quiet('on')">An</button><button class="btn" id="q_off" onclick="quiet('off')">Aus</button><button class="btn" id="q_auto" onclick="quiet('auto')">Zeitplan</button></div></div>
<div class="card"><h2>Schnellzugriff</h2><div class="grid">
<button class="btn" onclick="act('/api/clock')">Uhr zeigen</button><button class="btn" onclick="act('/api/info')">Info-Folien</button>
<button class="btn" onclick="emo('heartbeat')">Herz</button><button class="btn" onclick="emo('laugh')">Lachen</button>
<button class="btn" onclick="act('/api/sleep')">Schlafen</button><button class="btn" onclick="act('/api/wake')">Aufwecken</button>
<button class="btn" id="qcy" onclick="cyToggle()">Durchlauf</button></div>
<label>Schnell-Text</label><div class="flex" style="flex-wrap:nowrap"><input type="text" id="qt" maxlength="200" placeholder="Bin gleich zurück!"><button class="btn pri" onclick="quickText()">Zeigen</button></div></div>
</section>

<!-- ============ GESICHT ============ -->
<section class="panel" data-p="face">
<div class="card wide"><h2>Emotionen</h2><div class="emo" id="emos"></div>
<div class="row" style="margin-top:6px"><div><label>Dauer</label><select id="emoMs"><option value="4000">4 Sekunden</option><option value="10000" selected>10 Sekunden</option><option value="60000">1 Minute</option><option value="0">dauerhaft</option></select></div><div></div></div></div>
<div class="card wide"><h2>Besondere Tage</h2>
<p class="hint" style="margin-top:0">In diesen Zeiträumen trage ich statt des normalen Ruhegesichts ein Festgesicht. Reaktionen, Wecker und Uhr laufen weiter wie immer.</p>
<label>Festgesicht zeigen</label><select id="feMode"><option value="2">die ganze Zeit</option><option value="1">ab und zu (20 Sekunden alle 2 Minuten)</option><option value="0">nie</option></select>
<div id="feList" style="margin-top:12px"></div>
<div class="flex" style="margin-top:12px"><button class="btn pri" onclick="feSave()">Übernehmen</button><button class="btn" onclick="feReset()">Standard-Zeiträume</button></div>
<p class="hint">Datum als Tag.Monat, zum Beispiel 24.12. Bei nur einem Tag kann „bis“ leer bleiben. Überschneiden sich zwei Zeiträume, gewinnt der obere.</p></div>
<div class="card wide"><h2>Welche Bauchplatte trage ich?</h2><div class="plates" id="plates"></div>
<p class="hint">Passend zur Platte zeige ich im Leerlauf ab und zu eine andere Laune. Feinheiten kannst du unten bei „Automatischer Wechsel“ ändern.</p></div>
<div class="card wide"><h2>Automatischer Wechsel</h2>
<div class="row3" style="grid-template-columns:1.3fr 1fr 1.3fr">
<div><label>Modus</label><select id="cyMode"><option value="0">Aus</option><option value="1">Durchlauf – eine nach der anderen</option><option value="2">Im Leerlauf – ab und zu eine</option></select></div>
<div><label>Reihenfolge</label><select id="cyOrder"><option value="0">der Reihe nach</option><option value="1">zufällig</option></select></div>
<div><label id="cySecL">Wechsel alle</label><div class="speed"><input type="range" id="cySec" min="2" max="60" oninput="cySecV.textContent=this.value+' s'"><b id="cySecV" style="min-width:36px">6 s</b></div></div></div>
<label>Welche Emotionen machen mit?</label><div class="emo" id="cyList"></div>
<div class="flex" style="margin-top:12px"><button class="btn" onclick="cyAll(1)">Alle</button><button class="btn" onclick="cyAll(0)">Keine</button><span style="flex:1"></span><button class="btn pri" onclick="cySave()">Übernehmen</button></div>
<p class="hint">Im Ruhemodus und beim Schlafen pausiert der Wechsel. Eine Emotion, die du oben selbst wählst, läuft erst ihre Dauer ab, danach geht der Durchlauf weiter.</p></div>
<div class="card"><h2>Gesten simulieren</h2><div class="grid">
<button class="btn" onclick="act('/api/tap')">Tippen</button><button class="btn" onclick="act('/api/double')">Doppeltipp</button>
<button class="btn" onclick="act('/api/long')">Lang (Love)</button><button class="btn" onclick="quiet('toggle')">3× (Ruhe)</button>
<button class="btn" onclick="act('/api/shake')">Schütteln</button><button class="btn" onclick="act('/api/rock')">Schaukeln</button></div>
<p class="hint">Wie am Gerät: Tippen = Reaktion, 2× = Info-Folien, 3× = Ruhemodus, lang = verliebt, schütteln = wütend, langsam hin und her = „Uh“.</p></div>
<div class="card"><h2>Aktionen</h2><div class="grid">
<button class="btn" onclick="act('/api/info')">Info-Folien</button><button class="btn" onclick="act('/api/clock')">Uhr</button>
<button class="btn" onclick="act('/api/clock/demo')">Uhr-Animation</button><button class="btn" onclick="act('/api/sleep')">Schlafen</button>
<button class="btn" onclick="act('/api/wake')">Aufwecken</button><button class="btn" onclick="act('/api/vibrate?ms=350')">Vibrieren</button>
<button class="btn" onclick="act('/api/beep?f=2800&ms=120')">Piepen</button></div></div>
</section>

<!-- ============ TEXT ============ -->
<section class="panel" data-p="text">
<div class="card wide"><h2>Text aufs Display</h2>
<label>Text – Umlaute, ß, €, °, µ, § gehen</label><input type="text" id="mq" maxlength="200" placeholder="Grüße aus München – 23 °C!">
<div class="row" style="margin-top:10px"><div><label>Darstellung</label><select id="mqMode"><option value="once">Lauftext einmal</option><option value="loop">Lauftext Endlosschleife</option><option value="static">Stehend (15 s)</option><option value="static0">Stehend (bis Tippen)</option></select></div>
<div><label>Geschwindigkeit Lauftext</label><div class="speed"><input type="range" id="mqSpeed" min="1" max="10" oninput="speedLive(this.value)"><b id="spV">5</b></div></div></div>
<div class="flex" style="margin-top:14px"><button class="btn pri" onclick="sendText('text')">Anzeigen</button><button class="btn" onclick="sendText('notify')">Als Benachrichtigung (Ton + Vibration)</button><button class="btn" onclick="act('/api/wake')">Text beenden</button></div>
<p class="hint">Lange stehende Texte werden automatisch umgebrochen und kleiner geschrieben; passt es gar nicht, läuft er als Lauftext. Die Geschwindigkeit wird gespeichert und wirkt sofort.</p></div>
<div class="card wide" id="spCard"><h2>Spruch des Tages</h2>
<label class="tg"><span>Spruch des Tages als Lauftext<small>Jeden Tag ein anderer Spruch – für jeden Tag im Jahr ist einer eingebaut</small></span><input type="checkbox" id="spOn" onchange="spSave(0,1)"></label>
<div class="row"><div><label>Zeigen von</label><input type="time" id="spFrom" onchange="spSave()"></div><div><label>bis</label><input type="time" id="spTo" onchange="spSave()"></div></div>
<div class="row"><div><label>Wie oft</label><select id="spEvery" onchange="spSave()"><option value="0">nur einmal am Tag</option><option value="15">alle 15 Minuten</option><option value="30">alle 30 Minuten</option><option value="60">jede Stunde</option><option value="120">alle 2 Stunden</option></select></div>
<div><label>Auswahl</label><select id="spMode" onchange="spSave()"><option value="0">passend zum Datum</option><option value="1">zufällig – jeden Tag ein anderer</option><option value="2">zufällig – bei jeder Anzeige neu</option></select></div></div>
<div class="sptoday"><small id="spSrc">Heute</small><b id="spText">–</b></div>
<p class="hint" id="spNext" style="margin:8px 0"></p>
<button class="btn" type="button" onclick="spShowNow()">▶ Jetzt zeigen</button>
<details id="spOwn"><summary>Eigene Sprüche (optional)</summary>
<textarea id="spList" rows="7" maxlength="3000" placeholder="Ein Spruch pro Zeile, z. B.&#10;Heute wird ein guter Tag!&#10;24.12. Frohe Weihnachten, Familie!&#10;14.03. Alles Gute zum Geburtstag, Oma!"></textarea>
<p class="hint">Ein Spruch pro Zeile, jeden Tag kommt der nächste. Zeilen mit Datum vorne (<b>24.12.</b> oder <b>14.03.2027</b>) gelten nur an diesem Tag – auch zusätzlich zu den eingebauten Sprüchen. Leer lassen = eingebaute Sprüche. Zeilen mit # werden ignoriert.</p>
<button class="btn pri" type="button" onclick="spSave(1)">Eigene Sprüche speichern</button></details>
<p class="hint"><b>Zufällig</b>: Feiertage und Bauernregeln (z.&nbsp;B. Weihnachten, Siebenschläfer) und deine Datumszeilen bleiben an ihrem Tag, alle anderen Sprüche kommen gemischt. „Jeden Tag ein anderer“ wiederholt sich erst, wenn alle einmal dran waren.</p>
<p class="hint">Läuft nur im Zeitfenster, nicht im Ruhemodus und nicht, während ein Wecker klingelt. Tippen beendet ihn. Die Geschwindigkeit ist die vom Lauftext oben. Solange er eingeschaltet ist, gibt es auch eine Info-Folie „Spruch des Tages“ (Doppeltipp).</p></div>
</section>

<!-- ============ WECKER & TERMINE ============ -->
<section class="panel" data-p="plan" style="grid-template-columns:repeat(auto-fit,minmax(340px,1fr))">
<div class="card wide warn" id="plTime" style="display:none;margin:0">Die Uhrzeit ist noch nicht synchronisiert (kein Internet?). Wecker und Termine klingeln erst, wenn TeddyBuddy die Uhrzeit kennt.</div>
<div class="card"><h2>Wecker</h2><div id="alList"></div>
<div class="flex" style="margin-top:10px"><button class="btn pri" id="alAdd" onclick="alEdit(-1)">+ Wecker</button><span class="hint" id="alCnt"></span></div>
<p class="hint">Klingelt auch im Ruhemodus, das Display wird dafür hell. Am Gerät: <b>tippen</b> oder <b>schütteln</b> = schlummern, <b>2× tippen</b> oder <b>lang drücken</b> = aus.</p></div>
<div class="card"><h2>Termine</h2><div id="evList"></div>
<div class="flex" style="margin-top:10px"><button class="btn pri" id="evAdd" onclick="evEdit(-1)">+ Termin</button><span class="hint" id="evCnt"></span></div>
<p class="hint">Zur Erinnerung zeigt TeddyBuddy dein Gesicht und den Termin und spielt die Melodie 3×. Tippen = gesehen.</p>
<p class="hint"><b>▶ Test</b> löst einen Eintrag sofort aus. Im Editor testet <b>Testen</b> die gerade eingestellten Werte, auch vor dem Speichern. Ein Test endet nach 30 s von selbst.</p></div>
<div class="card wide"><h2>Einstellungen</h2><div class="row"><div>
<label style="margin-top:0">Wecker klingelt höchstens</label><select id="alMax" onchange="plSet('alarm_max',this.value)"><option value="1">1 Minute</option><option value="3">3 Minuten</option><option value="5">5 Minuten</option><option value="10">10 Minuten</option><option value="15">15 Minuten</option><option value="20">20 Minuten</option><option value="30">30 Minuten</option><option value="60">60 Minuten</option></select></div><div>
<label class="tg" style="margin-top:14px"><span>Termine im Ruhemodus mit Ton<small>Sonst nur Anzeige (Wecker klingeln immer)</small></span><input type="checkbox" id="evQuiet" onchange="plSet('ev_quiet',this.checked?1:0)"></label></div></div>
<p class="hint">Die nächsten Einträge stehen auch auf der Info-Folie „Wecker &amp; Termine“ (Doppeltipp). Ein- und ausschalten unter <a href="#disp" style="color:var(--acc)">Anzeige</a>.</p></div>
</section>

<div class="modal" id="alDlg" onclick="if(event.target===this)dlgClose()"><div class="card">
<div class="dlgh"><h2 id="alTitle">Wecker</h2><button class="btn x" type="button" title="Schließen" onclick="dlgClose()">✕</button></div>
<div class="row"><div><label>Uhrzeit</label><input type="time" id="a_time" required></div><div><label>Name</label><input type="text" id="a_label" maxlength="22" placeholder="Aufstehen"></div></div>
<label>Wochentage</label><div class="days" id="a_days"></div>
<div class="quick"><span class="chip" onclick="setDays(31)">Mo–Fr</span><span class="chip" onclick="setDays(96)">Wochenende</span><span class="chip" onclick="setDays(127)">Täglich</span><span class="chip" onclick="setDays(0)">Einmalig</span></div>
<p class="hint" id="a_dayHint"></p>
<div class="row"><div><label>Gesicht</label><select id="a_emo"></select></div><div><label>Schlummern</label><select id="a_snooze"><option value="0">aus</option><option value="5">5 Minuten</option><option value="10">10 Minuten</option><option value="15">15 Minuten</option></select></div></div>
<label>Ton</label><div class="sndrow"><select id="a_snd"></select><button class="btn" type="button" title="Probehören" onclick="sndPlay('a_snd')">▶</button><button class="btn" type="button" title="Stopp" onclick="sndStop()">■</button></div>
<label class="tg" style="margin-top:8px"><span>Vibration</span><input type="checkbox" id="a_vibe"></label>
<label class="tg"><span>Aktiv</span><input type="checkbox" id="a_en"></label>
<div class="flex" style="margin-top:14px"><button class="btn bad" id="a_del" onclick="alDel()">Löschen</button><button class="btn" id="a_test" onclick="plTest('alarm')">Testen</button><span style="flex:1"></span><button class="btn pri" onclick="alSave()">Speichern</button></div>
</div></div>

<div class="modal" id="evDlg" onclick="if(event.target===this)dlgClose()"><div class="card">
<div class="dlgh"><h2 id="evTitle">Termin</h2><button class="btn x" type="button" title="Schließen" onclick="dlgClose()">✕</button></div>
<label>Was?</label><input type="text" id="e_label" maxlength="32" placeholder="Zahnarzt">
<div class="row"><div><label>Datum</label><input type="date" id="e_date" required></div><div><label>Uhrzeit</label><input type="time" id="e_time" required></div></div>
<div class="row"><div><label>Wiederholen</label><select id="e_rep"><option value="0">nicht (einmalig)</option><option value="1">täglich</option><option value="2">wöchentlich</option><option value="3">monatlich</option><option value="4">jährlich (z. B. Geburtstag)</option></select></div>
<div><label>Erinnern</label><select id="e_lead"><option value="0">zur Uhrzeit</option><option value="5">5 min vorher</option><option value="10">10 min vorher</option><option value="15">15 min vorher</option><option value="30">30 min vorher</option><option value="60">1 Stunde vorher</option><option value="120">2 Stunden vorher</option><option value="240">4 Stunden vorher</option></select></div></div>
<div class="row"><div><label>Gesicht</label><select id="e_emo"></select></div><div><label>Ton</label><div class="sndrow"><select id="e_snd"></select><button class="btn" type="button" title="Probehören" onclick="sndPlay('e_snd')">▶</button></div></div></div>
<label class="tg" style="margin-top:8px"><span>Vibration</span><input type="checkbox" id="e_vibe"></label>
<label class="tg"><span>Aktiv</span><input type="checkbox" id="e_en"></label>
<div class="flex" style="margin-top:14px"><button class="btn bad" id="e_del" onclick="evDel()">Löschen</button><button class="btn" id="e_test" onclick="plTest('event')">Testen</button><span style="flex:1"></span><button class="btn pri" onclick="evSave()">Speichern</button></div>
</div></div>

<form id="cfg" autocomplete="off">
<!-- ============ ANZEIGE ============ -->
<section class="panel" data-p="disp">
<div class="card"><h2>Display</h2>
<label>Display-Typ</label><select name="oled"><option value="2">automatisch erkennen</option><option value="0">0,96" OLED I2C (SSD1306)</option><option value="1">1,3" OLED I2C (SH1106)</option></select>
<div class="hint">Gleiche Verdrahtung. Änderung startet das Gerät neu. Automatisch erkannt wird der Chip, nicht die Größe: Manche 1,3"-Displays haben den Chip der kleinen.</div>
<div class="flex" style="margin-top:10px"><button class="btn" type="button" onclick="act('/api/testbild')">Testbild zeigen</button><span class="hint">Fehlt links oder rechts eine Rahmenlinie, den anderen Typ wählen.</span></div>
<label>Helligkeit normal <span id="brV"></span></label><input type="range" name="bright" min="1" max="100" oninput="brV.textContent=this.value+' %'">
<label class="tg"><span>Um 180° drehen</span><input type="checkbox" name="flip"></label></div>
<div class="card"><h2>Uhr</h2>
<label>Design</label><select name="clock_style" id="ckSel" onchange="ckInfo()">
<option value="0">Pac-Man</option><option value="1">Fallende Blöcke</option><option value="2">Schlange</option><option value="3">Raumschiff</option>
<option value="4">Katze</option><option value="5">Klappzahlen</option><option value="6">Tischtennis</option><option value="8">Baustelle</option><option value="7">Wechselnd (jede Stunde ein anderes)</option></select>
<p class="hint" id="ckDesc" style="min-height:3.2em"></p>
<button class="btn" type="button" onclick="ckDemo()">▶ Auf dem Display vorführen</button>
<label class="tg" style="margin-top:8px"><span>Geräusche zur vollen Stunde<small>Waka-Waka, Miau, Laser, Klack … je nach Design</small></span><input type="checkbox" name="pac_sound"></label>
<div class="hint">Die Uhr erscheint per Info-Folie, über „Uhr“ auf der Startseite und nachts im Ruhemodus.</div></div>
<div class="card"><h2>Info-Folien (Doppeltipp)</h2>
<label class="tg"><span>Wetter</span><input type="checkbox" name="sl_weather"></label>
<label class="tg"><span>Vorhersage<small>4 Tage mit Höchst-/Tiefstwert und Regenwahrscheinlichkeit</small></span><input type="checkbox" name="sl_forecast"></label>
<label class="tg"><span>Spritpreise<small>E5 und E10, braucht einen API-Schlüssel (Tab Ort)</small></span><input type="checkbox" name="sl_fuel"></label>
<label class="tg"><span>Uhr</span><input type="checkbox" name="sl_clock"></label>
<label class="tg"><span>Wecker &amp; Termine</span><input type="checkbox" name="sl_events"></label>
<label class="tg"><span>Spruch des Tages<small>nur wenn der Spruch des Tages eingeschaltet ist (Tab Text)</small></span><input type="checkbox" name="sl_spruch"></label>
<label class="tg"><span>WLAN</span><input type="checkbox" name="sl_wifi"></label>
<label class="tg"><span>IP-Adresse</span><input type="checkbox" name="sl_ip"></label>
<label class="tg"><span>Firmware</span><input type="checkbox" name="sl_fw"></label>
<label class="tg"><span>Info per Doppeltipp sperren</span><input type="checkbox" name="lock_info"></label>
<label>Info-Folien automatisch schließen</label><select name="info_auto"><option value="0">nie (bis Doppeltipp)</option><option value="1">nach 1 Minute</option><option value="5">nach 5 Minuten</option><option value="15">nach 15 Minuten</option><option value="60">nach 1 Stunde</option></select></div>
<div class="card"><h2>Ton, Vibration, Sensoren</h2>
<label class="tg"><span>Ton</span><input type="checkbox" name="sound"></label>
<label class="tg"><span>Vibration</span><input type="checkbox" name="vibe"></label>
<label class="tg"><span>Neigungssensor (Schütteln &amp; Schaukeln)<small>Neigungssensor an GPIO 1 – weiter schütteln = Feuer, langsam schaukeln = „Uh“</small></span><input type="checkbox" name="shake_on"></label>
<label>Schüttel-Empfindlichkeit <span id="skV"></span></label><input type="range" name="shake_sens" min="1" max="5" oninput="skV.textContent=['','wenig','gering','mittel','hoch','sehr hoch'][this.value]">
<label>Auto-Schlaf nach</label><select name="sleep_min"><option value="0">nie</option><option value="2">2 min</option><option value="5">5 min</option><option value="10">10 min</option><option value="30">30 min</option><option value="60">60 min</option></select></div>
<div class="card"><h2>Sensor-Test (live)</h2><div class="kv">
<b>Neigungskontakt</b><span id="sn_tilt">–</span><b>Wechsel pro Sekunde</b><span id="sn_ps">–</span>
<b>Wechsel gesamt</b><span id="sn_tot">–</span><b>Touch (GPIO 7)</b><span id="sn_touch">–</span><b>Störimpulse gefiltert</b><span id="sn_gl">–</span><b>Erkannt</b><span id="sn_last">–</span></div>
<p class="hint">Kippen: Der Kontakt sollte zwischen „geschlossen“ und „offen“ wechseln (SW-520D schaltet erst ab ca. 30–45° Neigung). Beim Schütteln sollten mehrere Wechsel pro Sekunde erscheinen. Wechselt nichts, prüfe die Verdrahtung: ein Pin an GPIO 1, der andere an GND.</p></div>
</section>

<!-- ============ RUHEMODUS ============ -->
<section class="panel" data-p="quiet">
<div class="card"><h2>Zeitplan</h2>
<label class="tg"><span>Automatisch nach Zeitplan</span><input type="checkbox" name="quiet_on"></label>
<div class="row"><div><label>Von</label><input type="time" name="quiet_from"></div><div><label>Bis</label><input type="time" name="quiet_to"></div></div>
<p class="hint">Über Mitternacht geht auch (z. B. 22:00–07:00). Manuell schalten: 3× tippen oder unten.</p>
<div class="seg" style="grid-template-columns:repeat(3,1fr)"><button type="button" class="btn" id="q2_on" onclick="quiet('on')">Jetzt an</button><button type="button" class="btn" id="q2_off" onclick="quiet('off')">Jetzt aus</button><button type="button" class="btn" id="q2_auto" onclick="quiet('auto')">Zeitplan</button></div></div>
<div class="card"><h2>Im Ruhemodus</h2>
<label>Helligkeit <span id="qbV"></span></label><input type="range" name="quiet_bright" min="1" max="100" oninput="qbV.textContent=this.value+' %'">
<label>Anzeige nach 20 s</label><select name="quiet_disp"><option value="0">Gesicht (nur gedimmt)</option><option value="1">Schlafendes Gesicht</option><option value="2">Uhr (gewähltes Design)</option><option value="3">Display aus</option></select>
<label class="tg"><span>Ton aus</span><input type="checkbox" name="quiet_mute"></label>
<label class="tg"><span>Vibration aus</span><input type="checkbox" name="quiet_novibe"></label></div>
</section>

<!-- ============ ORT & ZEIT ============ -->
<section class="panel" data-p="place">
<div class="card"><h2>Standort (Wetter)</h2>
<label>Ort suchen</label><div class="flex" style="flex-wrap:nowrap"><input type="text" id="cityQ" placeholder="z. B. München"><button class="btn" type="button" onclick="findCity()">Suchen</button></div>
<div id="cityRes"></div>
<label>Ortsname</label><input type="text" name="city">
<div class="row"><div><label>Breite</label><input type="text" name="lat"></div><div><label>Länge</label><input type="text" name="lon"></div></div></div>
<div class="card"><h2>Zeitzone</h2>
<label>Zeitzone</label><select id="tzsel"></select>
<input type="text" name="tz" id="tz" style="margin-top:8px;display:none" placeholder="POSIX-TZ, z. B. CET-1CEST,M3.5.0,M10.5.0/3">
<p class="hint">Die Uhrzeit kommt per Internet (NTP), Sommer-/Winterzeit wird automatisch umgestellt.</p></div>
<div class="card"><h2>Gerätename</h2>
<label>Name im Netzwerk (.local)</label><input type="text" name="host" placeholder="teddybuddy">
<p class="hint">Dashboard danach unter http://<i>name</i>.local</p></div>
<div class="card wide" id="fuelCard"><h2>Spritpreise</h2>
<div class="row"><div><label>API-Schlüssel (Tankerkönig)</label><input type="text" name="fuel_key" id="fuelKey" autocomplete="off" spellcheck="false" placeholder="z. B. 00000000-0000-0000-0000-000000000000"></div>
<div><label>Umkreis um den Standort</label><select name="fuel_rad"><option value="2">2 km</option><option value="5">5 km</option><option value="10">10 km</option><option value="15">15 km</option><option value="25">25 km</option></select></div></div>
<p class="hint" id="fuelKeyHint">Den Schlüssel gibt es kostenlos auf <a href="https://creativecommons.tankerkoenig.de" target="_blank" rel="noopener" style="color:var(--acc)">creativecommons.tankerkoenig.de</a> (Reiter „API-Key“, kommt per E-Mail). Eintragen und unten speichern.</p>
<div id="fuelBox"></div>
<div class="flex" style="margin-top:10px"><button class="btn" type="button" onclick="fuelLoad(1)">Jetzt abrufen</button><button class="btn bad" type="button" id="fuelDelBtn" onclick="fuelDel()" style="display:none">Schlüssel entfernen</button></div>
<p class="hint">Gesucht wird um den Wetter-Standort; gezeigt wird je Sorte die günstigste <b>geöffnete</b> Tankstelle. Abgerufen wird nur, solange die Folie auf dem Display steht: beim Erscheinen, wenn die Preise älter als 5 Minuten sind, und bei dauerhafter Anzeige alle 15 Minuten (leicht zufällig versetzt).
Daten: <a href="https://creativecommons.tankerkoenig.de" target="_blank" rel="noopener" style="color:var(--acc)">Tankerkönig</a>, Quelle Markttransparenzstelle für Kraftstoffe (MTS-K), Lizenz CC BY 4.0. Alle Angaben ohne Gewähr.</p></div>
</section>
<div class="savebar" id="savebar"><span>Ungespeicherte Änderungen</span><button class="btn" type="button" onclick="loadCfg()">Verwerfen</button><button class="btn pri" type="submit">Speichern</button></div>
</form>

<!-- ============ WLAN ============ -->
<section class="panel" data-p="wifi">
<div class="card"><h2>Verbindung</h2><div class="kv"><b>Verbunden mit</b><span id="w_ssid">–</span><b>Signal</b><span id="w_rssi">–</span><b>IP</b><span id="w_ip">–</span></div>
<label>Sendeleistung</label><select id="w_pow" onchange="powSave()"><option value="0">niedrig (verträgt jedes Board)</option><option value="1">mittel</option><option value="2">hoch</option></select>
<p class="hint">Bei Abbrüchen oder einem Signal unter −75 dBm eine Stufe höher probieren. Klappt die Verbindung damit nicht, sendet TeddyBuddy von selbst wieder niedrig.</p></div>
<div class="card"><h2>WLAN wechseln</h2>
<div class="flex"><button class="btn" id="scanBtn" type="button" onclick="scan()">Netze suchen</button><span class="hint" id="scanInfo"></span></div>
<div id="nets"></div>
<form id="wf"><label>SSID</label><input type="text" name="ssid" id="wssid" required><label>Passwort</label><input type="password" name="pass" id="wpass">
<div style="margin-top:12px"><button class="btn pri" type="submit">Verbinden &amp; Neustart</button></div></form></div>
</section>

<!-- ============ SYSTEM ============ -->
<section class="panel" data-p="sys">
<div class="card"><h2>Gerät</h2><div class="kv"><b>Firmware</b><span id="y_fw">–</span><b>Display</b><span id="y_oled">–</span><b>Freier Speicher</b><span id="y_heap">–</span><b>WLAN-Neuverbindungen</b><span id="y_wr">–</span><b>Laufzeit</b><span id="y_up">–</span></div></div>
<div class="card wide"><h2>Fehlerprotokoll</h2>
<p class="hint" style="margin-top:0">Warnungen und Fehler, auch über Neustarts und Stromausfälle hinweg (die letzten 30). Gleiche Meldungen werden zusammengefasst.</p>
<div class="errstats"><div><b id="e_crash">–</b><span>Abstürze</span></div><div><b id="e_wdt">–</b><span>Watchdog</span></div><div><b id="e_brown">–</b><span>Spannungs&shy;einbrüche</span></div><div><b id="e_wifi">–</b><span>WLAN-Abbrüche</span></div></div>
<div id="errBox" class="logbox"><div class="empty">Wird geladen …</div></div>
<div class="flex" style="margin-top:10px"><button class="btn" type="button" onclick="errLoad()">Aktualisieren</button><a class="btn" href="/api/log?err=1&amp;txt=1" download="teddybuddy-fehlerprotokoll.txt">Herunterladen</a><button class="btn bad" type="button" onclick="errClear()">Leeren</button></div></div>
<div class="card wide"><h2>Protokoll</h2>
<p class="hint" style="margin-top:0">Die letzten 64 Ereignisse – Start und Startgrund, WLAN, Touch-Gesten und Störimpulse, Ruhemodus, Wecker, Spruch, Updates, Anmeldefehler. Bleibt bei Neustarts erhalten, nicht aber ohne Strom.</p>
<div id="logBox" class="logbox"><div class="empty">Wird geladen …</div></div>
<div class="flex" style="margin-top:10px"><button class="btn" type="button" onclick="logLoad()">Aktualisieren</button><select id="logFilter" onchange="logLoad()" style="width:auto"><option value="0">alle Einträge</option><option value="1">nur Warnungen &amp; Fehler</option></select><a class="btn" href="/api/log?txt=1" download="teddybuddy-protokoll.txt">Herunterladen</a><button class="btn bad" type="button" onclick="logClear()">Leeren</button>
<label class="tg sw" style="margin-left:auto;gap:8px;display:flex;align-items:center"><span style="font-size:13px;color:var(--mut)">automatisch</span><input type="checkbox" id="logAuto" checked></label></div></div>
<div class="card"><h2>Zugang</h2>
<div class="kv"><b>Benutzer</b><span>admin</span><b>Passwort</b><span id="z_state">–</span></div>
<label>Neues Passwort</label><input type="password" id="z_pw" maxlength="32" autocomplete="new-password" placeholder="4 bis 32 Zeichen">
<label>Wiederholen</label><input type="password" id="z_pw2" maxlength="32" autocomplete="new-password">
<div class="flex" style="margin-top:10px"><button class="btn pri" onclick="setWebPw(0)">Passwort setzen</button><button class="btn bad" id="z_off" onclick="setWebPw(1)">Passwort entfernen</button></div>
<p class="hint">Ist ein Passwort gesetzt, fragt der Browser beim Öffnen nach Benutzer <b>admin</b> und Passwort. Skripte brauchen dann
<code>curl -u admin:PASSWORT …</code>. Passwort vergessen? 5 Sekunden auf den Touch halten öffnet das Setup-Portal, dort kannst du es neu setzen.
Hinweis: Die Anmeldung schützt vor fremdem Zugriff im Heimnetz, ist aber nicht verschlüsselt (kein HTTPS).</p></div>
<div class="card" id="o_card"><h2>Firmware-Update per WLAN</h2>
<div class="kv"><b>Installiert</b><span id="u_fw">–</span><b>Update möglich</b><span id="u_ota">–</span></div>
<div id="u_warn" class="warn" style="display:none"><b>Noch kein Update per WLAN möglich:</b> TeddyBuddy läuft mit einem Partitionsschema ohne zweiten App-Bereich (z.&nbsp;B. „Huge APP“).<br>
Einmal per USB flashen mit:<br>• <b>Board: „ESP32C3 Dev Module“</b> (der Eintrag „Nologo ESP32C3 Super Mini“ bietet das passende Schema nicht an)<br>
• <b>Partition Scheme: „Minimal SPIFFS (1.9MB APP with OTA/128KB SPIFFS)“</b><br>• USB CDC On Boot: Enabled<br>Die Einstellungen bleiben erhalten. Danach gehen alle weiteren Updates per WLAN.</div>
<div class="flex" style="margin-top:10px"><button class="btn pri" type="button" id="o_btn" onclick="onlGo()">Nach Update suchen</button><span class="hint" id="o_msg"></span></div>
<div class="bar"><i id="o_bar"></i></div>
<label class="tg"><span>Täglich nach Updates suchen</span><input type="checkbox" id="o_auto" onchange="onlAuto()"></label>
<p class="hint">Sucht auf GitHub nach einer neuen Version. Installiert wird nur, wenn du es bestätigst. <a href="https://github.com/smo0601-collab/TeddyBuddy/releases" target="_blank" rel="noopener">Was ist neu?</a></p>
<label>Oder von Hand: Update-Datei (<code>TeddyBuddy_update_v….bin</code>)</label><input type="file" id="u_file" accept=".bin">
<div id="u_pwrow" style="display:none"><label>Update-Passwort</label><input type="password" id="u_pw" autocomplete="off"></div>
<div class="flex" style="margin-top:10px"><button class="btn" id="u_btn" onclick="doUpdate()">Datei installieren</button><span class="hint" id="u_msg"></span></div>
<div class="bar"><i id="u_bar"></i></div>
<p class="hint">Die Einstellungen (WLAN, Ort, Ruhemodus …) bleiben erhalten. Während des Updates TeddyBuddy nicht ausschalten.
Auch in der Arduino IDE erscheint TeddyBuddy als Netzwerk-Port (<i>name</i>.local).</p>
<label>Update-Passwort festlegen (leer = keins)</label><div class="flex" style="flex-wrap:nowrap"><input type="password" id="u_newpw" maxlength="32" autocomplete="new-password"><button class="btn" onclick="setUpdPw()">Setzen</button></div></div>
<div class="card"><h2>Sichern &amp; Wiederherstellen</h2>
<p class="hint" style="margin-top:0">Speichert Einstellungen, eigene Sprüche, Wecker und Termine als Datei. WLAN, Passwörter und der Spritpreis-Schlüssel sind aus Sicherheitsgründen nicht dabei.</p>
<div class="flex"><button class="btn pri" type="button" onclick="bkSave()">Sicherung herunterladen</button><button class="btn" type="button" onclick="$('#bkFile').click()">Wiederherstellen …</button><input type="file" id="bkFile" accept=".json,application/json" style="display:none" onchange="bkLoad(this)"></div></div>
<div class="card"><h2>Wartung</h2>
<div class="flex"><button class="btn" onclick="if(confirm('Neu starten?'))act('/api/restart')">Neustart</button>
<button class="btn" onclick="if(confirm('WLAN-Setup-Portal öffnen? Die Verbindung zum Dashboard geht dabei evtl. verloren.'))act('/api/portal')">Setup-Portal</button>
<button class="btn bad" onclick="if(confirm('Alle Einstellungen (WLAN, Ort, Zeitzone…) löschen und neu starten?'))act('/api/reset')">Werkseinstellungen</button></div>
<p class="hint">Am Gerät: 5 Sekunden halten öffnet ebenfalls das Setup-Portal.</p></div>
<div class="card wide"><h2>HTTP-API &amp; USB-Seriell</h2>
<p class="hint" style="margin-top:0">Alle Aktionen gehen auch per HTTP (GET oder POST) – z. B. für Skripte, Stream-Deck oder Home Assistant:</p>
<pre><code id="ex"></code></pre>
<p class="hint">USB-Seriell (115200 Baud): <code>emotion heartbeat</code>, <code>text Hallo</code>, <code>show Hallo</code>, <code>speed 7</code>, <code>dim 20</code>, <code>quiet on</code>, <code>clock demo</code>, <code>help</code></p></div>
</section>

</div><footer>TeddyBuddy 🐻 · <span id="ftFw"></span></footer><div id="toast"></div>
<script>
const $=s=>document.querySelector(s),$$=s=>document.querySelectorAll(s),F=document.forms.cfg;
const FORM_TABS=['disp','quiet','place'];
const EMO=[['neutral','😐','Neutral'],['cute','😊','Fröhlich'],['laugh','😆','Lachen'],['love','😍','Verliebt'],['heartbeat','💓','Pochendes Herz'],
['anime_love','💕','Anime-Love'],['mini_love','💗','Herzchen'],['kissou','😘','Küsschen'],['star','🤩','Begeistert'],['surprised','😮','Überrascht'],
['confused','🤔','Verwirrt'],['uh','🥴','Uh (wackelig)'],['dizzy','😵','Schwindelig'],['serious','😑','Ernst'],['angry','😠','Wütend'],['fire','🔥','Feuer'],
['sad','🙁','Traurig'],['crying','😢','Weinen'],['sleepy','😴','Müde'],['left','👈','Blick links'],['right','👉','Blick rechts']];
const TZ=[['CET-1CEST,M3.5.0,M10.5.0/3','Deutschland / Österreich / Schweiz (MEZ)'],['GMT0BST,M3.5.0/1,M10.5.0','Großbritannien (GMT/BST)'],['WET0WEST,M3.5.0/1,M10.5.0','Portugal (WEZ)'],['EET-2EEST,M3.5.0/3,M10.5.0/4','Osteuropa (OEZ)'],['MSK-3','Moskau (UTC+3)'],['<+03>-3','Türkei (UTC+3)'],['GST-4','VAE / Golf (UTC+4)'],['IST-5:30','Indien (UTC+5:30)'],['ICT-7','Thailand / Vietnam (UTC+7)'],['CST-8','China (UTC+8)'],['JST-9','Japan (UTC+9)'],['AEST-10AEDT,M10.1.0,M4.1.0/3','Australien Ost'],['NZST-12NZDT,M9.5.0,M4.1.0/3','Neuseeland'],['EST5EDT,M3.2.0,M11.1.0','USA Ost'],['CST6CDT,M3.2.0,M11.1.0','USA Zentral'],['MST7MDT,M3.2.0,M11.1.0','USA Mountain'],['PST8PDT,M3.2.0,M11.1.0','USA Pazifik'],['<-03>3','Brasilien / Argentinien (UTC-3)'],['UTC0','UTC'],['custom','Eigene (POSIX-String)…']];
let dirty=false,isQuiet=false,lastRing='';
function toast(t,e){const x=$('#toast');x.textContent=t;x.className='show'+(e?' err':'');clearTimeout(x._t);x._t=setTimeout(()=>x.className='',2000)}
async function act(u,quiet){try{const r=await fetch(u,{method:'POST',cache:'no-store'});if(!quiet)toast(r.ok?'OK':'Fehler '+r.status,!r.ok);setTimeout(poll,300);return r}catch(e){toast('Keine Verbindung',1)}}
function emo(k){act('/api/emotion?name='+k+'&ms='+$('#emoMs').value)}

// ---- Automatischer Wechsel ----
const FW_EMO=['neutral','serious','sleepy','crying','sad','cute','kissou','mini_love','anime_love','fire','angry','left','right','love','heartbeat','surprised','dizzy','laugh','star','confused','uh'];
const face=k=>'<span class="fc" style="background-position:0 '+(FW_EMO.indexOf(k)*100/(FW_EMO.length-1))+'%"></span>';
const CY_NAMES=['Aus','Durchlauf','Im Leerlauf'];let cyMask=0xFFFFFFFF>>>0,cyCur=0;
function cyBuild(){const box=$('#cyList');box.innerHTML='';EMO.forEach(([k,i,n])=>{const idx=FW_EMO.indexOf(k);if(idx<0)return;
 const l=document.createElement('label');l.className='ck';const on=(cyMask>>>idx)&1;if(!on)l.classList.add('off');
 l.innerHTML='<input type="checkbox"'+(on?' checked':'')+'>'+face(k)+n;const c=l.querySelector('input');
 c.onchange=()=>{cyMask=(c.checked?(cyMask|(1<<idx)):(cyMask&~(1<<idx)))>>>0;l.classList.toggle('off',!c.checked)};box.appendChild(l)})}
function cyAll(v){cyMask=v?0xFFFFFFFF>>>0:0;cyBuild()}
function cyFill(s){cyMask=(s.emo_mask>>>0);$('#cyMode').value=s.cycle_mode;$('#cyOrder').value=s.cycle_order;$('#cySec').value=s.cycle_sec;cySecV.textContent=s.cycle_sec+' s';cyLabel();cyBuild();plateMark()}
function cyLabel(){$('#cySecL').textContent=$('#cyMode').value==='2'?'Pause im Leerlauf':'Wechsel alle'}
$('#cyMode').onchange=cyLabel;
async function cySave(){if(!cyMask&&$('#cyMode').value!=='0'){toast('Bitte mindestens eine Emotion wählen',1);return}
 const p=new URLSearchParams({cycle_mode:$('#cyMode').value,cycle_order:$('#cyOrder').value,cycle_sec:$('#cySec').value,emo_mask:String(cyMask>>>0)});
 try{const j=await (await fetch('/api/settings',{method:'POST',body:p})).json();toast(j.ok?('Auto-Wechsel: '+CY_NAMES[$('#cyMode').value]):'Fehler',!j.ok);plateMark();poll()}catch(e){toast('Fehler',1)}}
// Bauchplatten: jede bringt ihre eigene Auswahl an Launen mit
const PLATES=[['Herz','💜','heartbeat',['love','heartbeat','mini_love','anime_love','kissou','cute']],['Regenbogen','🌈','star',['cute','laugh','star','surprised','love','left','right']],
['Sonne','☀️','laugh',['cute','laugh','star','neutral']],['Kleeblatt','🍀','cute',['cute','star','surprised','laugh','confused']],
['Mond','🌙','sleepy',['sleepy','neutral','cute','left','right']],['Blitz','⚡','fire',['serious','angry','fire','surprised','dizzy','star']]];
PLATES.forEach(([n,i,first,list])=>{const b=document.createElement('button');b.className='btn';b.type='button';b.innerHTML='<i>'+i+'</i>'+n;b.onclick=()=>plateSet(n,first,list);$('#plates').appendChild(b)});
const plateMask=l=>l.reduce((m,k)=>(m|(1<<FW_EMO.indexOf(k)))>>>0,0);
function plateMark(){[...$('#plates').children].forEach((b,i)=>b.classList.toggle('on',$('#cyMode').value==='2'&&(cyMask>>>0)===plateMask(PLATES[i][3])))}
async function plateSet(n,first,list){const j=await plPost('/api/settings',{cycle_mode:2,cycle_order:1,emo_mask:String(plateMask(list))});if(!j.ok)return;
 cyMask=plateMask(list);$('#cyMode').value='2';$('#cyOrder').value='1';cyLabel();cyBuild();plateMark();act('/api/emotion?name='+first+'&ms=5000',1);toast('Bauchplatte: '+n)}
async function cyToggle(){const r=await act('/api/cycle?mode='+(cyCur?'off':'run'),1);if(r&&r.ok){const j=await r.json();toast(j.cycle?'Durchlauf läuft':'Durchlauf aus');$('#cyMode').value=j.cycle;cyLabel()}}

// ---- Wecker & Termine ----
const DAYS=['Mo','Di','Mi','Do','Fr','Sa','So'],REP=['einmalig','täglich','wöchentlich','monatlich','jährlich'];
let PL={alarms:[],events:[],sounds:[]},edI=-1,edDays=0;
const esc=t=>String(t).replace(/[&<>"]/g,c=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;'}[c]));
const emoName=k=>{const e=EMO.find(x=>x[0]===k);return e?e[1]+' '+e[2]:k};
function daysText(d){if(!d)return'einmalig';if(d===127)return'täglich';if(d===31)return'Mo–Fr';if(d===96)return'Sa + So';return DAYS.filter((x,i)=>d>>i&1).join(', ')}
function leadText(v){const o=$('#e_lead').querySelector('[value="'+v+'"]');return o?o.textContent:v+' min vorher'}
function fmtDate(s){const p=s.split('-');return p[2]+'.'+p[1]+'.'+p[0]}
function plRow(on,tm,sub,title,info,click,tog,test){const r=document.createElement('div');r.className='pl'+(on?'':' off');
 r.innerHTML='<div class="tm">'+tm+(sub?'<small>'+sub+'</small>':'')+'</div><div class="tx"><b>'+esc(title)+'</b>'+info.map(x=>'<small>'+x+'</small>').join('')+'</div><button class="btn tb" type="button" title="Jetzt testen">▶<span> Test</span></button><label class="tg sw"><input type="checkbox"'+(on?' checked':'')+'></label>';
 r.querySelector('.tb').onclick=test;r.querySelector('.tx').onclick=click;r.querySelector('input').onchange=e=>tog(e.target.checked);return r}
function plRender(){const al=$('#alList'),ev=$('#evList');al.innerHTML='';ev.innerHTML='';
 PL.alarms.forEach(a=>{const sn=PL.snooze&&PL.snooze_idx===a.i;
  al.appendChild(plRow(a.en,a.time,'',a.label||'Wecker',[esc(daysText(a.days))+' · '+esc(PL.sounds[a.snd]),sn?'⏸ schlummert bis '+PL.snooze:(a.en?(a.next?'nächster: '+esc(a.next):''):'aus')],
   ()=>alEdit(a.i),v=>plQuick('alarm',a.i,v),()=>plTestRow('alarm',a.i)))});
 PL.events.forEach(e=>{const past=e.en&&!e.next;
  ev.appendChild(plRow(e.en&&!past,e.time,fmtDate(e.date).slice(0,6),e.label||'Termin',[REP[e.rep]+(e.lead?' · '+leadText(e.lead):''),e.en?(past?'vorbei':'nächster: '+esc(e.next)):'aus'],
   ()=>evEdit(e.i),v=>plQuick('event',e.i,v),()=>plTestRow('event',e.i)))});
 if(!PL.alarms.length)al.innerHTML='<div class="empty">Noch kein Wecker.</div>';
 if(!PL.events.length)ev.innerHTML='<div class="empty">Noch keine Termine.</div>';
 $('#alCnt').textContent=PL.alarms.length+' / '+PL.max_alarms;$('#evCnt').textContent=PL.events.length+' / '+PL.max_events;
 $('#alAdd').disabled=PL.alarms.length>=PL.max_alarms;$('#evAdd').disabled=PL.events.length>=PL.max_events;
 $('#plTime').style.display=PL.time_ok?'none':''}
async function plLoad(){try{PL=await (await fetch('/api/alarms',{cache:'no-store'})).json();
 for(const id of ['a_snd','e_snd']){const s=$('#'+id),v=s.value;if(s.options.length!==PL.sounds.length){s.innerHTML='';PL.sounds.forEach((n,i)=>{const o=document.createElement('option');o.value=i;o.textContent=n;s.appendChild(o)});if(v)s.value=v}}
 plRender()}catch(e){}}
async function plPost(u,p){try{const r=await fetch(u,{method:'POST',body:new URLSearchParams(p)});const j=await r.json();if(!j.ok)toast(j.err||'Fehler',1);return j}catch(e){toast('Keine Verbindung',1);return{}}}
async function plQuick(k,i,v){const j=await plPost('/api/'+k+'/set',{i,en:v?1:0});if(j.ok)toast(v?'Aktiviert':'Ausgeschaltet');plLoad();poll()}
function emoFill(id){const s=$('#'+id);if(s.options.length)return;EMO.forEach(([k,i,n])=>{const o=document.createElement('option');o.value=k;o.textContent=i+' '+n;s.appendChild(o)})}
function dayBtns(){const b=$('#a_days');b.innerHTML='';DAYS.forEach((d,i)=>{const x=document.createElement('button');x.type='button';x.className='btn'+(edDays>>i&1?' on':'');x.textContent=d;
 x.onclick=()=>{edDays^=1<<i;dayBtns()};b.appendChild(x)});$('#a_dayHint').textContent=edDays?'':'Einmalig: klingelt beim nächsten Mal und schaltet sich danach aus.'}
function setDays(v){edDays=v;dayBtns()}
function dlgClose(){$$('.modal').forEach(m=>m.classList.remove('open'));sndStop(1)}
function alEdit(i){emoFill('a_emo');edI=i;const a=i>=0?PL.alarms.find(x=>x.i===i):{time:'07:00',label:'',days:31,emo:'cute',snd:3,snooze:5,vibe:true,en:true};
 $('#alTitle').textContent=i>=0?'Wecker bearbeiten':'Neuer Wecker';$('#a_time').value=a.time;$('#a_label').value=a.label;edDays=a.days;dayBtns();
 $('#a_emo').value=a.emo;$('#a_snd').value=a.snd;$('#a_snooze').value=a.snooze;$('#a_vibe').checked=a.vibe;$('#a_en').checked=a.en;
 $('#a_del').style.display=i>=0?'':'none';$('#alDlg').classList.add('open');$('#a_time').focus()}
function evEdit(i){emoFill('e_emo');edI=i;const n=new Date(),dd=n.getFullYear()+'-'+String(n.getMonth()+1).padStart(2,'0')+'-'+String(n.getDate()).padStart(2,'0');
 const e=i>=0?PL.events.find(x=>x.i===i):{label:'',date:dd,time:'12:00',rep:0,lead:15,emo:'star',snd:2,vibe:true,en:true};
 $('#evTitle').textContent=i>=0?'Termin bearbeiten':'Neuer Termin';$('#e_label').value=e.label;$('#e_date').value=e.date;$('#e_time').value=e.time;
 $('#e_rep').value=e.rep;$('#e_lead').value=e.lead;$('#e_emo').value=e.emo;$('#e_snd').value=e.snd;$('#e_vibe').checked=e.vibe;$('#e_en').checked=e.en;
 $('#e_del').style.display=i>=0?'':'none';$('#evDlg').classList.add('open');$('#e_label').focus()}
const alForm=()=>({i:edI,time:$('#a_time').value,label:$('#a_label').value.trim(),days:edDays,emo:$('#a_emo').value,snd:$('#a_snd').value,snooze:$('#a_snooze').value,vibe:$('#a_vibe').checked?1:0,en:$('#a_en').checked?1:0});
const evForm=()=>({i:edI,label:$('#e_label').value.trim(),date:$('#e_date').value,time:$('#e_time').value,rep:$('#e_rep').value,lead:$('#e_lead').value,emo:$('#e_emo').value,snd:$('#e_snd').value,vibe:$('#e_vibe').checked?1:0,en:$('#e_en').checked?1:0});
async function alSave(){if(!$('#a_time').value){toast('Bitte Uhrzeit eingeben',1);return}
 const j=await plPost('/api/alarm/set',alForm());
 if(j.ok){dlgClose();toast('Wecker gespeichert');await plLoad();poll()}}
async function evSave(){if(!$('#e_date').value||!$('#e_time').value){toast('Bitte Datum und Uhrzeit eingeben',1);return}
 const j=await plPost('/api/event/set',evForm());
 if(j.ok){dlgClose();toast('Termin gespeichert');await plLoad();poll()}}
async function alDel(){if(!confirm('Wecker löschen?'))return;const j=await plPost('/api/alarm/del',{i:edI});if(j.ok){dlgClose();toast('Gelöscht');plLoad();poll()}}
async function evDel(){if(!confirm('Termin löschen?'))return;const j=await plPost('/api/event/del',{i:edI});if(j.ok){dlgClose();toast('Gelöscht');plLoad();poll()}}
// Testen im Editor: mit den gerade eingestellten Werten, ohne zu speichern (Editor bleibt offen)
let testOn=false;
function testBtns(){$$('#a_test,#e_test').forEach(b=>{b.textContent=testOn?'■ Test beenden':'Testen';b.classList.toggle('on',testOn)})}
async function plTest(k){if(testOn){await ringAct('stop');testOn=false;testBtns();return}
 const p=k==='alarm'?alForm():evForm();if(p.i<0)delete p.i;sndStop(1);
 const j=await plPost('/api/'+k+'/test',p);if(j.ok){testOn=true;testBtns();toast('Test läuft: am Gerät tippen oder „Test beenden“');setTimeout(poll,300)}}
async function plTestRow(k,i){const j=await plPost('/api/'+k+'/test',{i});if(j.ok){toast('Test läuft: am Gerät tippen oder oben „Test beenden“');setTimeout(poll,300)}}
function sndPlay(id){fetch('/api/sound?id='+$('#'+id).value,{method:'POST'}).then(r=>r.json()).then(j=>{if(!j.ok)toast(j.err||'Fehler',1)}).catch(()=>toast('Keine Verbindung',1))}
function sndStop(q){fetch('/api/sound?stop=1',{method:'POST'}).catch(()=>{})}
async function plSet(k,v){const j=await plPost('/api/settings',{[k]:v});if(j.ok)toast('Gespeichert')}
async function ringAct(a){await act('/api/alarm/'+a,1);toast(a==='stop'?'Ausgeschaltet':'Schlummern');plLoad()}
document.addEventListener('keydown',e=>{if(e.key==='Escape')dlgClose()});

// ---- Uhr-Design ----
const CK_DESC=['Pac-Man rennt ums Bild und frisst kurz vor dem Minutenwechsel genau die Ziffer, die sich ändert. Ein Geist läuft hinterher.',
 'Die alten Blöcke fallen herunter, die neuen stapeln sich Reihe für Reihe auf. Zur vollen Minute wird unten eine Reihe abgeräumt.',
 'Eine Schlange jagt am Rand Äpfel. Zum Minutenwechsel frisst sie die alte Ziffer auf und zeichnet die neue Punkt für Punkt.',
 'Sterne funkeln, eine Untertasse fliegt vorbei. Das Raumschiff schießt die alte Ziffer ab, die neue wird hereingebeamt.',
 'Eine Katze spaziert auf dem Tisch herum, schubst die alte Ziffer herunter und staunt, wenn die neue herunterhüpft.',
 'Klassische Klappzahlen-Uhr mit Datum und Sekundenbalken. Zur vollen Minute klappt die Zahl um.',
 'Zwei Schläger spielen Ping-Pong, oben steht die Uhrzeit wie ein Spielstand. Wechselt die Minute, verpasst einer den Ball.',
 'Jede Stunde kommt ein anderes Design an die Reihe.',
 'Segment-Uhr als Baustelle: Bauarbeiter kommen mit Leitern, nehmen vor dem Minutenwechsel die alten Segmente ab und hängen danach die neuen auf. Zwischendurch machen sie Kaffeepause.'];
function ckInfo(){$('#ckDesc').textContent=CK_DESC[+$('#ckSel').value]||''}
function ckDemo(){fetch('/api/clock/demo?style='+$('#ckSel').value,{method:'POST'}).then(()=>toast(dirty?'Vorschau läuft – zum Übernehmen speichern':'Läuft auf dem Display')).catch(()=>toast('Keine Verbindung',1))}

// ---- Spruch des Tages ----
let spListSaved='';
function spFill(s){$('#spOn').checked=!!s.sp_on;$('#spFrom').value=s.sp_from||'07:00';$('#spTo').value=s.sp_to||'20:00';$('#spEvery').value=s.sp_every??60;$('#spMode').value=s.sp_mode??0;
 if(document.activeElement!==$('#spList')){$('#spList').value=s.sp_list||'';spListSaved=s.sp_list||''}if(s.sp_list)$('#spOwn').open=true;spToday()}
async function spToday(){try{const j=await (await fetch('/api/spruch',{cache:'no-store'})).json();$('#spText').textContent=j.text||'(Uhrzeit noch nicht bekannt)';$('#spNext').textContent=j.status||'';
 $('#spSrc').textContent=($('#spMode').value==='2'?'Zuletzt gezeigt':'Heute')+(j.source==='eingebaut'?'':' · aus deiner Liste')}catch(e){}}
async function spSave(list,toggle){const p={sp_on:$('#spOn').checked?1:0,sp_from:$('#spFrom').value||'07:00',sp_to:$('#spTo').value||'20:00',sp_every:$('#spEvery').value,sp_mode:$('#spMode').value};
 if(list)p.sp_list=$('#spList').value;
 try{const j=await (await fetch('/api/settings',{method:'POST',body:new URLSearchParams(p)})).json();if(!j.ok){toast('Fehler',1);return}
  if(list)spListSaved=$('#spList').value;toast(list?'Eigene Sprüche gespeichert':toggle?($('#spOn').checked?'Spruch des Tages an':'Spruch des Tages aus'):'Gespeichert');spToday()}catch(e){toast('Keine Verbindung',1)}}
async function spShowNow(){try{const j=await (await fetch('/api/spruch?show=1',{method:'POST'})).json();toast(j.text?'Läuft auf dem Display':'Uhrzeit noch nicht bekannt',!j.text);if(j.text){$('#spText').textContent=j.text}}catch(e){toast('Keine Verbindung',1)}}

async function powSave(){try{const j=await (await fetch('/api/settings',{method:'POST',body:new URLSearchParams({tx_pow:$('#w_pow').value})})).json();toast(j.ok?'Sendeleistung gespeichert':'Fehler',!j.ok)}catch(e){toast('Keine Verbindung',1)}}
setInterval(()=>{if(curTab()==='text'&&!document.hidden)spToday()},15000);
// ---- Protokoll ----
const LV=['','⚠','✖'];
function logRows(list,withCount){if(!list.length)return '<div class="empty" style="padding:6px 12px">Keine Einträge.</div>';
 return list.map(e=>{const m=esc(e.m).replace(/^\[([^\]]+)\]/,'<b>$1</b>');return '<div class="lr l'+(e.l||0)+(/^\[Start\]/.test(e.m)?' st':'')+(e.l?' lx':'')+'" title="'+esc(e.m)+'"><span class="lt">'+esc(e.t)+'</span><span class="lv">'+(LV[e.l]||'')+'</span><span class="lm">'+m+'</span>'+(withCount&&e.n>1?' <span class="ln">'+e.n+'×</span>':'')+'</div>'}).join('')}
// Was bedeutet der Eintrag, was hilft?
const EHELP=[[/nicht zu hören/,'Der Router war nicht mehr zu empfangen. Näher an den Router stellen oder unter WLAN die Sendeleistung erhöhen.'],
[/Funkstille/,'Der Router hat die Verbindung getrennt. Meist ist der Empfang schwach.'],
[/Passwort falsch\?/,'WLAN-Passwort prüfen.'],[/WLAN nicht gefunden/,'Der Router ist aus, außer Reichweite oder sendet nur 5 GHz. Gebraucht wird 2,4 GHz.'],
[/wieder verbunden|klappt wieder|jetzt da/,'Erledigt, nichts zu tun.'],[/kein Netz \(DNS\)/,'Mit dem Router verbunden, aber ohne Internet.'],
[/^\[WLAN\]/,'WLAN-Störung. TeddyBuddy verbindet sich selbst neu.'],
[/^\[Wetter\]/,'Der Wetterdienst war nicht erreichbar. Wird jede Minute neu versucht.'],[/Schlüssel ungültig/,'Den API-Schlüssel von Tankerkönig prüfen.'],[/^\[Sprit\]/,'Die Spritpreise waren nicht abrufbar.'],
[/^\[Zugang\]/,'Jemand mit dieser Adresse hat ein falsches Dashboard-Passwort geschickt. Oft ist es ein Browser mit altem gespeichertem Passwort.'],
[/^\[Touch\]/,'Kurze Störung am Touch-Sensor, wurde ignoriert. Bei vielen Einträgen das Kabel prüfen.'],
[/Spannungseinbruch/,'Die Stromversorgung ist zu schwach. Anderes Netzteil oder kürzeres USB-Kabel probieren.'],
[/^\[Start\].*(Absturz|Watchdog)/,'Unerwarteter Neustart. Die Zeilen mit „Absturz“ darüber zeigen, was los war.'],
[/^\[Absturz\] [ABC] /,'Programmadressen für die Fehlersuche. Bitte mitschicken.'],
[/^\[Speicher\]/,'Der Arbeitsspeicher wird knapp.'],[/^\[OLED\]/,'Das Display hat ausgesetzt. Kabel und Stecker prüfen.'],
[/^\[Zeit\]/,'Ohne Internet gibt es keine Uhrzeit.'],[/^\[Spruch\]/,'Der Spruch konnte zu dieser Zeit nicht laufen, der Grund steht dabei.'],[/^\[Update\]/,'Das Update hat nicht geklappt, die alte Version läuft weiter.']];
function errRows(l){return l.map(e=>{const h=EHELP.find(x=>x[0].test(e.m));return '<div class="lr lrE l'+(e.l||0)+'"><span class="lt">'+esc(e.t)+'</span><span class="lv">'+(LV[e.l]||'✓')+'</span><span class="lm">'+esc(e.m).replace(/^\[([^\]]+)\]/,'<b>$1</b>')+(e.n>1?' <span class="ln">'+e.n+'×'+(e.t0?', zuerst '+esc(e.t0):'')+'</span>':'')+(h?'<small class="hp">'+h[1]+'</small>':'')+(e.c?'<small>'+esc(e.c)+'</small>':'')+'</span></div>'}).join('')}
async function logLoad(){try{const j=await (await fetch('/api/log',{cache:'no-store'})).json();let l=j.entries||[];if($('#logFilter').value==='1')l=l.filter(e=>e.l>0);$('#logBox').innerHTML=logRows(l,0)}catch(e){}}
async function errLoad(){try{const j=await (await fetch('/api/log?err=1',{cache:'no-store'})).json();
 $('#e_crash').textContent=j.crash;$('#e_wdt').textContent=j.wdt;$('#e_brown').textContent=j.brown;$('#e_wifi').textContent=j.wifi;
 $('#errBox').innerHTML=j.entries&&j.entries.length?errRows(j.entries):'<div class="empty" style="padding:6px 12px">Keine Warnungen oder Fehler gespeichert. 👍</div>'}catch(e){}}
async function errClear(){if(!confirm('Fehlerprotokoll und Zähler leeren?'))return;await fetch('/api/log?err=1&clear=1',{method:'POST'});toast('Fehlerprotokoll geleert');errLoad();logLoad()}
async function logClear(){if(!confirm('Protokoll leeren?'))return;await fetch('/api/log?clear=1',{method:'POST'});toast('Protokoll geleert');logLoad()}
setInterval(()=>{if(curTab()==='sys'&&$('#logAuto').checked&&!document.hidden){logLoad();errLoad()}},5000);

// ---- Spritpreise ----
function fPrice(p,html){if(!p)return'–';const t=Math.round(p*1000),a=Math.floor(t/1000)+','+String(Math.floor(t/10)%100).padStart(2,'0'),b=t%10;return html?a+'<sup>'+b+'</sup>':a+b}
async function fuelLoad(refresh){const box=$('#fuelBox');try{const j=await (await fetch('/api/fuel'+(refresh?'?refresh=1':''),{cache:'no-store'})).json();
 if(!j.key){box.innerHTML='<div class="empty">Noch kein API-Schlüssel eingetragen.</div>';return}
 if(refresh){toast('Wird abgerufen …');setTimeout(()=>fuelLoad(0),5000)}
 if(!j.valid){box.innerHTML='<div class="empty">'+(j.busy||refresh?'Preise werden geladen …':j.err?'Abruf fehlgeschlagen: '+esc(j.err):'Noch keine Preise. Sie werden abgerufen, sobald die Folie „Spritpreise“ auf dem Display erscheint – oder jetzt mit „Jetzt abrufen“.')+'</div>';return}
 const km=v=>String(v).replace('.',',')+' km',best=(t,b)=>'<div><small>'+t+' – günstigste geöffnete</small>'+(b?'<b>'+fPrice(b.p,1)+'</b><span>'+esc(b.name)+' · '+km(b.dist)+'</span>':'<b>–</b><span>keine geöffnete Tankstelle</span>')+'</div>';
 const age=j.age<90?'gerade eben':'vor '+Math.round(j.age/60)+' min';
 let h='<div class="fbest">'+best('Super E5',j.e5)+best('Super E10',j.e10)+'</div><p class="hint" style="margin:0 0 8px">'+j.total+' Tankstellen im Umkreis von '+j.rad+' km, '+j.open+' geöffnet · abgerufen '+age+(j.err?' · letzter Abruf fehlgeschlagen: '+esc(j.err):'')+'</p>';
 if(j.stations.length){h+='<table class="ftab"><tr><th>Tankstelle (die nächsten)</th><th class="n">km</th><th class="n">E5</th><th class="n">E10</th></tr>'+j.stations.map(s=>{const b5=j.e5&&s.open&&Math.abs(s.e5-j.e5.p)<5e-4,b10=j.e10&&s.open&&Math.abs(s.e10-j.e10.p)<5e-4;
   return '<tr class="'+(s.open?'':'zu')+'"><td>'+esc(s.name)+(s.open?'':' <small>(zu)</small>')+'</td><td class="n">'+String(s.dist).replace('.',',')+'</td><td class="n'+(b5?' best':'')+'">'+fPrice(s.e5)+'</td><td class="n'+(b10?' best':'')+'">'+fPrice(s.e10)+'</td></tr>'}).join('')+'</table>'}
 box.innerHTML=h}catch(e){box.innerHTML='<div class="empty">Keine Verbindung zum Gerät.</div>'}}
async function fuelDel(){if(!confirm('API-Schlüssel entfernen? Die Spritpreise werden dann nicht mehr abgerufen.'))return;
 await fetch('/api/settings',{method:'POST',body:new URLSearchParams({fuel_key:'-'})});toast('Schlüssel entfernt');loadCfg();fuelLoad(0)}

// ---- Sichern & Wiederherstellen ----
const BK_SKIP=['ssid','web_pw','host','fuel_key_set','fuel_key_end','oled'];
async function bkSave(){try{const s=await (await fetch('/api/settings',{cache:'no-store'})).json(),p=await (await fetch('/api/alarms',{cache:'no-store'})).json();
 BK_SKIP.forEach(k=>delete s[k]);const o={typ:'TeddyBuddy-Sicherung',version:1,settings:s,alarms:p.alarms,events:p.events};
 const a=document.createElement('a');a.href=URL.createObjectURL(new Blob([JSON.stringify(o,null,1)],{type:'application/json'}));a.download='teddybuddy-sicherung-'+new Date().toISOString().slice(0,10)+'.json';a.click();setTimeout(()=>URL.revokeObjectURL(a.href),5000)}catch(e){toast('Keine Verbindung',1)}}
async function bkLoad(inp){const f=inp.files[0];inp.value='';if(!f)return;let o;try{o=JSON.parse(await f.text())}catch(e){}
 if(!o||o.typ!=='TeddyBuddy-Sicherung'||!o.settings){toast('Das ist keine TeddyBuddy-Sicherung',1);return}
 const al=o.alarms||[],ev=o.events||[];
 if(!confirm('Sicherung einspielen? Einstellungen sowie alle jetzigen Wecker und Termine werden ersetzt ('+al.length+' Wecker, '+ev.length+' Termine in der Datei).'))return;
 const st={};for(const k in o.settings)if(!BK_SKIP.includes(k))st[k]=o.settings[k];
 let ok=(await plPost('/api/settings',st)).ok;if(!ok){toast('Wiederherstellen fehlgeschlagen',1);return}
 const post=async(u,p)=>{const j=await plPost(u,p);if(!j.ok)ok=false;return j.ok};
 await plLoad();for(const [k,cur,neu] of [['alarm',PL.alarms.length,al],['event',PL.events.length,ev]]){for(let i=cur-1;i>=0&&ok;i--)await post('/api/'+k+'/del',{i});
  for(const e of neu){if(!ok)break;const q={...e};delete q.i;delete q.next;await post('/api/'+k+'/set',q)}}
 await loadCfg();plLoad();poll();toast(ok?'Sicherung eingespielt':'Nur teilweise eingespielt',!ok)}

// ---- Live-Bild ----
let liveBusy=false;
async function live(){if(liveBusy||document.hidden||curTab()!=='start'||updBusy)return;liveBusy=true;
 try{const r=await fetch('/api/screen',{cache:'no-store'}),b=new Uint8Array(await r.arrayBuffer());if(r.ok&&b.length===1024){const c=$('#live').getContext('2d'),m=c.createImageData(128,64);
  for(let y=0;y<64;y++)for(let x=0;x<128;x++){const o=(y*128+x)*4,v=b[(y>>3)*128+x]>>(y&7)&1;m.data[o]=v?110:16;m.data[o+1]=v?230:19;m.data[o+2]=v?245:29;m.data[o+3]=255}c.putImageData(m,0,0)}}catch(e){}
 liveBusy=false}
setInterval(live,250);

// ---- Tabs ----
function showTab(t){if(!$('.tab[data-t="'+t+'"]'))t='start';
 $$('.tab').forEach(b=>b.classList.toggle('on',b.dataset.t===t));$$('.panel').forEach(p=>p.classList.toggle('on',p.dataset.p===t));
 $('#savebar').classList.toggle('show',dirty&&FORM_TABS.includes(t));if(location.hash!=='#'+t)history.replaceState(null,'','#'+t);if(t==='plan')plLoad();if(t==='sys'){logLoad();errLoad()}if(t==='place')fuelLoad(0)}
$$('.tab').forEach(b=>b.onclick=()=>showTab(b.dataset.t));
function curTab(){return(location.hash||'#start').slice(1)}
function setDirty(v){dirty=v;$('#savebar').classList.toggle('show',v&&FORM_TABS.includes(curTab()))}
F.addEventListener('input',()=>setDirty(true));F.addEventListener('change',()=>setDirty(true));

EMO.forEach(([k,i,n])=>{const b=document.createElement('button');b.className='btn';b.innerHTML=face(k)+n;b.onclick=()=>emo(k);$('#emos').appendChild(b)});
TZ.forEach(([v,n])=>{const o=document.createElement('option');o.value=v;o.textContent=n;$('#tzsel').appendChild(o)});
$('#tzsel').onchange=()=>{const v=$('#tzsel').value;if(v==='custom'){$('#tz').style.display=''}else{$('#tz').style.display='none';$('#tz').value=v}setDirty(true)};

// ---- Text ----
function sendText(kind){const t=$('#mq').value.trim();if(!t){toast('Bitte Text eingeben',1);return}
 let m=$('#mqMode').value,ms='';if(m==='static0'){m='static';ms='&ms=0'}
 act('/api/'+kind+'?mode='+m+ms+'&speed='+$('#mqSpeed').value+'&text='+encodeURIComponent(t))}
function quickText(){const t=$('#qt').value.trim();if(!t){toast('Bitte Text eingeben',1);return}act('/api/text?mode=static&ms=0&text='+encodeURIComponent(t))}
let spT=0;function speedLive(v){spV.textContent=v;clearTimeout(spT);spT=setTimeout(()=>fetch('/api/settings',{method:'POST',body:new URLSearchParams({mq_speed:v})}).catch(()=>{}),250)}

// ---- Helligkeit / Ruhemodus ----
let dimT=0;
function dimLive(v,save){lbV.textContent=v+' %';clearTimeout(dimT);dimT=setTimeout(()=>{fetch('/api/dim?level='+v+(save?'&save=1':''),{method:'POST'}).catch(()=>{});
 const f=isQuiet?F.quiet_bright:F.bright;if(f&&!dirty){f.value=v;(isQuiet?qbV:brV).textContent=v+' %'}},save?0:120)}
function dimSet(v){$('#liveBr').value=v;dimLive(v,1);toast('Helligkeit '+v+' %')}
async function quiet(st){const r=await act('/api/quiet?state='+st,1);if(r&&r.ok){const j=await r.json();toast(j.quiet?'Ruhemodus an':'Ruhemodus aus')}}

// ---- Status ----
function up(s){const d=Math.floor(s/86400),h=Math.floor(s%86400/3600),m=Math.floor(s%3600/60);return(d?d+'d ':'')+h+'h '+m+'m'}
async function poll(){try{const s=await (await fetch('/api/status',{cache:'no-store'})).json();
 $('#dot').className='dot on';$('#title').textContent=s.name;$('#ftFw').textContent='Firmware '+s.fw;$('#subline').textContent=s.host+'.local · '+s.ip;
 $('#newFw').style.display=s.new_fw?'':'none';$('#newFwV').textContent=s.new_fw?'v'+s.new_fw:'';if(!updBusy&&s.new_fw)onlNew(s.new_fw);
 $('#noOled').style.display=s.oled_ok===false?'':'none';$('#s_mode').textContent=s.mode;$('#s_emo').textContent=(EMO.find(e=>e[0]===s.emotion)||[0,0,s.emotion])[2];$('#s_time').textContent=s.time||'nicht synchronisiert';
 fcShow(s.forecast||[]);$('#s_fest').textContent=s.fest||'heute keiner';
 $('#s_wx').textContent=s.wx?(s.wx.temp.toFixed(1)+' °C · '+s.wx.text+' · '+s.city):'noch keine Daten';
 isQuiet=!!s.quiet;$('#s_quiet').textContent=(s.quiet?'aktiv':'aus')+(s.quiet_mode==='auto'?' (Zeitplan)':' (manuell)');$('#s_br').textContent=s.bright+' %';
 ['on','off','auto'].forEach(k=>{$('#q_'+k).classList.toggle('on',s.quiet_mode===k);$('#q2_'+k).classList.toggle('on',s.quiet_mode===k)});
 if(document.activeElement!==$('#liveBr')){$('#liveBr').value=s.bright;lbV.textContent=s.bright+' %'}
 $('#brHint').textContent=s.quiet?'Ruhemodus aktiv – der Regler ändert die Ruhemodus-Helligkeit.':'Der Regler ändert die normale Helligkeit und wirkt sofort.';
 $('#s_al').textContent=s.next_alarm||'keiner';
 {const t=!!(s.ringing&&s.ring_test);if(t!==testOn){testOn=t;testBtns()}}
 const rb=$('#ringBar');rb.classList.toggle('open',!!s.ringing);if(s.ringing){const t=!!s.ring_test;$('#ringTxt').textContent=(t?'Test · ':'')+(s.ringing==='alarm'?'⏰ Wecker klingelt':'📅 Termin-Erinnerung')+(PL.ring_label?': '+PL.ring_label:'');
  $('#ringSn').style.display=s.ringing==='alarm'&&!t?'':'none';$('#ringOff').textContent=t?'Test beenden':'Ausschalten'}
 if(s.ringing!==lastRing){lastRing=s.ringing;plLoad().then(()=>{if(s.ringing)poll()})}else if(curTab()==='plan'&&!document.querySelector('.modal.open'))plLoad();
 cyCur=s.cycle||0;$('#s_cy').textContent=CY_NAMES[cyCur]||'–';$('#qcy').classList.toggle('on',cyCur===1);
 $('#s_wifi').textContent=s.ssid?(s.ssid+' ('+s.rssi+' dBm)'):'nicht verbunden';$('#s_up').textContent=up(s.uptime);
 {const e=$('#s_err');const w=s.warn||0,f=s.errors||0;e.innerHTML=(!w&&!f)?'keine Fehler ✓':'<a href="#sys" style="color:'+(f?'#ef6461':'#e6b35a')+'">'+(f?f+' Fehler':'')+(f&&w?', ':'')+(w?w+' Warnung'+(w>1?'en':''):'')+'</a>'}
 $('#w_ssid').textContent=s.ssid||'–';$('#w_rssi').textContent=s.ssid?s.rssi+' dBm':'–';$('#w_ip').textContent=s.ip;
 $('#y_fw').textContent='v'+s.fw;$('#u_fw').textContent='v'+s.fw+(s.part?' ('+s.part+')':'');
 $('#u_ota').textContent=s.ota?'ja':'nein';$('#u_warn').style.display=s.ota?'none':'';$('#u_btn').disabled=!s.ota||updBusy;$('#u_pwrow').style.display=s.upd_pw?'':'none';$('#z_state').textContent=s.web_pw?'gesetzt ✓':'keins – jeder im WLAN hat Zugriff';$('#z_off').style.display=s.web_pw?'':'none';$('#y_oled').textContent=(s.oled_auto?'automatisch: '+(s.oled?'SH1106 (meist 1,3")':'SSD1306 (meist 0,96")'):(s.oled?'1,3" SH1106':'0,96" SSD1306'))+(s.oled_ok===false?' – nicht gefunden!':'');$('#y_heap').textContent=Math.round(s.heap/1024)+' kB';$('#y_wr').textContent=(s.wifi_reconnects||0)+(s.wifi_reason?' (letzter Grund '+s.wifi_reason+')':'');$('#y_up').textContent=up(s.uptime);
 const H='http://'+s.host+'.local';$('#ex').textContent=[
 'curl "'+H+'/api/emotion?name=heartbeat&ms=5000"','curl "'+H+'/api/text?mode=static&text=Gr%C3%BC%C3%9Fe%20%E2%82%AC"',
 'curl "'+H+'/api/text?mode=loop&speed=8&text=Hallo"','curl "'+H+'/api/notify?text=Build%20fertig"','curl "'+H+'/api/dim?level=20"',
 'curl "'+H+'/api/quiet?state=on"     # on | off | auto | toggle','curl "'+H+'/api/clock/demo"','curl "'+H+'/api/cycle?mode=run&sec=5&order=random"   # run | idle | off','curl "'+H+'/api/alarm/set?time=06:45&days=31&label=Aufstehen&snd=7"   # Wecker Mo–Fr','curl "'+H+'/api/alarm/stop"','curl "'+H+'/api/status"'].join('\n');
}catch(e){$('#dot').className='dot';$('#subline').textContent='keine Verbindung'}}

// ---- Einstellungen ----
async function loadCfg(){try{const s=await (await fetch('/api/settings',{cache:'no-store'})).json();
 for(const el of F.elements){if(!el.name||!(el.name in s))continue;if(el.type==='checkbox')el.checked=!!s[el.name];else el.value=s[el.name]}
 $('#alMax').value=s.alarm_max;$('#w_pow').value=s.tx_pow||0;$('#o_auto').checked=!!s.upd_auto;$('#evQuiet').checked=!!s.ev_quiet;
 $('#fuelKey').value='';$('#fuelKey').placeholder=s.fuel_key_set?'gespeichert (…'+s.fuel_key_end+') – leer lassen = behalten':'z. B. 00000000-0000-0000-0000-000000000000';$('#fuelDelBtn').style.display=s.fuel_key_set?'':'none';
 feLoad();ckInfo();spFill(s);cyFill(s);brV.textContent=s.bright+' %';qbV.textContent=s.quiet_bright+' %';skV.textContent=['','wenig','gering','mittel','hoch','sehr hoch'][s.shake_sens];$('#mqSpeed').value=s.mq_speed;spV.textContent=s.mq_speed;
 const known=TZ.some(t=>t[0]===s.tz);$('#tzsel').value=known?s.tz:'custom';$('#tz').style.display=known?'none':'';$('#wssid').value=s.ssid||'';
 setDirty(false)}catch(e){toast('Einstellungen konnten nicht geladen werden',1)}}
F.onsubmit=async e=>{e.preventDefault();const p=new URLSearchParams();
 for(const el of F.elements){if(!el.name)continue;p.append(el.name,el.type==='checkbox'?(el.checked?'1':'0'):el.value)}
 try{const j=await (await fetch('/api/settings',{method:'POST',body:p})).json();
  if(j.ok){toast(j.restart?'Gespeichert – Neustart…':'Gespeichert');setDirty(false);if(j.restart)setTimeout(()=>location.href='http://'+j.host+'.local/',7000);else{loadCfg();poll()}}else toast(j.err||'Fehler',1)}catch(e){toast('Fehler beim Speichern',1)}};
async function findCity(){const q=$('#cityQ').value.trim(),box=$('#cityRes');if(!q)return;box.innerHTML='<span class="hint">Suche…</span>';
 try{const j=await (await fetch('https://geocoding-api.open-meteo.com/v1/search?count=6&language=de&name='+encodeURIComponent(q))).json();box.innerHTML='';
  (j.results||[]).forEach(c=>{const b=document.createElement('span');b.className='chip';b.textContent=c.name+(c.admin1?', '+c.admin1:'')+' ('+(c.country_code||'')+')';
   b.onclick=()=>{F.city.value=c.name;F.lat.value=c.latitude.toFixed(4);F.lon.value=c.longitude.toFixed(4);box.innerHTML='';setDirty(true);toast('Übernommen – jetzt speichern')};box.appendChild(b)});
  if(!box.children.length)box.innerHTML='<span class="hint">Nichts gefunden</span>'}catch(e){box.innerHTML='<span class="hint">Ortssuche braucht Internet im Browser</span>'}}
$('#cityQ').addEventListener('keydown',e=>{if(e.key==='Enter'){e.preventDefault();findCity()}});

// ---- Firmware-Update ----
let updBusy=false;
function doUpdate(){const f=$('#u_file').files[0];if(!f){toast('Bitte .bin-Datei wählen',1);return}
 if(!/\.bin$/i.test(f.name)){toast('Das ist keine .bin-Datei',1);return}
 if(/merged|bootloader|partitions/i.test(f.name)&&!confirm('Der Dateiname sieht nach einer Komplett-/Bootloader-Datei aus. Für das WLAN-Update wird die normale App-Datei gebraucht. Trotzdem versuchen?'))return;
 if(!confirm('Firmware "'+f.name+'" ('+Math.round(f.size/1024)+' kB) installieren? TeddyBuddy startet danach neu.'))return;
 const fd=new FormData();fd.append('firmware',f,f.name);
 const x=new XMLHttpRequest();updBusy=true;$('#u_btn').disabled=true;$('#u_msg').textContent='Übertrage…';
 x.open('POST','/api/update?size='+f.size+'&pw='+encodeURIComponent($('#u_pw').value||''));
 x.upload.onprogress=e=>{if(e.lengthComputable){const p=Math.round(e.loaded*100/e.total);$('#u_bar').style.width=p+'%';$('#u_msg').textContent='Übertrage… '+p+' %'}};
 x.onload=()=>{let j={};try{j=JSON.parse(x.responseText)}catch(e){}
  if(x.status===200&&j.ok){$('#u_bar').style.width='100%';$('#u_msg').textContent='Installiert – TeddyBuddy startet neu…';waitReboot()}
  else{updBusy=false;$('#u_btn').disabled=false;$('#u_bar').style.width='0';$('#u_msg').textContent='Fehler: '+(j.err||x.status);toast('Update fehlgeschlagen',1)}};
 x.onerror=()=>{updBusy=false;$('#u_btn').disabled=false;$('#u_msg').textContent='Verbindung abgebrochen';toast('Verbindung abgebrochen',1)};
 x.send(fd)}
// Besondere Tage
const FE_I=['🎂','🎂','🎆','🎅','💝','🎃','🤡','🐰','💐','🕯️'],FE_STD='1.0000.0000,1.0000.0000,1.1231.0101,1.1224.1226,1.0214.0214,1.1031.1031,1.0000.0000,1.0000.0000,1.0000.0000,1.0000.0000';
let feDays=[];
const feOut=n=>n?String(n%100).padStart(2,'0')+'.'+String(Math.floor(n/100)).padStart(2,'0')+'.':'';
function feIn(t){t=t.trim();if(!t)return 0;const m=t.match(/^(\d{1,2})\.\s*(\d{1,2})\.?$/);if(!m)return -1;const d=+m[1],o=+m[2];return o>=1&&o<=12&&d>=1&&d<=[31,29,31,30,31,30,31,31,30,31,30,31][o-1]?o*100+d:-1}
function feDraw(){$('#feList').innerHTML=feDays.map((x,i)=>`<div style="display:flex;flex-wrap:wrap;gap:8px 12px;align-items:center;padding:10px 0;border-top:1px dashed rgba(128,118,140,.35)">
<label style="flex:1 1 200px;display:flex;gap:10px;align-items:center;margin:0;cursor:pointer"><input type="checkbox" id="fe_e${i}" ${x.en?'checked':''}><span>${FE_I[i]} <b>${x.name}</b>${x.next?`<small style="display:block" class="hint">${x.next}</small>`:x.auto?'':'<small style="display:block" class="hint">noch kein Datum</small>'}</span></label>
${x.auto?'<span class="hint" style="flex:0 0 190px">Datum wird berechnet</span>':`<span style="flex:0 0 190px;display:flex;gap:6px;align-items:center"><input type="text" id="fe_a${i}" value="${feOut(x.from)}" placeholder="TT.MM." maxlength="6" aria-label="${x.name} von" style="width:82px"><span>–</span><input type="text" id="fe_b${i}" value="${feOut(x.to)}" placeholder="TT.MM." maxlength="6" aria-label="${x.name} bis" style="width:82px"></span>`}
<button class="btn" type="button" onclick="feShow(${i})">▶ Ansehen</button></div>`).join('')}
async function feLoad(){try{const j=await (await fetch('/api/fest',{cache:'no-store'})).json();feDays=j.days;$('#feMode').value=j.mode;feDraw()}catch(e){}}
async function fePost(p,msg){try{const j=await (await fetch('/api/settings',{method:'POST',body:new URLSearchParams(p)})).json();if(!j.ok){toast(j.err||'Fehler',1);return}toast(msg);feLoad();poll()}catch(e){toast('Keine Verbindung',1)}}
function feSave(){const out=[];for(let i=0;i<feDays.length;i++){const x=feDays[i];let a=0,b=0;
  if(!x.auto){a=feIn($('#fe_a'+i).value);b=feIn($('#fe_b'+i).value);if(a<0||b<0||(!a&&b)){toast(x.name+': Datum bitte als TT.MM.',1);$(a<0||!a?'#fe_a'+i:'#fe_b'+i).focus();return}}
  out.push(($('#fe_e'+i).checked?1:0)+'.'+String(a).padStart(4,'0')+'.'+String(b).padStart(4,'0'))}
 fePost({fest:out.join(','),fest_mode:$('#feMode').value},'Gespeichert')}
function feReset(){if(!confirm('Alle Zeiträume auf Standard setzen? Eingetragene Geburtstage werden gelöscht.'))return;fePost({fest:FE_STD},'Zurückgesetzt')}
async function feShow(i){try{const r=await fetch('/api/fest?show='+i,{method:'POST'});toast(r.ok?feDays[i].name+' läuft 20 s auf dem Display':'Fehler',!r.ok);setTimeout(poll,300)}catch(e){toast('Keine Verbindung',1)}}
// Vorhersage
const fcIcon=c=>c<0?'–':c===0?'☀️':c<=2?'🌤️':c===3?'☁️':c<=48?'🌫️':c<=57?'🌦️':c<=67?'🌧️':c<=77?'🌨️':c<=82?'🌦️':c<=86?'🌨️':'⛈️';
let fcOld='';
function fcShow(f){const k=JSON.stringify(f);if(k===fcOld)return;fcOld=k;$('#fcCard').style.display=f.length?'':'none';
 $('#fc').innerHTML=f.map(x=>`<div title="${x.text}"><b>${x.day}</b><div style="font-size:26px;line-height:1.5">${fcIcon(x.code)}</div><b>${x.max}°</b> <span class="hint">${x.min}°</span><div class="hint">${x.rain==null?'':'💧 '+x.rain+' %'}</div></div>`).join('')}
// Online-Update
let onlVer='';
function onlNew(v){if(onlVer===v)return;onlVer=v;$('#o_btn').textContent='v'+v+' installieren';$('#o_msg').textContent='Neue Version gefunden'}
async function onlAuto(){try{const j=await (await fetch('/api/settings',{method:'POST',body:new URLSearchParams({upd_auto:$('#o_auto').checked?1:0})})).json();toast(j.ok?'Gespeichert':'Fehler',!j.ok)}catch(e){toast('Keine Verbindung',1)}}
async function onlGo(){if(updBusy)return;const inst=!!onlVer,m=$('#o_msg'),b=$('#o_btn');
 if(inst&&!confirm('Version '+onlVer+' laden und installieren? TeddyBuddy startet danach neu.'))return;
 updBusy=true;b.disabled=$('#u_btn').disabled=true;m.textContent=inst?'Starte…':'Suche…';
 const end=(t,bad)=>{updBusy=false;b.disabled=$('#u_btn').disabled=false;$('#o_bar').style.width='0';m.textContent=t;if(bad)toast(t,1)};
 try{const j=await (await fetch(inst?'/api/update/online':'/api/update/check',{method:'POST',body:new URLSearchParams(inst?{pw:$('#u_pw').value||''}:{})})).json();
  if(!j.ok){end(j.err,1);return}}catch(e){end('Keine Verbindung',1);return}
 let miss=0,seen=0;
 for(;;){await new Promise(r=>setTimeout(r,1000));let j;
  try{j=await (await fetch('/api/update/online',{cache:'no-store'})).json();miss=0}catch(e){if(inst&&seen>=90){break}if(++miss>30){end('TeddyBuddy antwortet nicht',1);return}continue}
  if(j.state==='check')continue;
  if(j.state==='load'){seen=j.pct;$('#o_bar').style.width=j.pct+'%';m.textContent='Lade… '+j.pct+' %';continue}
  if(j.state==='done'){break}
  if(inst&&j.fw===onlVer)break;
  if(j.state==='error'){end('Fehler: '+j.err,1);return}
  if(j.newer){end('Neue Version gefunden');onlVer='';onlNew(j.ver)}else end('v'+j.fw+' ist aktuell');
  return}
 $('#o_bar').style.width='100%';m.textContent='Installiert, TeddyBuddy startet neu…';await waitReboot();onlVer='';b.textContent='Nach Update suchen';b.disabled=$('#u_btn').disabled=false;m.textContent=$('#u_msg').textContent;$('#u_msg').textContent='';$('#o_bar').style.width='0'}
async function waitReboot(){const t0=Date.now();await new Promise(r=>setTimeout(r,5000));
 while(Date.now()-t0<60000){try{const s=await (await fetch('/api/status',{cache:'no-store'})).json();updBusy=false;
  $('#u_msg').textContent='Fertig – läuft jetzt mit v'+s.fw;toast('Update erfolgreich: v'+s.fw);$('#u_bar').style.width='0';poll();return}catch(e){}
  await new Promise(r=>setTimeout(r,1500))}
 updBusy=false;$('#u_msg').textContent='TeddyBuddy antwortet noch nicht – Seite neu laden'}
async function setWebPw(off){const a=$('#z_pw').value,b=$('#z_pw2').value;
 if(!off){if(a.length<4){toast('Mindestens 4 Zeichen',1);return}if(a!==b){toast('Passwörter stimmen nicht überein',1);return}}
 else if(!confirm('Passwort entfernen? Danach kann jeder im WLAN das Dashboard öffnen.'))return;
 try{const j=await (await fetch('/api/webpw',{method:'POST',body:new URLSearchParams({pw:off?'':a})})).json();
  if(!j.ok){toast(j.err||'Fehler',1);return}$('#z_pw').value=$('#z_pw2').value='';
  toast(off?'Passwort entfernt':'Passwort gesetzt – bitte mit admin anmelden');if(!off)setTimeout(()=>location.reload(),1200);else poll()}catch(e){toast('Fehler',1)}}
async function setUpdPw(){const v=$('#u_newpw').value;if(!confirm(v?'Update-Passwort setzen?':'Update-Passwort entfernen?'))return;
 try{const j=await (await fetch('/api/settings',{method:'POST',body:new URLSearchParams({upd_pw:v})})).json();toast(j.ok?(v?'Passwort gesetzt':'Passwort entfernt'):'Fehler',!j.ok);$('#u_newpw').value='';poll()}catch(e){toast('Fehler',1)}}

// ---- WLAN ----
function bars(r){return r>-55?'▂▄▆█':r>-67?'▂▄▆':r>-78?'▂▄':'▂'}
async function scan(){const b=$('#scanBtn');b.disabled=true;$('#scanInfo').textContent='Suche…';
 try{for(let i=0;i<25;i++){const j=await (await fetch('/api/scan')).json();
  if(j.status==='done'){const n=$('#nets');n.innerHTML='';(j.networks||[]).forEach(w=>{const c=document.createElement('span');c.className='chip';c.textContent=w.ssid+'  '+bars(w.rssi)+(w.open?'':' 🔒');c.onclick=()=>{$('#wssid').value=w.ssid;$('#wpass').focus()};n.appendChild(c)});
   $('#scanInfo').textContent=(j.networks||[]).length+' Netze';break}
  await new Promise(r=>setTimeout(r,700))}}catch(e){$('#scanInfo').textContent='Fehler'}b.disabled=false}
$('#wf').onsubmit=async e=>{e.preventDefault();if(!confirm('Mit "'+$('#wssid').value+'" verbinden und neu starten?'))return;
 try{const j=await (await fetch('/api/wifi',{method:'POST',body:new URLSearchParams(new FormData($('#wf')))})).json();toast(j.ok?'Gespeichert – Neustart…':'Fehler',!j.ok)}catch(e){toast('Fehler',1)}};
$('#mq').addEventListener('keydown',e=>{if(e.key==='Enter')sendText('text')});$('#qt').addEventListener('keydown',e=>{if(e.key==='Enter')quickText()});

// ---- Live-Sensor-Test (nur wenn der Tab "Anzeige" offen ist) ----
async function sensor(){if(curTab()!=='disp'||document.hidden)return;try{const s=await (await fetch('/api/sensor',{cache:'no-store'})).json();
 $('#sn_tilt').textContent=s.tilt<0?'nicht konfiguriert':(s.tilt?'offen (gekippt / HIGH)':'geschlossen (aufrecht / LOW)');
 $('#sn_ps').textContent=s.per_sec;$('#sn_tot').textContent=s.edges;$('#sn_touch').textContent=s.touch?'berührt':'–';$('#sn_gl').textContent=s.glitches??'–';
 $('#sn_last').textContent=s.last==='schuetteln'?'Schütteln!':s.last==='schaukeln'?'Schaukeln (Uh)':'–'}catch(e){}}
setInterval(sensor,300);
showTab(curTab());window.addEventListener('hashchange',()=>showTab(curTab()));
loadCfg();poll();setInterval(poll,3000);
</script></body></html>)HTML";
