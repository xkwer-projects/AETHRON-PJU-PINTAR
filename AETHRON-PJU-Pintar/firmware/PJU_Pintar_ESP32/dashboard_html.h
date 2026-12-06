#pragma once
#include <pgmspace.h>

const char DASHBOARD_HTML[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html lang="id">
<head>
<meta charset="UTF-8">
<meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover">
<meta name="theme-color" content="#080808">
<title>AETHRON · PJU Pintar</title>
<style>
:root{
  --bg:#080808;--panel:#101010;--panel2:#161616;--line:#262626;
  --tx:#f2f2f2;--mut:#8a8a8a;--red:#e10600;--red2:#ff2a1f;--dred:#6e0a07;
  --amber:#ffc857;--ok:#22c55e;--warn:#f59e0b;
  --mono:ui-monospace,"SF Mono","Cascadia Mono",Consolas,"Roboto Mono",monospace;
  --head:"Arial Narrow","Roboto Condensed",Impact,system-ui,sans-serif;
}
*{box-sizing:border-box;margin:0;padding:0}
html{-webkit-text-size-adjust:100%}
body{
  font-family:system-ui,-apple-system,"Segoe UI",Roboto,sans-serif;color:var(--tx);background:var(--bg);
  min-height:100vh;overflow-x:hidden;padding:max(14px,env(safe-area-inset-top)) 14px 30px;
}
.bg{position:fixed;inset:0;z-index:-1;
  background:
    radial-gradient(ellipse 80% 45% at 50% -8%,rgba(225,6,0,.26),transparent 70%),
    repeating-linear-gradient(135deg,rgba(255,255,255,.018) 0 2px,transparent 2px 9px),
    var(--bg)}
.bg:after{content:"";position:absolute;left:0;right:0;top:0;height:2px;background:linear-gradient(90deg,transparent,var(--red),transparent);opacity:.8}
.wrap{max-width:980px;margin:0 auto}

#splash{position:fixed;inset:0;z-index:99;background:#050505;display:flex;flex-direction:column;align-items:center;justify-content:center;gap:18px;transition:opacity .7s,visibility .7s}
#splash.hide{opacity:0;visibility:hidden}
#splash .logo{width:min(86vw,520px);height:auto;overflow:visible}
#splash .tag{font-family:var(--head);color:var(--mut);font-size:.8rem;letter-spacing:.5em;padding-left:.5em;text-transform:uppercase}
#splash .load{width:min(60vw,260px);height:3px;background:#1d1d1d;overflow:hidden}
#splash .load i{display:block;height:100%;width:100%;background:var(--red);transform:translateX(-100%);animation:ld 1.5s ease-out forwards}
@keyframes ld{to{transform:none}}

.logo.anim .lt{opacity:0;transform:translateX(-26px);animation:lin .55s cubic-bezier(.2,.8,.2,1) forwards;animation-delay:var(--d)}
.logo.anim .wd{transform-box:fill-box;transform-origin:left center;transform:scaleX(0);animation:wdin .7s .35s cubic-bezier(.2,.8,.2,1) forwards}
@keyframes lin{to{opacity:1;transform:none}}
@keyframes wdin{to{transform:none}}

header{display:flex;align-items:center;justify-content:space-between;gap:12px;flex-wrap:wrap;margin:6px 0 18px}
.brand .logo{width:230px;height:auto;display:block}
.brand small{display:block;margin:6px 0 0 6px;color:var(--mut);font-family:var(--head);font-size:.68rem;letter-spacing:.3em;text-transform:uppercase}
.chips{display:flex;gap:8px;flex-wrap:wrap}
.chip{display:inline-flex;align-items:center;gap:8px;padding:7px 13px;background:var(--panel);border:1px solid var(--line);border-left:3px solid var(--red);font-family:var(--head);font-size:.78rem;font-weight:700;letter-spacing:.12em;text-transform:uppercase;clip-path:polygon(0 0,100% 0,100% calc(100% - 8px),calc(100% - 8px) 100%,0 100%)}
.dot{width:8px;height:8px;border-radius:50%;background:var(--red2)}
.dot.on{background:var(--ok);animation:ping 1.6s infinite}
.dot.demo{background:var(--warn);animation:ping2 1.6s infinite}
@keyframes ping{0%{box-shadow:0 0 0 0 rgba(34,197,94,.6)}100%{box-shadow:0 0 0 9px rgba(34,197,94,0)}}
@keyframes ping2{0%{box-shadow:0 0 0 0 rgba(245,158,11,.6)}100%{box-shadow:0 0 0 9px rgba(245,158,11,0)}}

.card{background:var(--panel);border:1px solid var(--line);border-left:3px solid var(--red);padding:16px;position:relative;
  clip-path:polygon(0 0,calc(100% - 16px) 0,100% 16px,100% 100%,16px 100%,0 calc(100% - 16px))}
.lbl{color:var(--mut);font-family:var(--head);font-size:.74rem;letter-spacing:.2em;text-transform:uppercase;font-weight:700}
.row{margin-top:12px}
.g2{display:grid;gap:12px;grid-template-columns:1fr}
@media(min-width:760px){.g2{grid-template-columns:1.15fr .85fr}}
.g4{display:grid;gap:12px;grid-template-columns:repeat(2,1fr);margin-top:12px}
@media(min-width:760px){.g4{grid-template-columns:repeat(4,1fr)}}

.scene-head{display:flex;justify-content:space-between;align-items:center;margin-bottom:10px;gap:8px;flex-wrap:wrap}
.scene-wrap{overflow:hidden;border:1px solid var(--line);background:#050505}
#scene{display:block;width:100%;height:auto}
#skyN,#skyD,#stars,#moon,#sun,#clouds{transition:opacity 1.2s}
#hill,#ground{transition:fill 1.2s}
.dir{font-family:var(--mono);font-size:.74rem;color:var(--red2);font-weight:700;letter-spacing:.04em}
.poles{display:grid;grid-template-columns:repeat(3,1fr);gap:8px;margin-top:10px}
.pole{padding:10px 8px;text-align:center;background:#0b0b0b;border:1px solid var(--line);border-top:2px solid #3a3a3a;transition:border-color .4s,box-shadow .4s}
.pole b{display:block;font-family:var(--mono);font-size:1.5rem;font-weight:800;margin:3px 0}
.pole b small{font-size:.7rem;color:var(--mut);font-weight:500}
.pole .st{font-family:var(--head);font-size:.7rem;letter-spacing:.18em;font-weight:800}
.pole .bar{height:4px;background:#222;margin:8px 2px 0;overflow:hidden}
.pole .bar div{height:100%;background:linear-gradient(90deg,var(--red),var(--amber));transition:width .4s}
.pole.stby{border-top-color:var(--dred)}
.pole.assist{border-top-color:#ff8a2a;box-shadow:0 0 14px rgba(255,138,42,.14)}
.pole.full{border-top-color:var(--amber);box-shadow:0 0 18px rgba(255,200,87,.2)}
.pole .mv{font-family:var(--mono);font-size:.62rem;color:var(--mut);margin-top:7px;min-height:1em}
.pole .mv.act{color:var(--red2);font-weight:700}

.ring-wrap{display:flex;flex-direction:column;align-items:center;justify-content:center;height:calc(100% - 20px);gap:14px;padding-top:8px}
.ring{position:relative;width:176px;height:176px}
.ring svg{width:100%;height:100%;transform:rotate(-90deg)}
.ring .tr{stroke:#1f1f1f}
.ring .pg{stroke:var(--red);transition:stroke-dashoffset .8s cubic-bezier(.4,.1,.2,1);filter:drop-shadow(0 0 5px rgba(225,6,0,.55))}
.ring .c{position:absolute;inset:0;display:flex;flex-direction:column;align-items:center;justify-content:center}
.ring .c b{font-family:var(--mono);font-size:2.5rem;font-weight:800;line-height:1}
.ring .c .lbl{margin-top:4px}
.cmp{width:100%;font-family:var(--mono);font-size:.72rem;color:var(--mut)}
.cmp .t{height:7px;background:#1d1d1d;margin:5px 0 11px;overflow:hidden}
.cmp .t div{height:100%;transition:width .6s}
.cmp .a{background:var(--red)}
.cmp .b{background:#4a4a4a}
.cmp span{display:flex;justify-content:space-between}

.m{display:flex;flex-direction:column;gap:7px}
.m .v{font-family:var(--mono);font-size:1.65rem;font-weight:800;letter-spacing:-.02em}
.m .v small{font-size:.72rem;color:var(--red2);font-weight:700;margin-left:4px;letter-spacing:.05em}

canvas{width:100%;height:170px;display:block;margin-top:10px;background:#0a0a0a;border:1px solid var(--line)}
.btns{display:flex;gap:8px;flex-wrap:wrap;margin-top:12px;align-items:center}
button{font-family:var(--head);font-weight:800;font-size:.82rem;letter-spacing:.14em;text-transform:uppercase;padding:11px 18px;border:0;cursor:pointer;color:#fff;background:var(--red);
  clip-path:polygon(0 0,calc(100% - 10px) 0,100% 10px,100% 100%,10px 100%,0 calc(100% - 10px));transition:transform .15s,background .15s}
button:hover{background:var(--red2)}
button:active{transform:scale(.96)}
button.sec{background:#1c1c1c;color:var(--tx);box-shadow:inset 0 0 0 1px #333}
button.sec:hover{background:#262626}
.msg{color:var(--mut);font-family:var(--mono);font-size:.72rem;margin-left:4px}

#alert{display:none;align-items:center;gap:12px;margin-bottom:12px;padding:13px 16px;border:1px solid var(--red2);border-left:5px solid var(--red2);font-weight:700;font-size:.86rem;
  background:repeating-linear-gradient(135deg,rgba(225,6,0,.3) 0 14px,rgba(225,6,0,.14) 14px 28px);animation:blink 1s infinite}
#alert.show{display:flex}
@keyframes blink{50%{box-shadow:0 0 24px rgba(255,42,31,.55)}}
#alert .ic{font-family:var(--head);font-size:1.5rem;font-weight:900;color:#fff;background:var(--red);width:34px;height:34px;display:grid;place-items:center;flex:none}

footer{margin-top:26px;text-align:center;color:var(--mut);font-family:var(--head);font-size:.74rem;letter-spacing:.22em;text-transform:uppercase}
footer .logo{width:170px;height:auto;display:block;margin:10px auto 8px;opacity:.95}
footer .sub{font-family:var(--mono);letter-spacing:.04em;text-transform:none;font-size:.68rem}
</style>
</head>
<body>
<div class="bg"></div>

<div id="splash">
  <div id="splashLogo"></div>
  <div class="tag">Smart Street Lighting</div>
  <div class="load"><i></i></div>
</div>

<div class="wrap">
  <header>
    <div class="brand">
      <div id="hdrLogo"></div>
      <small>Smart Street Lighting · SMKN 4 Malang</small>
    </div>
    <div class="chips">
      <span class="chip"><span class="dot" id="dot"></span><span id="conn">menghubungkan</span></span>
      <span class="chip" id="modeChip">--</span>
    </div>
  </header>

  <div id="alert"><div class="ic">!</div><div>PERINGATAN GANGGUAN<div style="font-weight:400;font-size:.78rem;opacity:.92;margin-top:2px">Arus di bawah batas normal. Kemungkinan ada lampu rusak atau rangkaian putus.</div></div></div>

  <div class="g2">
    <section class="card">
      <div class="scene-head">
        <div class="lbl">Simulasi jalan langsung</div>
        <div class="dir" id="dir">ARAH: -</div>
      </div>
      <div class="scene-wrap"><svg id="scene" viewBox="0 0 700 280"></svg></div>
      <div class="poles" id="poles"></div>
    </section>

    <section class="card">
      <div class="lbl">Penghematan energi</div>
      <div class="ring-wrap">
        <div class="ring">
          <svg viewBox="0 0 120 120">
            <circle class="tr" cx="60" cy="60" r="52" fill="none" stroke-width="9"/>
            <circle class="pg" id="ring" cx="60" cy="60" r="52" fill="none" stroke-width="9" stroke-dasharray="326.7" stroke-dashoffset="326.7"/>
          </svg>
          <div class="c"><b id="sv">0%</b><span class="lbl">hemat</span></div>
        </div>
        <div class="cmp">
          <span><span>SISTEM AETHRON</span><span id="eT">0 Wh</span></span><div class="t"><div class="a" id="eA" style="width:0"></div></div>
          <span><span>LAMPU 100% TERUS</span><span id="eB">0 Wh</span></span><div class="t"><div class="b" id="eC" style="width:100%"></div></div>
        </div>
      </div>
    </section>
  </div>

  <div class="g4">
    <div class="card m"><div class="lbl">Tegangan</div><div class="v"><span id="v">0</span><small>V</small></div></div>
    <div class="card m"><div class="lbl">Arus</div><div class="v"><span id="i">0</span><small>mA</small></div></div>
    <div class="card m"><div class="lbl">Daya</div><div class="v"><span id="pw">0</span><small>mW</small></div></div>
    <div class="card m"><div class="lbl">Energi</div><div class="v"><span id="e">0</span><small>Wh</small></div></div>
  </div>

  <section class="card row">
    <div style="display:flex;justify-content:space-between;align-items:center;flex-wrap:wrap;gap:6px">
      <div class="lbl">Grafik daya real-time · 2 menit</div>
      <div class="lbl" id="ldr" style="color:var(--red2)">LDR: -</div>
    </div>
    <canvas id="chart"></canvas>
    <div class="btns">
      <button onclick="cal()">Kalibrasi baseline</button>
      <button class="sec" onclick="resetE()">Reset energi</button>
      <span class="msg" id="msg"></span>
    </div>
  </section>

  <footer>
    <div>Dibuat oleh tim</div>
    <div id="ftLogo"></div>
    <div class="sub">SMK Negeri 4 Malang · 2026 · <span id="up">-</span></div>
  </footer>
</div>

<script>const $=s=>document.querySelector(s);
const XS=[130,350,570];

const LOGO_L=[
  [46,'M0 44 L16 0 H30 L46 44 H34.5 L32 36.5 H14 L11.5 44 Z M17 27 H29 L25.5 11 H20.5 Z','evenodd'],
  [40,'M0 0 H42 L34 8.5 H11.5 V16 H33 L27.5 24 H11.5 V35.5 H40 L32 44 H0 Z','nonzero'],
  [50,'M0 0 H50 L40.5 9.5 H30.5 V40 L24 54 L17.5 40 V9.5 H9.5 Z','nonzero'],
  [40,'M0 0 H11.5 V15 H28.5 V0 H40 V44 H28.5 V27 H11.5 V44 H0 Z','nonzero'],
  [42,'M0 0 H31 L41 8 V19 L33 26 L43 44 H30 L22.5 29 H11.5 V44 H0 Z M11.5 9 V19 H26 L28.5 17 V11 L26 9 Z','evenodd'],
  [42,'M9.5 0 H32.5 L42 9.5 V34.5 L32.5 44 H9.5 L0 34.5 V9.5 Z M12.5 10 H29.5 L30.5 11 V33 L29.5 34 H12.5 L11.5 33 V11 Z','evenodd'],
  [42,'M0 0 H12 L29.5 25.5 V0 H42 V44 H30 L12.5 18.5 V44 H0 Z','nonzero']
];
let LOGO_N=0;
function logo(anim){
  const id='lg'+(LOGO_N++);let x=0,g='',i=0;
  LOGO_L.forEach(l=>{
    g+=`<g transform="translate(${x} 0)"><path class="lt" style="--d:${(i*.07).toFixed(2)}s" d="${l[1]}" fill="url(#${id})" fill-rule="${l[2]}"/></g>`;
    x+=l[0]+7;i++;
  });
  const W=x-7;
  return `<svg class="logo${anim?' anim':''}" viewBox="-30 -6 470 72" role="img" aria-label="AETHRON">
    <defs><linearGradient id="${id}" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#fff"/><stop offset=".55" stop-color="#e6e6e6"/><stop offset="1" stop-color="#9a9a9a"/></linearGradient></defs>
    <g transform="translate(26 0)">
      <g class="wd"><polygon points="-40,56 ${W+12},56 ${W+40},49 -26,49" fill="#e10600"/>
      <polygon points="-12,62 ${W-30},62 ${W-18},59 0,59" fill="#7a0400"/>
      <polygon points="${W+20},62 ${W+52},62 ${W+60},59 ${W+28},59" fill="#e10600" opacity=".7"/></g>
      <g transform="skewX(-22) translate(24 0)">${g}</g>
    </g>
  </svg>`;
}
$('#splashLogo').innerHTML=logo(true);
$('#hdrLogo').innerHTML=logo(false);
$('#ftLogo').innerHTML=logo(false);

(function(){
  let s=`<defs>
    <linearGradient id="gN" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#030303"/><stop offset="1" stop-color="#220808"/></linearGradient>
    <linearGradient id="gD" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#1b6fd6"/><stop offset="1" stop-color="#a9ddff"/></linearGradient>
    <radialGradient id="glow"><stop offset="0" stop-color="#ffc857" stop-opacity=".9"/><stop offset="1" stop-color="#ffc857" stop-opacity="0"/></radialGradient>
    <linearGradient id="cone" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#ffc857" stop-opacity=".55"/><stop offset="1" stop-color="#ffc857" stop-opacity=".02"/></linearGradient>
  </defs>
  <rect id="skyD" width="700" height="280" fill="url(#gD)" opacity="0"/>
  <rect id="skyN" width="700" height="280" fill="url(#gN)"/>
  <g id="stars" fill="#fff">`;
  for(let k=0;k<34;k++){const x=(k*97)%700,y=(k*53)%120+6;s+=`<circle cx="${x}" cy="${y}" r="${(k%3)*.5+.6}" opacity="${.3+(k%4)*.15}"/>`;}
  s+=`</g>
  <g id="moon"><circle cx="620" cy="52" r="20" fill="#e8e8e8"/><circle cx="611" cy="47" r="20" fill="#0d0505" opacity=".95"/></g>
  <g id="sun" opacity="0"><circle cx="90" cy="64" r="40" fill="#fff3b0" opacity=".35"/><circle cx="90" cy="64" r="26" fill="#ffd84a"/></g>
  <g id="clouds" opacity="0" fill="#fff"><g opacity=".92"><ellipse cx="260" cy="58" rx="42" ry="13"/><ellipse cx="240" cy="50" rx="22" ry="12"/><ellipse cx="285" cy="48" rx="26" ry="14"/></g><g opacity=".8"><ellipse cx="480" cy="92" rx="48" ry="14"/><ellipse cx="458" cy="84" rx="24" ry="13"/><ellipse cx="505" cy="82" rx="28" ry="15"/></g><g opacity=".7"><ellipse cx="630" cy="40" rx="34" ry="10"/><ellipse cx="615" cy="34" rx="16" ry="9"/><ellipse cx="646" cy="33" rx="18" ry="10"/></g></g>
  <path id="hill" d="M0 196 L90 170 L170 192 L260 160 L360 190 L470 168 L580 190 L700 172 V204 H0Z" fill="#0b0707"/>
  <rect id="ground" y="200" width="700" height="80" fill="#0c0c0c"/>
  <rect y="200" width="700" height="4" fill="#e10600"/>
  <rect y="204" width="700" height="2" fill="#3a0806"/>
  <g stroke="#4a4a4a" stroke-width="3" stroke-dasharray="26 22"><line x1="0" y1="250" x2="700" y2="250"/></g>`;
  XS.forEach((x,i)=>{
    const lx=x+26,ly=96;
    s+=`<g id="pl${i}">
      <circle class="gl" cx="${lx}" cy="${ly+6}" r="80" fill="url(#glow)" opacity="0"/>
      <polygon class="cn" points="${lx-9},${ly+10} ${lx+9},${ly+10} ${lx+68},204 ${lx-68},204" fill="url(#cone)" opacity="0"/>
      <rect x="${x-3}" y="92" width="6" height="110" fill="#2a2a2a"/>
      <rect x="${x-3}" y="90" width="34" height="5" fill="#2a2a2a"/>
      <path d="M${lx-13} ${ly-1} h26 l-4 9 h-18z" fill="#444"/>
      <ellipse class="bl" cx="${lx}" cy="${ly+8}" rx="9" ry="3.6" fill="#ffc857" opacity=".2"/>
      <g class="pp" opacity="0" style="transition:opacity .3s"><circle cx="${x+10}" cy="216" r="6" fill="#ff3b30"/><rect x="${x+5}" y="223" width="10" height="20" rx="3" fill="#ff3b30"/></g>
      <text x="${x+10}" y="270" text-anchor="middle" fill="#6a6a6a" font-size="13" font-weight="700" letter-spacing="3" font-family="Arial Narrow,Arial,sans-serif">TIANG ${i+1}</text>
    </g>`;
  });
  $('#scene').innerHTML=s;
  $('#poles').innerHTML=[0,1,2].map(i=>`<div class="pole" id="pc${i}"><div class="lbl">Tiang ${i+1}</div><b><span id="pp${i}">0</span><small>%</small></b><div class="st" id="ps${i}">-</div><div class="bar"><div id="pb${i}"></div></div><div class="mv" id="pm${i}">-</div></div>`).join('');
})();

const hist=[];const MAXH=120;
function stateOf(p){return p<5?['PADAM','#666','off']:p<50?['SIAGA','#d6453d','stby']:p<85?['MENYAMBUT','#ff8a2a','assist']:['AKTIF','#ffc857','full'];}
function fmtUp(s){const h=Math.floor(s/3600),m=Math.floor(s%3600/60);return 'aktif '+h+'j '+m+'m '+(s%60)+'d';}

function draw(){
  const c=$('#chart'),dpr=window.devicePixelRatio||1,W=c.clientWidth,H=c.clientHeight;
  if(!W)return;c.width=W*dpr;c.height=H*dpr;
  const x=c.getContext('2d');x.scale(dpr,dpr);
  x.clearRect(0,0,W,H);
  const mx=Math.max(20,...hist)*1.2;
  x.strokeStyle='rgba(255,255,255,.06)';x.lineWidth=1;
  for(let k=1;k<4;k++){x.beginPath();x.moveTo(0,H*k/4);x.lineTo(W,H*k/4);x.stroke();}
  x.fillStyle='#8a8a8a';x.font='11px ui-monospace,Consolas,monospace';x.fillText(mx.toFixed(0)+' mW',8,15);
  if(hist.length<2)return;
  const pt=(v,n)=>[n*W/(MAXH-1),H-6-(v/mx)*(H-16)];
  x.beginPath();hist.forEach((v,n)=>{const[p,q]=pt(v,n);n?x.lineTo(p,q):x.moveTo(p,q);});
  x.strokeStyle='#ff2a1f';x.lineWidth=2.4;x.lineJoin='miter';x.stroke();
  x.lineTo(pt(0,hist.length-1)[0],H);x.lineTo(0,H);x.closePath();
  const fg=x.createLinearGradient(0,0,0,H);fg.addColorStop(0,'rgba(225,6,0,.38)');fg.addColorStop(1,'rgba(225,6,0,0)');
  x.fillStyle=fg;x.fill();
}

function render(d){
  const night=d.night;
  $('#skyN').style.opacity=night?1:0;$('#skyD').style.opacity=night?0:1;
  $('#stars').style.opacity=night?1:0;$('#moon').style.opacity=night?1:0;$('#sun').style.opacity=night?0:1;
  $('#clouds').style.opacity=night?0:1;
  $('#hill').style.fill=night?'#0b0707':'#2f7d46';$('#ground').style.fill=night?'#0c0c0c':'#2c2c2c';
  const mc=$('#modeChip');mc.textContent=night?'MALAM':'SIANG';mc.style.borderLeftColor=night?'#e10600':'#ffc857';
  $('#ldr').textContent='LDR GELAP: '+d.dark.toFixed(0)+'%';
  $('#dir').textContent=d.dir>0?'ARAH: TIANG 1 → 3':d.dir<0?'ARAH: TIANG 3 → 1':'ARAH: -';
  for(let k=0;k<3;k++){
    const p=d.lamps[k],st=stateOf(p),g=$('#pl'+k);
    g.querySelector('.gl').setAttribute('opacity',(p/100).toFixed(2));
    g.querySelector('.cn').setAttribute('opacity',(p/100).toFixed(2));
    g.querySelector('.bl').setAttribute('opacity',(.2+.8*p/100).toFixed(2));
    g.querySelector('.pp').setAttribute('opacity',d.pir[k]?1:0);
    $('#pp'+k).textContent=p.toFixed(0);$('#pb'+k).style.width=p+'%';
    const s=$('#ps'+k);s.textContent=st[0];s.style.color=st[1];
    $('#pc'+k).className='pole '+st[2];
    const m=$('#pm'+k);m.textContent=d.pir[k]?'● GERAKAN':'tidak ada gerakan';m.className='mv'+(d.pir[k]?' act':'');
  }
  $('#v').textContent=d.v.toFixed(2);$('#i').textContent=d.i.toFixed(1);
  $('#pw').textContent=d.p.toFixed(1);$('#e').textContent=d.e.toFixed(3);
  const sv=Math.max(0,Math.min(100,d.save));
  $('#sv').textContent=sv.toFixed(0)+'%';
  $('#ring').style.strokeDashoffset=326.7*(1-sv/100);
  $('#eT').textContent=d.e.toFixed(3)+' Wh';$('#eB').textContent=d.eb.toFixed(3)+' Wh';
  $('#eA').style.width=(d.eb>0?Math.min(100,d.e/d.eb*100):0)+'%';
  $('#alert').className=d.fault?'show':'';
  $('#up').textContent=fmtUp(d.up);
  if(d.cal)$('#msg').textContent=d.cal;
  hist.push(d.p);if(hist.length>MAXH)hist.shift();draw();
}

const demo={e:0,eb:0,cur:[30,30,30],t0:Date.now(),last:Date.now(),pole:-1,seen:0,dir:1,dirAt:0};
function demoData(){
  const now=Date.now(),dt=(now-demo.last)/3600000;demo.last=now;
  const t=((now-demo.t0)/1000)%28;
  const pos=(t>3&&t<11)?(t-3)/8*2.2-0.1:(t>16&&t<24)?2.1-(t-16)/8*2.2:-9;
  const dir=(t>3&&t<11)?1:(t>16&&t<24)?-1:0;
  const pir=[0,1,2].map(i=>Math.abs(pos-i)<0.45);

  pir.forEach((a,i)=>{if(a){demo.pole=i;demo.seen=now;}});
  if(dir){demo.dir=dir;demo.dirAt=now;}
  const tg=[30,30,30];
  if(demo.pole>=0&&now-demo.seen<5000){
    tg[demo.pole]=100;
    let j=demo.pole+(demo.dir||1);
    if((j<0||j>2)&&now-demo.dirAt>=5000)j=demo.pole-(demo.dir||1);
    if(j>=0&&j<3)tg[j]=70;
  }
  for(let i=0;i<3;i++){const df=tg[i]-demo.cur[i];demo.cur[i]+=df>0?Math.min(df,70):Math.max(df,-20);}
  const sum=demo.cur.reduce((a,b)=>a+b,0)/100,I=12*sum,V=4.98,P=I*V;
  demo.e+=P/1000*dt;demo.eb+=(3*12*V)/1000*dt;
  return{night:true,dark:86,dir,lamps:demo.cur.slice(),pir,v:V,i:I,p:P,e:demo.e*1,eb:demo.eb,
    save:demo.eb>0?(1-demo.e/demo.eb)*100:0,fault:false,up:Math.floor((now-demo.t0)/1000),cal:''};
}

let fails=0,isDemo=false;
async function tick(){
  try{
    const r=await fetch('/api/status',{cache:'no-store'});
    if(!r.ok)throw 0;
    const d=await r.json();fails=0;isDemo=false;
    $('#dot').className='dot on';$('#conn').textContent='terhubung ke alat';
    render(d);
  }catch(e){
    if(++fails>=2){
      isDemo=true;$('#dot').className='dot demo';$('#conn').textContent='mode demo';
      render(demoData());
    }
  }
}
async function cal(){
  if(isDemo){$('#msg').textContent='Tidak tersedia di mode demo';return;}
  await fetch('/api/calibrate',{method:'POST'});$('#msg').textContent='Kalibrasi dimulai...';
}
async function resetE(){
  if(isDemo){demo.e=0;demo.eb=0;$('#msg').textContent='Energi demo direset';return;}
  await fetch('/api/reset',{method:'POST'});$('#msg').textContent='Energi direset';
}
window.addEventListener('resize',draw);
setTimeout(()=>$('#splash').classList.add('hide'),1900);
setInterval(tick,1000);tick();
</script>
</body>
</html>
)rawliteral";
