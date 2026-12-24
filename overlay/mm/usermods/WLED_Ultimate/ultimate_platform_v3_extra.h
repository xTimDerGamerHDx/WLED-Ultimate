#pragma once

static const char WLED_ULTIMATE_PLATFORM_V3_EXTRA_JS[] PROGMEM = R"UV3X(
(()=>{
'use strict';
if(document.getElementById('ultimateV3ExtraMarker')) return;
const {clamp,randomFx}=window.ultimateHelpers;
const XKEY='ultimateV3x:', X={g:(k,d)=>{try{const v=localStorage.getItem(XKEY+k);return v===null?d:JSON.parse(v)}catch(e){return d}},s:(k,v)=>{localStorage.setItem(XKEY+k,JSON.stringify(v));return v}};
const XQ=id=>document.getElementById(id), XE=s=>String(s==null?'':s).replace(/[&<>"']/g,m=>({'&':'&amp;','<':'&lt;','>':'&gt;','"':'&quot;',"'":'&#39;'}[m]));
function xnav(n,l,i){const p=XQ('nav');if(!p||p.querySelector('[data-page="'+n+'"]'))return;const b=document.createElement('button');b.dataset.page=n;b.innerHTML='<span class="ico">'+i+'</span>'+l;b.onclick=()=>page(n);p.appendChild(b)}
function xpage(n,h){if(XQ('page-'+n))return;const s=document.createElement('section');s.className='page';s.id='page-'+n;s.innerHTML=h;document.querySelector('main.main').appendChild(s)}
titles.integrations='Integrationen';titles.hardwarelab='Hardware Lab';
xnav('integrations','Integrationen','⇄');xnav('hardwarelab','Hardware Lab','▤');

xpage('integrations',
'<div id="ultimateV3ExtraMarker" class="v3g">'+
'<div class="card"><h3>Home Assistant Center</h3><div class="sub">REST/MQTT-Integration vorbereiten</div><div class="v3l"><div><b style="font-size:11px">Device URL</b><div id="v3xHaUrl" class="sub">--</div></div><div><b style="font-size:11px">JSON State</b><div class="sub">/json/state</div></div><div><b style="font-size:11px">Ultimate Audio</b><div class="sub">/ultimate/api/audio</div></div></div><div class="v3r" style="margin-top:8px"><button id="v3xHaExport" class="btn">HA YAML exportieren</button><a class="btn" href="/settings/sync">MQTT / Sync Settings</a></div></div>'+
'<div class="card"><h3>Webhook Actions</h3><div class="sub">HTTP-Aktion direkt aus Ultimate testen</div><div class="v3l"><input id="v3xHookUrl" class="v3f" placeholder="http://server/api/webhook"><select id="v3xHookMethod" class="v3f"><option>GET</option><option>POST</option></select><textarea id="v3xHookBody" class="v3f" rows="4" placeholder="{&quot;event&quot;:&quot;wled&quot;}"></textarea></div><button id="v3xHookGo" class="btn primary" style="margin-top:8px">Senden</button><div id="v3xHookS" class="sub" style="margin-top:8px">Bereit</div></div>'+
'<div class="card"><h3>API Explorer</h3><div class="sub">WLED/Ultimate Endpunkte testen</div><div class="v3r" style="margin-top:8px"><select id="v3xApiMethod" class="v3f"><option>GET</option><option>POST</option></select><input id="v3xApiPath" class="v3f" style="flex:1" value="/json/info"></div><textarea id="v3xApiBody" class="v3f" rows="5" style="width:100%;margin-top:8px" placeholder="{&quot;on&quot;:true}"></textarea><button id="v3xApiGo" class="btn primary" style="margin-top:8px">Request</button><div id="v3xApiOut" class="v3c" style="margin-top:8px"></div></div>'+
'<div class="card"><h3>Sensor Reactive</h3><div class="sub">JSON-Wert beobachten und Aktion auslösen</div><div class="v3r" style="margin-top:8px"><select id="v3xSensorSrc" class="v3f"><option value="/json/info">/json/info</option><option value="/json/state">/json/state</option></select><input id="v3xSensorPath" class="v3f" placeholder="wifi.rssi"><select id="v3xSensorCmp" class="v3f"><option value="gt">&gt;</option><option value="lt">&lt;</option></select><input id="v3xSensorVal" class="v3f" style="width:80px" type="number" value="-75"></div><div class="v3r" style="margin-top:8px"><select id="v3xSensorAct" class="v3f"><option value="brightness">Helligkeit</option><option value="preset">Preset</option><option value="random">Smart Random</option></select><input id="v3xSensorArg" class="v3f" style="width:80px" value="128"><label class="sw"><input id="v3xSensorOn" type="checkbox"><span></span></label><span class="sub">Aktiv</span></div><div id="v3xSensorS" class="sub" style="margin-top:8px">Aus</div></div>'+
'<div class="card"><h3>Storage / Files</h3><div class="sub">LittleFS und WLED Dateiverwaltung</div><div class="stat-table"><div class="key">FS genutzt</div><div id="v3xFs" class="val">--</div><div class="key">Heap</div><div id="v3xHeap" class="val">--</div></div><div class="v3r" style="margin-top:8px"><a class="btn" href="/edit">WLED File Editor</a><button id="v3xStorageExport" class="btn">Storage Report</button></div></div>'+
'</div>');

xpage('hardwarelab',
'<div class="v3g">'+
'<div class="card"><h3>Hardware Wizard / Auto Detection</h3><div class="sub">Board-Familie und Build-Capabilities</div><div id="v3xBoard" class="v3l"></div><select id="v3xBoardProfile" class="v3f" style="margin-top:8px"><option value="auto">Auto</option><option value="esp32">ESP32 Generic</option><option value="esp32s3">ESP32-S3 PSRAM</option><option value="gledopto">Gledopto GL-C-618WL</option><option value="hub75">ESP32-S3 HUB75</option></select><div id="v3xBoardHint" class="notice" style="margin-top:8px"></div></div>'+
'<div class="card"><h3>GPIO Conflict Detector</h3><div class="sub">Pins als Funktion:GPIO eintragen, z. B. LED:16,MIC:32,RELAY:18</div><textarea id="v3xPins" class="v3f" rows="5" style="width:100%;margin-top:8px"></textarea><button id="v3xPinCheck" class="btn primary" style="margin-top:8px">Prüfen</button><div id="v3xPinOut" class="v3c" style="margin-top:8px;height:110px"></div></div>'+
'<div class="card"><h3>2D Matrix Mapper</h3><div class="sub">Matrix-Abmessungen und Testsegment</div><div class="v3r" style="margin-top:8px"><input id="v3xMw" class="v3f" style="width:90px" type="number" min="1" max="128" value="16"><span>×</span><input id="v3xMh" class="v3f" style="width:90px" type="number" min="1" max="128" value="16"><label><input id="v3xSerp" type="checkbox"> Serpentine</label></div><div class="v3r" style="margin-top:8px"><button id="v3xMatrixTest" class="btn primary">Testsegment</button><button id="v3xMatrixExport" class="btn">Mapping JSON</button></div></div>'+
'<div class="card"><h3>3D LED Geometry</h3><div class="sub">Koordinaten-Map erzeugen/exportieren</div><textarea id="v3x3d" class="v3f" rows="7" style="width:100%;margin-top:8px" placeholder="0,0,0\n1,0,0\n2,0,0"></textarea><div class="v3r" style="margin-top:8px"><button id="v3x3dGen" class="btn">Line/Tree Generator</button><button id="v3x3dExport" class="btn primary">3D JSON</button></div><div class="sub" style="margin-top:8px">Native 3D-Render-Effekte bleiben capability-gated; die Geometrie wird nicht als aktiv ausgegeben, wenn der Core sie nicht nutzt.</div></div>'+
'<div class="card"><h3>Power Estimator / Battery Mode</h3><div class="v3r" style="margin-top:8px"><input id="v3xMaLed" class="v3f" style="width:90px" type="number" value="60"><span class="sub">mA/LED</span><input id="v3xVolt" class="v3f" style="width:90px" type="number" step="0.1" value="5"><span class="sub">V</span></div><div class="v3l"><div>LEDs <b id="v3xPLeds">--</b></div><div>geschätzt <b id="v3xAmp">-- A</b> / <b id="v3xWatt">-- W</b></div></div><div class="v3r" style="margin-top:8px"><label class="sw"><input id="v3xBattOn" type="checkbox"><span></span></label><span class="sub">Battery Mode</span><input id="v3xBattBri" class="v3f" style="width:90px" type="number" min="1" max="255" value="96"></div></div>'+
'<div class="card"><h3>WiFi Analyzer / Failover</h3><div class="stat-table"><div class="key">RSSI aktuell</div><div id="v3xWr" class="val">--</div><div class="key">Min / Avg / Max</div><div id="v3xWstats" class="val">--</div><div class="key">Kanal</div><div id="v3xWch" class="val">--</div><div class="key">BSSID</div><div id="v3xWb" class="val">--</div></div><div class="notice" style="margin-top:8px">Ethernet/WiFi-Failover nutzt den bestehenden Ultimate WiFi-Fallback Runtime-Master. Routing selbst bleibt Aufgabe des WLED-Core.</div></div>'+
'<div class="card"><h3>Display / Companion</h3><div class="sub">Statusdaten für OLED/TFT Companion</div><div id="v3xDisplayData" class="v3c" style="height:120px"></div><button id="v3xDisplayExport" class="btn" style="margin-top:8px">Companion JSON</button></div>'+
'</div>');

function xdl(n,t,type){const a=document.createElement('a');a.href=URL.createObjectURL(new Blob([t],{type:type||'text/plain'}));a.download=n;a.click();setTimeout(()=>URL.revokeObjectURL(a.href),1000)}
XQ('v3xHaUrl').textContent=location.origin;
XQ('v3xHaExport').onclick=()=>{const h=location.origin,y='rest_command:\n  wled_ultimate_state:\n    url: "'+h+'/json/state"\n    method: POST\n    headers:\n      content-type: application/json\n    payload: "{{ payload }}"\n\nsensor:\n  - platform: rest\n    name: WLED Ultimate Info\n    resource: "'+h+'/json/info"\n    value_template: "{{ value_json.ver }}"\n';xdl('home-assistant-wled-ultimate.yaml',y,'text/yaml')};
XQ('v3xHookGo').onclick=async()=>{XQ('v3xHookS').textContent='Sende…';try{const m=XQ('v3xHookMethod').value,o={method:m};if(m==='POST'){o.headers={'Content-Type':'application/json'};o.body=XQ('v3xHookBody').value||'{}'}const r=await fetch(XQ('v3xHookUrl').value,o);XQ('v3xHookS').textContent='HTTP '+r.status}catch(e){XQ('v3xHookS').textContent='Fehler / CORS'}};
XQ('v3xApiGo').onclick=async()=>{try{const m=XQ('v3xApiMethod').value,o={method:m,cache:'no-store'};if(m==='POST'){o.headers={'Content-Type':'application/json'};o.body=XQ('v3xApiBody').value||'{}'}const r=await fetch(XQ('v3xApiPath').value,o),t=await r.text();XQ('v3xApiOut').textContent='HTTP '+r.status+'\n'+t}catch(e){XQ('v3xApiOut').textContent='ERROR '+e.message}};
function pathGet(o,p){return String(p||'').split('.').filter(Boolean).reduce((a,k)=>a==null?undefined:a[k],o)}
XQ('v3xSensorOn').checked=X.g('sensorOn',false);XQ('v3xSensorOn').onchange=e=>X.s('sensorOn',e.target.checked);
setInterval(async()=>{if(!X.g('sensorOn',false))return;try{const j=await getJson(XQ('v3xSensorSrc').value),v=Number(pathGet(j,XQ('v3xSensorPath').value)),t=Number(XQ('v3xSensorVal').value),hit=XQ('v3xSensorCmp').value==='gt'?v>t:v<t;XQ('v3xSensorS').textContent='Wert '+v+(hit?' · TRIGGER':'');if(hit){const a=XQ('v3xSensorAct').value,arg=XQ('v3xSensorArg').value;if(a==='brightness')send({bri:clamp(arg,1,255)},true);else if(a==='preset')send({ps:+arg},true);else if(typeof randomFx==='function')randomFx()}}catch(e){XQ('v3xSensorS').textContent='Fehler '+e.message}},2200);

XQ('v3xStorageExport').onclick=()=>xdl('wled-storage-report.json',JSON.stringify({time:new Date().toISOString(),fs:info.fs||{},heap:info.freeheap,psram:(state.ultimate||{}).psramAvailable},null,2),'application/json');

const profiles={auto:'Automatische Erkennung aus WLED JSON.',esp32:'Classic ESP32: Boot-/Strapping-Pins beachten; PSRAM meist nicht vorhanden.',esp32s3:'ESP32-S3: PSRAM/USB-Pins und Flash/PSRAM-Modus prüfen.',gledopto:'GL-C-618WL: LAN8720, PDM-Mic, Relay und feste Board-Pins verwenden.',hub75:'HUB75: viele GPIOs belegt; Matrix-Mapping vor freien Usermod-Pins planen.'};
function board(){const c=(state.ultimate||{}).capabilities||{},u=state.ultimate||{};XQ('v3xBoard').innerHTML='<div>Architektur <b>'+XE(info.arch||'--')+'</b></div><div>Core <b>'+XE(info.core||'--')+'</b></div><div>LEDs <b>'+XE((info.leds||{}).count||0)+'</b></div><div>PSRAM <b>'+((c.psramAvailable??u.psramAvailable)?'Ja':'Nein/Unbekannt')+'</b></div>';XQ('v3xBoardHint').textContent=profiles[XQ('v3xBoardProfile').value]||profiles.auto}
XQ('v3xBoardProfile').onchange=board;
XQ('v3xPinCheck').onclick=()=>{const a=XQ('v3xPins').value.split(',').map(x=>x.trim()).filter(Boolean),pins={},out=[];a.forEach(x=>{const z=x.split(':'),fn=z[0]||'?',p=Number(z[1]);if(!Number.isFinite(p)){out.push('Ungültig: '+x);return}if(pins[p])out.push('KONFLIKT GPIO'+p+': '+pins[p]+' + '+fn);else pins[p]=fn;if([0,2,5,12,15].includes(p)&&String(info.arch||'').toLowerCase().includes('esp32'))out.push('Hinweis GPIO'+p+': möglicher Boot/Strapping-Pin')});if(!out.length)out.push('Keine doppelten GPIOs erkannt.');XQ('v3xPinOut').textContent=out.join('\n')};

function matrixObj(){const w=clamp(XQ('v3xMw').value,1,128),h=clamp(XQ('v3xMh').value,1,128);return {width:w,height:h,serpentine:XQ('v3xSerp').checked,pixels:w*h,segment:{id:seg().id,start:0,stop:w*h,fx:0}}}
XQ('v3xMatrixExport').onclick=()=>xdl('wled-ultimate-matrix.json',JSON.stringify(matrixObj(),null,2),'application/json');XQ('v3xMatrixTest').onclick=()=>{const m=matrixObj();sendSeg({start:0,stop:m.pixels,fx:0,col:[[37,229,143]]})};
XQ('v3x3dGen').onclick=()=>{const n=Math.max(1,Math.min(1000,Number((info.leds||{}).count)||60)),a=[];for(let i=0;i<n;i++){const ang=i*.45,r=10+Math.sqrt(i)*2;a.push([Math.cos(ang)*r,i*.3,Math.sin(ang)*r].map(v=>v.toFixed(2)).join(','))}XQ('v3x3d').value=a.join('\n')};
XQ('v3x3dExport').onclick=()=>{const pts=XQ('v3x3d').value.split(/\n+/).map((l,i)=>{const a=l.split(',').map(Number);return {i:i,x:a[0]||0,y:a[1]||0,z:a[2]||0}});xdl('wled-ultimate-3d-map.json',JSON.stringify({format:'wled-ultimate-3d',points:pts},null,2),'application/json')};

XQ('v3xBattOn').checked=X.g('batt',false);XQ('v3xBattBri').value=X.g('battBri',96);XQ('v3xBattOn').onchange=e=>X.s('batt',e.target.checked);XQ('v3xBattBri').onchange=e=>X.s('battBri',clamp(e.target.value,1,255));
function power(){const n=Number((info.leds||{}).count)||0,ma=clamp(XQ('v3xMaLed').value,1,100),v=clamp(XQ('v3xVolt').value,1,48),b=Number(state.bri||0)/255,a=n*ma*b/1000;XQ('v3xPLeds').textContent=n;XQ('v3xAmp').textContent=a.toFixed(2)+' A';XQ('v3xWatt').textContent=(a*v).toFixed(1)+' W';if(X.g('batt',false)&&Number(state.bri)>X.g('battBri',96))send({bri:X.g('battBri',96)},true)}
XQ('v3xMaLed').onchange=power;XQ('v3xVolt').onchange=power;

let wh=X.g('wifiHistory',[]);
setInterval(()=>{const r=Number((info.wifi||{}).rssi);if(Number.isFinite(r)){wh.push(r);wh=wh.slice(-60);X.s('wifiHistory',wh);const min=Math.min(...wh),max=Math.max(...wh),avg=Math.round(wh.reduce((a,b)=>a+b,0)/wh.length);XQ('v3xWr').textContent=r+' dBm';XQ('v3xWstats').textContent=min+' / '+avg+' / '+max+' dBm'}XQ('v3xWch').textContent=(info.wifi||{}).channel||'--';XQ('v3xWb').textContent=(info.wifi||{}).bssid||'--';power();board();const d={ip:info.ip,version:info.ver,fps:(info.leds||{}).fps,leds:(info.leds||{}).count,rssi:(info.wifi||{}).rssi,effect:effects[seg().fx]||seg().fx,audio:(document.getElementById('v3Aud')||{}).textContent};XQ('v3xDisplayData').textContent=JSON.stringify(d,null,2);XQ('v3xFs').textContent=info.fs&&info.fs.t?bytes(info.fs.u)+' / '+bytes(info.fs.t):'--';XQ('v3xHeap').textContent=bytes(info.freeheap)},1900);
XQ('v3xDisplayExport').onclick=()=>xdl('wled-companion.json',XQ('v3xDisplayData').textContent,'application/json');

let installPrompt=null;window.addEventListener('beforeinstallprompt',e=>{e.preventDefault();installPrompt=e;const p=document.createElement('button');p.className='btn primary';p.textContent='Ultimate App installieren';p.onclick=async()=>{if(installPrompt){installPrompt.prompt();await installPrompt.userChoice;installPrompt=null}};const card=XQ('page-backup');if(card)card.querySelector('.v3g').prepend(p)});
if('serviceWorker' in navigator)navigator.serviceWorker.register('/ultimate-sw.js').catch(()=>{});
board();power();
})();
)UV3X";

static const char WLED_ULTIMATE_MANIFEST_V3[] PROGMEM = R"UV3M({"name":"WLED Ultimate","short_name":"Ultimate","start_url":"/ultimate","display":"standalone","background_color":"#050908","theme_color":"#25e58f","icons":[]})UV3M";

static const char WLED_ULTIMATE_SW_V3[] PROGMEM = R"UV3S(
const cacheName='ultimate-shell-3.1';
const shell=['/ultimate','/ultimate-v21.js','/ultimate-audio-controls-v21.js','/ultimate-platform-v3.js','/ultimate-platform-v3-extra.js','/ultimate-manifest.json'];
self.addEventListener('install',e=>e.waitUntil(caches.open(cacheName).then(c=>c.addAll(shell)).then(()=>self.skipWaiting())));
self.addEventListener('activate',e=>e.waitUntil(Promise.all([caches.delete('wled-ultimate-v3'),self.clients.claim()])));
self.addEventListener('fetch',e=>{
 const u=new URL(e.request.url);
 if(e.request.method!=='GET'||u.origin!==location.origin||u.search||!shell.includes(u.pathname))return;
 e.respondWith(fetch(e.request).catch(()=>caches.open(cacheName).then(c=>c.match(e.request))));
});
)UV3S";
