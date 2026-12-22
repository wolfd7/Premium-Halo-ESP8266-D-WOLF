// webpage.h - generated from page.html (Sinhala single-page UI)
#pragma once
#include <pgmspace.h>
const char PAGE_HTML[] PROGMEM = R"HTML(<!DOCTYPE html><html lang="si"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1,viewport-fit=cover">
<meta name="theme-color" content="#f2e4d2">
<link rel="manifest" href="/manifest.json">
<link rel="icon" type="image/png" href="/icon-192.png">
<link rel="apple-touch-icon" href="/icon-192.png">
<meta name="mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-capable" content="yes">
<meta name="apple-mobile-web-app-title" content="බුදුරැස්">
<meta name="apple-mobile-web-app-status-bar-style" content="default">
<title>බෝසෙවන බුදුරැස් මාලාව</title>
<style>
:root{--bg1:#f2e4d2;--bg2:#f8eedb;--card:rgba(255,251,241,.94);--line:rgba(190,150,70,.28);--gold:#c99a3c;--gold2:#a8791f;--ink:#3a2a12;--mute:#8a7752;--dark:#211a14}
*{box-sizing:border-box;letter-spacing:0;-webkit-tap-highlight-color:transparent}
html,body{margin:0}
body{background:linear-gradient(#f2e4d2,#f8eedb 40%,#f6e9d2);color:var(--ink);font-family:"Noto Sans Sinhala","Iskoola Pota","Nirmala UI",system-ui,sans-serif;font-size:16px;line-height:1.45;max-width:520px;margin:0 auto;min-height:100vh;padding-bottom:150px;position:relative;overflow-x:hidden}
button,select,input{font:inherit;color:inherit}
button{cursor:pointer}
svg{display:block}
.hero{position:relative;width:100%;aspect-ratio:900/394;background:url(/hero.jpg) center/cover no-repeat,#f2e4d2}
.hero:after{content:"";position:absolute;left:0;right:0;bottom:-1px;height:14%;background:linear-gradient(rgba(249,232,208,0),#f9e8d0)}
.top{position:absolute;left:0;right:0;top:0;display:flex;justify-content:space-between;align-items:center;padding:14px 14px 0;z-index:5}
.top.solid{position:sticky;background:linear-gradient(#f2e4d2 70%,rgba(242,228,210,0));padding-bottom:12px}
.top h1{font-size:20px;margin:0;font-weight:700}
.glass{background:rgba(248,241,226,.9);border:1px solid rgba(255,255,255,.6);box-shadow:0 4px 16px rgba(120,90,30,.18);backdrop-filter:blur(8px);-webkit-backdrop-filter:blur(8px)}
.menu{width:52px;height:52px;border-radius:16px;display:grid;place-items:center;border:0}
.pill{height:44px;border-radius:22px;padding:0 18px;display:flex;align-items:center;gap:10px;font-weight:600;font-size:15px}
.dot{width:14px;height:14px;border-radius:50%;background:#3fae3a;box-shadow:0 0 0 3px rgba(63,174,58,.2)}
.dot.off{background:#b9ac96;box-shadow:none}
.slogan{text-align:center;font-size:min(5.4vw,26px);white-space:nowrap;line-height:1.35;font-weight:800;color:#4a3210;margin:6px 14px 2px;text-shadow:0 1px 0 rgba(255,255,255,.6)}
.div{display:flex;align-items:center;gap:12px;margin:6px 22px 16px}
.div i{flex:1;height:1px;background:linear-gradient(90deg,transparent,var(--gold))}
.div i:last-child{background:linear-gradient(90deg,var(--gold),transparent)}
.card{background:var(--card);border:1px solid var(--line);border-radius:26px;padding:18px;margin:0 14px 14px;box-shadow:0 8px 22px rgba(150,110,40,.1);position:relative}
.card h2{font-size:17px;margin:0 0 12px;color:var(--ink)}
.row{display:flex;align-items:center;gap:14px}
.grow{flex:1;min-width:0}
.t1{font-size:19px;font-weight:700;line-height:1.25}
.t2{font-size:14px;color:var(--mute)}
.ico{width:64px;height:64px;border-radius:50%;background:radial-gradient(#f4e4bf,#ecd7a6);border:2px solid #f6ecd0;display:grid;place-items:center;flex:none}
.play{width:64px;height:48px;border-radius:24px;border:0;background:linear-gradient(#d7ae55,#b98a2c);display:grid;place-items:center;box-shadow:0 6px 14px rgba(170,120,30,.35);flex:none}
.chips{display:flex;gap:10px;margin-top:16px}
.chip{flex:1;white-space:nowrap;padding:0 4px;height:46px;border-radius:23px;border:1px solid var(--line);background:rgba(240,228,205,.7);display:flex;align-items:center;justify-content:center;gap:5px;font-size:14px;color:var(--mute)}
.chip.on{background:linear-gradient(#d7ae55,#bd8f31);color:#fff;border-color:transparent;font-weight:700}
.sunrow{display:flex;align-items:center;gap:14px}
.val{min-width:76px;height:50px;border-radius:18px;background:rgba(236,224,200,.8);display:grid;place-items:center;font-size:20px;font-weight:600;flex:none}
input[type=range]{-webkit-appearance:none;appearance:none;width:100%;height:30px;background:transparent;margin:0;--p:50%}
input[type=range]::-webkit-slider-runnable-track{height:12px;border-radius:6px;background:linear-gradient(90deg,#d5a843 var(--p),#e9dcc3 var(--p))}
input[type=range]::-moz-range-track{height:12px;border-radius:6px;background:#e9dcc3}
input[type=range]::-moz-range-progress{height:12px;border-radius:6px;background:#d5a843}
input[type=range]::-webkit-slider-thumb{-webkit-appearance:none;width:30px;height:30px;border-radius:50%;background:#fff;border:2px solid #e3c987;margin-top:-9px;box-shadow:0 3px 8px rgba(100,70,10,.3)}
input[type=range]::-moz-range-thumb{width:26px;height:26px;border-radius:50%;background:#fff;border:2px solid #e3c987;box-shadow:0 3px 8px rgba(100,70,10,.3)}
.sch{display:flex;align-items:center;gap:14px;width:100%;text-align:left;background:var(--card);border:1px solid var(--line);border-radius:26px;padding:18px;margin:0 0 14px;box-shadow:0 8px 22px rgba(150,110,40,.1)}
.wrap{padding:0 14px}
.warn{margin:0 14px 14px;padding:12px 16px;border-radius:18px;background:#fbe3c8;border:1px solid #e9b98a;color:#7a3a10;font-weight:600}
.opt{display:flex;align-items:center;justify-content:space-between;width:100%;text-align:left;border:1.5px solid #e6d6b2;background:rgba(250,243,228,.7);border-radius:22px;padding:14px 18px;margin-bottom:12px}
.opt b{display:block;font-size:19px}
.opt span{font-size:15px;color:var(--mute)}
.opt.on{background:#f6e1b6;border-color:#c99a3c}
.rad{width:46px;height:46px;border-radius:50%;border:3px solid #dcc79a;flex:none;display:grid;place-items:center}
.opt.on .rad{background:#c99a3c;border-color:#c99a3c}
.opt.on .rad:after{content:"";width:12px;height:22px;border:solid #fff;border-width:0 4px 4px 0;transform:rotate(45deg) translate(-2px,-2px)}
.ends{display:flex;justify-content:space-between;color:var(--mute);font-size:15px;margin-top:4px}
canvas{width:100%;aspect-ratio:1;background:radial-gradient(#1b1610,#0d0a07);border-radius:50%;display:block;max-width:300px;margin:0 auto;box-shadow:0 0 0 6px #e6d2a0,0 10px 30px rgba(120,80,10,.3)}
.seg{display:flex;gap:8px;margin-top:12px}
.seg button{flex:1;padding:12px 8px;border-radius:16px;border:1.5px solid #e6d6b2;background:rgba(250,243,228,.7);font-size:14px}
.seg button.on{background:#f6e1b6;border-color:#c99a3c;font-weight:700}
.btn{display:block;width:100%;height:56px;border-radius:28px;border:0;background:linear-gradient(#e0b65c,#b98a2c);color:#fff;font-weight:700;font-size:18px;box-shadow:0 8px 18px rgba(170,120,30,.3);margin-top:14px;text-align:center;text-decoration:none;line-height:56px}
.btn.alt{background:rgba(250,243,228,.9);color:var(--gold2);border:1.5px solid #d8bb7a;box-shadow:none}
input[type=password],input[type=text],input[type=time]{width:100%;height:56px;border-radius:18px;border:1.5px solid #dcc79a;background:#fffaf0;padding:0 14px;font-size:20px}
label.l{display:block;color:var(--mute);font-size:15px;margin:14px 0 6px}
.view{display:none}.view.on{display:block}
.sw{position:relative;width:76px;height:44px;flex:none}
.sw input{position:absolute;opacity:0;inset:0;width:100%;height:100%;margin:0;z-index:2}
.sw s{position:absolute;inset:0;border-radius:22px;background:#d9ccb0;transition:.2s}
.sw s:after{content:"";position:absolute;top:4px;left:4px;width:36px;height:36px;border-radius:50%;background:#fff;box-shadow:0 2px 6px rgba(0,0,0,.25);transition:.2s}
.sw input:checked+s{background:linear-gradient(#d7ae55,#b98a2c)}
.sw input:checked+s:after{left:36px}
.sheet{position:fixed;left:50%;bottom:0;width:100%;max-width:520px;transform:translate(-50%,105%);background:#fbf3e4;border-radius:30px 30px 0 0;padding:22px 20px 30px;z-index:40;transition:transform .28s;box-shadow:0 -10px 40px rgba(0,0,0,.25)}
.sheet.open{transform:translate(-50%,0)}
.scrim{position:fixed;inset:0;background:rgba(30,20,10,.45);z-index:30;opacity:0;pointer-events:none;transition:.25s}
.scrim.open{opacity:1;pointer-events:auto}
.x{width:56px;height:56px;border-radius:50%;border:0;background:#eadfca;display:grid;place-items:center}
.two{display:grid;grid-template-columns:1fr 1fr;gap:14px}
.st{display:flex;justify-content:space-between;color:var(--mute);margin:14px 0 4px;font-size:15px}
#drawer{position:fixed;top:0;bottom:0;left:50%;width:78%;max-width:340px;margin-left:-260px;background:#f4e6cc;z-index:50;transform:translateX(-120%);transition:transform .28s;padding:22px;overflow:auto;box-shadow:6px 0 30px rgba(0,0,0,.3)}
@media(max-width:520px){#drawer{left:0;margin-left:0}}
#drawer.open{transform:none}
#drawer a{display:flex;gap:14px;align-items:center;padding:16px 4px;border-bottom:1px solid #e0cc9c;color:var(--ink);text-decoration:none;font-size:18px}
.nav{position:fixed;left:50%;bottom:0;width:100%;max-width:520px;transform:translateX(-50%);height:122px;z-index:20;pointer-events:none}
.nav>*{pointer-events:auto}
.nav .curve{position:absolute;left:0;bottom:0;width:100%;height:118px}
.nav .lot{position:absolute;left:50%;top:-6px;margin-left:-22px}
.nav .navlogo{position:absolute;left:50%;bottom:24px;width:128px;margin-left:-64px;border:0;background:none;padding:0}
.nav .navlogo img{width:128px;display:block}
.nav .in{position:absolute;left:8px;right:8px;bottom:18px;height:66px;display:flex;align-items:flex-end}
.nav .in button{flex:1;background:none;border:0;color:#e4d9c4;display:flex;flex-direction:column;align-items:center;gap:3px;font-size:12px;padding:0;white-space:nowrap}
.nav .in button.on{color:#f6b92e}
.nav .in button.on:after{content:"";width:52px;height:3px;border-radius:2px;background:#f6b92e;margin-top:3px}
.nav .gap{width:118px;flex:none}
.inst{margin:0 14px 14px;padding:14px 16px;border-radius:22px;background:#f8ebc9;border:1px solid #e0c37a;color:#4f3a14;display:none}
.inst b{font-size:16px}
.inst div{font-size:14px;line-height:1.4}
.inst .r{display:flex;gap:10px;margin-top:10px}
.inst button{flex:1;height:42px;border-radius:21px;border:1px solid #d8bb7a;background:#fff8e6;font-size:15px}
.inst button.g{background:linear-gradient(#e0b65c,#b98a2c);color:#fff;border:0;font-weight:700}
.breathbox{height:230px;display:grid;place-items:center}
.orb{width:150px;height:150px;border-radius:50%;background:radial-gradient(#fff6d8,#e8bd5d 60%,#c99a3c);box-shadow:0 0 50px rgba(240,184,60,.6);transform:scale(.6);transition:transform 4s ease-in-out}
.big{text-align:center;font-size:26px;font-weight:700;margin:8px 0 2px}
.foot{text-align:center;color:var(--mute);font-size:14px;padding:6px 14px 0}
.small{font-size:14px;color:var(--mute)}
</style></head><body>

<div id="v_home" class="view on">
 <div class="hero"><div class="top">
  <button class="menu glass" onclick="dr(1)" aria-label="menu"><svg width="28" height="28" viewBox="0 0 24 24" fill="none" stroke="#2b1d0a" stroke-width="2.6" stroke-linecap="round"><path d="M4 6h16M4 12h16M4 18h16"/></svg></button>
  <div class="pill glass"><span class="dot conn"></span><span class="connt">සම්බන්ධයි</span><svg width="30" height="30" viewBox="0 0 24 24" fill="none" stroke="#2b1d0a" stroke-width="2.4" stroke-linecap="round"><path d="M2.5 9a14 14 0 0 1 19 0M5.5 12.5a9.5 9.5 0 0 1 13 0M8.6 16a5 5 0 0 1 6.8 0"/><circle cx="12" cy="19.3" r="1.2" fill="#2b1d0a"/></svg></div>
 </div></div>
 <div class="slogan">අඳුර දුරලා දහම් ආලෝකය පැතිරේවා!</div>
 <div class="div"><i></i><svg width="46" height="30" viewBox="0 0 46 30" fill="none" stroke="#c99a3c" stroke-width="1.6"><path d="M23 4c-5 5-6 12 0 21 6-9 5-16 0-21zM23 25c-8-1-14-6-17-13 7-1 13 2 17 13zM23 25c8-1 14-6 17-13-7-1-13 2-17 13z"/></svg><i></i></div>
 <div id="warn" class="warn" style="display:none"></div>
 <div id="inst" class="inst"><b>මුල් තිරයට එක් කරන්න</b><div id="inst_t" style="margin-top:4px"></div><div class="r"><button class="g" id="inst_b" style="display:none" onclick="doInst()">දැන් එක් කරන්න</button><button onclick="instX()">පසුව</button></div></div>
 <div class="card">
  <div class="row"><div class="ico"><svg width="34" height="34" viewBox="0 0 32 32" fill="#b98a2c"><circle cx="16" cy="8" r="4.5"/><path d="M16 14c-4 0-6 2.5-6.5 6-3 .6-5 1.8-5 3.2C4.5 25.6 10 27 16 27s11.5-1.4 11.5-3.8c0-1.4-2-2.6-5-3.2C22 16.5 20 14 16 14z"/></svg></div>
   <div class="grow"><div class="t1" id="m_t">භාවනා ආරම්භ කරන්න</div><div class="t2" id="m_s">සිත සන්සුන් කර ගන්න...</div></div>
   <button class="play" id="m_play" onclick="medToggle()" aria-label="play"></button></div>
  <div class="chips" id="m_chips"></div>
 </div>
 <div class="card"><div class="sunrow"><svg width="48" height="48" viewBox="0 0 48 48" fill="none" stroke="#d3a23c" stroke-width="3" stroke-linecap="round"><circle cx="24" cy="24" r="8" fill="#d3a23c"/><path d="M24 5v6M24 37v6M5 24h6M37 24h6M10.5 10.5l4.2 4.2M33.3 33.3l4.2 4.2M10.5 37.5l4.2-4.2M33.3 14.7l4.2-4.2"/></svg>
  <div class="grow"><div style="font-size:18px;margin-bottom:2px">ආලෝක ප්‍රමාණය</div><input type="range" id="f_bright" min="10" max="100" oninput="brLive()"></div><div class="val" id="v_bright">70%</div></div></div>
 <div class="wrap"><button class="sch" onclick="sh(1)"><svg width="44" height="44" viewBox="0 0 44 44" fill="none" stroke="#a8791f" stroke-width="2.6" stroke-linecap="round"><rect x="6" y="9" width="32" height="28" rx="5"/><path d="M14 5v8M30 5v8M12 21h4M20 21h4M28 21h4M12 28h4M20 28h4M28 28h4"/></svg>
  <div class="grow"><div class="t1" style="font-size:18px">කාල සටහන</div><div style="font-size:20px;color:#5a4420" id="s_sum">-</div></div>
  <svg width="26" height="26" viewBox="0 0 24 24" fill="none" stroke="#a8791f" stroke-width="2.6" stroke-linecap="round"><path d="M9 5l7 7-7 7"/></svg></button></div>
</div>

<div id="v_med" class="view">
 <div class="top solid"><button class="menu glass" onclick="dr(1)"><svg width="28" height="28" viewBox="0 0 24 24" fill="none" stroke="#2b1d0a" stroke-width="2.6" stroke-linecap="round"><path d="M4 6h16M4 12h16M4 18h16"/></svg></button><h1>භාවනා</h1><div class="pill glass"><span class="dot conn"></span><span class="connt">සම්බන්ධයි</span></div></div>
 <div class="card" style="margin-top:6px"><div class="breathbox"><div class="orb" id="orb"></div></div>
  <div class="big" id="b_txt">සූදානම්</div><div class="t2" style="text-align:center" id="b_left">හුස්ම රටාවක් තෝරන්න</div></div>
 <div class="card"><h2>හුස්ම රටාව</h2>
  <button class="opt on" id="p0" onclick="pat(0)"><div><b>4 - 7 - 8</b><span>සන්සුන් හුස්ම (පෙරනිමි)</span></div><div class="rad"></div></button>
  <button class="opt" id="p1" onclick="pat(1)"><div><b>4 - 4 - 4 - 4</b><span>කොටු හුස්ම</span></div><div class="rad"></div></button>
  <h2 style="margin-top:6px">කාලය</h2><div class="chips" id="m_chips2"></div>
  <button class="btn" id="b_btn" onclick="medToggle()">ආරම්භ කරන්න</button>
  <div class="small" style="margin-top:12px">හුස්ම ගන්න: ආලෝකය පිටතින් ඇතුළට. රඳවන්න: මැදින් පිටතට පිරේ. පිටකරන්න: මැදින් පිටතට අඳුරු වේ.</div></div>
</div>

<div id="v_set" class="view">
 <div class="top solid"><button class="menu glass" onclick="dr(1)"><svg width="28" height="28" viewBox="0 0 24 24" fill="none" stroke="#2b1d0a" stroke-width="2.6" stroke-linecap="round"><path d="M4 6h16M4 12h16M4 18h16"/></svg></button><h1>සැකසුම්</h1><div class="pill glass"><span class="dot conn"></span><span class="connt">සම්බන්ධයි</span></div></div>
 <div class="card" style="margin-top:6px"><canvas id="cv" width="600" height="600"></canvas><div class="t2" style="text-align:center;margin-top:10px">පෙරදසුන (ඔබේ දුරකථනයේ)</div></div>
 <div class="card"><h2>ආලෝක රටා</h2><div id="anims"></div></div>
 <div class="card"><h2>වේගය</h2><input type="range" id="f_speed" min="1" max="5" oninput="spLive()"><div class="ends"><span>සෙමින්</span><span>වේගයෙන්</span></div></div>
 <div class="card"><h2>ආලෝක ආවරණය <span style="float:right;color:var(--gold2)" id="v_cov">100%</span></h2><input type="range" id="f_cov" min="0" max="100" oninput="covLive()">
  <div class="ends"><span>හිඩැසක්</span><span>සම්පූර්ණ වළල්ල</span></div>
  <div class="seg"><button id="g0" onclick="gap(0)">පහළ සිට (දක්ෂිණාවර්ත)</button><button id="g1" onclick="gap(1)">පහළ දෙපස</button></div>
  <div class="small" style="margin-top:10px">100% = සම්පූර්ණ වළල්ල. අඩු කරන විට පහළින් හිඩැසක් ඇති වේ.</div></div>
</div>

<div id="v_info" class="view">
 <div class="top solid"><button class="menu glass" onclick="dr(1)"><svg width="28" height="28" viewBox="0 0 24 24" fill="none" stroke="#2b1d0a" stroke-width="2.6" stroke-linecap="round"><path d="M4 6h16M4 12h16M4 18h16"/></svg></button><h1>තොරතුරු</h1><div class="pill glass"><span class="dot conn"></span><span class="connt">සම්බන්ධයි</span></div></div>
 <div class="card" style="margin-top:6px;text-align:center"><img src="/icon-192.png" width="96" height="96" alt="D WOLF LABS" style="border-radius:24px"><div class="t1" style="margin-top:8px">බෝසෙවන බුදුරැස් මාලාව</div><div class="t2">D WOLF LABS නිෂ්පාදනයකි - ශ්‍රී ලංකාව</div></div>
 <div class="card"><h2>තත්ත්වය</h2>
  <div class="st"><span>ආලෝකය</span><b id="i_on">-</b></div><div class="st"><span>උපාංග වේලාව</span><b id="i_time">-</b></div><div class="st"><span>උෂ්ණත්වය</span><b id="i_temp">-</b></div></div>
 <div class="card"><h2>සම්බන්ධ වන්න</h2>
  <a class="btn" href="whatsapp://send?phone=94742305206">WhatsApp: +94 74 230 5206</a>
  <button class="btn alt" onclick="showInst(1);go('home')">මුල් තිරයට එක් කරන්න (ඉකොනයක්)</button>
  <div class="st" style="margin-top:16px"><span>Instagram</span><b>ඉක්මනින්</b></div>
  <button class="btn alt" onclick="share()">මිතුරෙකුට බෙදාගන්න</button></div>
 <div class="card"><h2>Wi-Fi මුරපදය</h2><label class="l">නව මුරපදය (අක්ෂර 8ක් හෝ වැඩි)</label><input type="password" id="w_p">
  <button class="btn" onclick="wifi()">වෙනස් කරන්න</button><div class="small" id="w_msg" style="margin-top:10px">වෙනස් කළ පසු ඔබේ ෆෝනය නව මුරපදයෙන් නැවත සම්බන්ධ කරන්න.</div></div>
 <div class="foot">අඳුර දුරලා දහම් ආලෝකය පැතිරේවා!<br>D WOLF LABS නිෂ්පාදනයකි</div>
</div>

<div class="scrim" id="scrim" onclick="closeAll()"></div>
<div class="sheet" id="sheet">
 <div class="row" style="justify-content:space-between;margin-bottom:14px"><div class="t1" style="font-size:24px">කාල සටහන</div><button class="x" onclick="sh(0)"><svg width="22" height="22" viewBox="0 0 24 24" stroke="#4a3210" stroke-width="3" stroke-linecap="round"><path d="M5 5l14 14M19 5L5 19"/></svg></button></div>
 <div class="row" style="justify-content:space-between"><div style="font-size:19px">ස්වයංක්‍රීය කාල සටහන</div><label class="sw"><input type="checkbox" id="f_sched"><s></s></label></div>
 <div class="small" style="margin:8px 0 14px">ආලෝකය නියමිත වේලාවට ස්වයංක්‍රීයව දැල්වී නිවේ. (කාල සටහන නැති විට රටාව සෑම විටම දැල්වේ.)</div>
 <div class="two"><div><label class="l" style="margin-top:0">දල්වෙන වේලාව</label><input type="time" id="f_on"></div><div><label class="l" style="margin-top:0">නිවෙන වේලාව</label><input type="time" id="f_off"></div></div>
 <div class="st"><span id="sh_on">-</span><span id="sh_time">-</span></div>
 <button class="btn" onclick="saveSched()">සුරකින්න</button>
</div>

<div id="drawer">
 <div style="text-align:center;margin-bottom:10px"><img src="/icon-192.png" width="92" height="92" alt="D WOLF LABS" style="border-radius:22px"></div>
 <a href="#" onclick="go('home');return false">මුල් පිටුව</a><a href="#" onclick="go('med');return false">භාවනා</a><a href="#" onclick="go('set');return false">සැකසුම්</a><a href="#" onclick="go('info');return false">තොරතුරු / Wi-Fi මුරපදය</a>
 <div class="foot" style="margin-top:20px">අඳුර දුරලා දහම් ආලෝකය පැතිරේවා!<br>D WOLF LABS නිෂ්පාදනයකි</div>
</div>

<div class="nav"><svg class="curve" viewBox="0 0 520 118" preserveAspectRatio="none"><defs><linearGradient id="gl" x1="0" x2="1"><stop offset="0" stop-color="#8a5f14"/><stop offset=".5" stop-color="#e9bf5a"/><stop offset="1" stop-color="#8a5f14"/></linearGradient></defs><path d="M0 46C70 40 125 40 175 32C212 26 232 10 260 10C288 10 308 26 345 32C395 40 450 40 520 46V118H0Z" fill="#1d1a17"/><path d="M0 46C70 40 125 40 175 32C212 26 232 10 260 10C288 10 308 26 345 32C395 40 450 40 520 46" fill="none" stroke="url(#gl)" stroke-width="3"/></svg>
 <svg class="lot" width="44" height="26" viewBox="0 0 46 30" fill="none" stroke="#c99a3c" stroke-width="1.6"><path d="M23 4c-5 5-6 12 0 21 6-9 5-16 0-21zM23 25c-8-1-14-6-17-13 7-1 13 2 17 13zM23 25c8-1 14-6 17-13-7-1-13 2-17 13z"/></svg>
 <button class="navlogo" onclick="go('home')" aria-label="D WOLF LABS"><img src="/logo.png" alt="D WOLF LABS"></button>
 <div class="in"><button id="n_home" class="on" onclick="go('home')"><svg width="34" height="34" viewBox="0 0 24 24" fill="currentColor"><path d="M12 3L2 12h3v8h5v-5h4v5h5v-8h3z"/></svg>මුල් පිටුව</button>
  <button id="n_med" onclick="go('med')"><svg width="34" height="34" viewBox="0 0 46 30" fill="none" stroke="currentColor" stroke-width="2"><path d="M23 4c-5 5-6 12 0 21 6-9 5-16 0-21zM23 25c-8-1-14-6-17-13 7-1 13 2 17 13zM23 25c8-1 14-6 17-13-7-1-13 2-17 13z"/></svg>භාවනා</button>
  <div class="gap"></div>
  <button id="n_set" onclick="go('set')"><svg width="34" height="34" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round"><circle cx="12" cy="12" r="3.5"/><circle cx="12" cy="12" r="8"/><path d="M12 1.5v3M12 19.5v3M1.5 12h3M19.5 12h3M4.6 4.6l2.1 2.1M17.3 17.3l2.1 2.1M4.6 19.4l2.1-2.1M17.3 6.7l2.1-2.1"/></svg>සැකසුම්</button>
  <button id="n_info" onclick="go('info')"><svg width="34" height="34" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round"><circle cx="12" cy="12" r="9.5"/><path d="M12 11v6"/><circle cx="12" cy="7.5" r=".6" fill="currentColor"/></svg>තොරතුරු</button></div></div>

<script>
var AN=[["බුදුරැස් මාලාව","Buddha Halo"],["රන්වන් දිළිසීම","Golden Glow"],["සර්පිලාකාර රටාව","Spiral"],["ෂඩ්වර්ණ රැස්","Six Rays"],["නෙළුම් පිපීම","Lotus Bloom"],["ධර්ම චක්‍රය","Dharma Wheel"]];
var SP=[0.5,0.75,1,1.4,2];
var S=null,at=0,last=0,busy=0,medMin=5,medPat=0,ok=false;
function $(i){return document.getElementById(i)}
function pad(n){return ("0"+n).slice(-2)}
function t12(m){m=((m%1440)+1440)%1440;var h=Math.floor(m/60),a=h>=12?"PM":"AM",h2=h%12||12;return pad(h2)+":"+pad(m%60)+" "+a}
function t24(m){m=((m%1440)+1440)%1440;return pad(Math.floor(m/60))+":"+pad(m%60)}
function pm(s){var a=(s||"00:00").split(":");return (+a[0])*60+(+a[1])}
function q(o){return Object.keys(o).map(function(k){return k+"="+encodeURIComponent(o[k])}).join("&")}
function setP(e){e.style.setProperty("--p",((e.value-e.min)/(e.max-e.min)*100)+"%")}
function call(p,o){busy=Date.now()+2500;return fetch(p+"?"+q(o||{})).catch(function(){})}
// ----- navigation -----
function go(v){["home","med","set","info"].forEach(function(n){$("v_"+n).className="view"+(n==v?" on":"");$("n_"+n).className=n==v?"on":""});closeAll();window.scrollTo(0,0)}
function dr(o){$("drawer").className=o?"open":"";$("scrim").className="scrim"+(o?" open":"")}
function sh(o){$("sheet").className="sheet"+(o?" open":"");$("scrim").className="scrim"+(o?" open":"")}
function closeAll(){dr(0);sh(0)}
// ----- controls -----
function mkChips(id){var h="";[5,10,15].forEach(function(m){h+='<button class="chip'+(m==medMin?" on":"")+'" onclick="medMinSet('+m+')"><svg width="20" height="20" viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="2.4" stroke-linecap="round"><circle cx="12" cy="12" r="9"/><path d="M12 7v5l3 2"/></svg>'+m+' මිනිත්තු</button>'});$(id).innerHTML=h}
function medMinSet(m){medMin=m;mkChips("m_chips");mkChips("m_chips2")}
function pat(p){medPat=p;$("p0").className="opt"+(p==0?" on":"");$("p1").className="opt"+(p==1?" on":"")}
function medToggle(){var on=S&&S.breath&&S.breath.on;call("/api/breath",{run:on?0:1,pat:medPat,min:medMin}).then(poll)}
function brLive(){var e=$("f_bright");setP(e);$("v_bright").textContent=e.value+"%";clearTimeout(brLive.t);brLive.t=setTimeout(function(){call("/api/set",{bright:e.value})},120)}
function spLive(){var e=$("f_speed");setP(e);call("/api/set",{speed:e.value})}
function covLive(){var e=$("f_cov");setP(e);$("v_cov").textContent=e.value+"%";clearTimeout(covLive.t);covLive.t=setTimeout(function(){call("/api/set",{cov:e.value,gap:S?S.gap:0})},120)}
function gap(g){if(S)S.gap=g;$("g0").className=g==0?"on":"";$("g1").className=g==1?"on":"";call("/api/set",{gap:g,cov:$("f_cov").value})}
function pick(i){if(S)S.anim=i;drawList();call("/api/set",{anim:i})}
function drawList(){var h="";AN.forEach(function(a,i){h+='<button class="opt'+(S&&S.anim==i?" on":"")+'" onclick="pick('+i+')"><div><b>'+a[0]+'</b><span>'+a[1]+'</span></div><div class="rad"></div></button>'});$("anims").innerHTML=h}
function saveSched(){call("/api/set",{sched:$("f_sched").checked?1:0,on:pm($("f_on").value),off:pm($("f_off").value)}).then(function(){sh(0);poll()})}
function wifi(){var p=$("w_p").value;if(p.length<8){$("w_msg").textContent="අවම වශයෙන් අක්ෂර 8ක් අවශ්‍යයි";return}fetch("/api/wifi?p="+encodeURIComponent(p)).then(function(){$("w_msg").textContent="වෙනස් කරන ලදී. නව මුරපදයෙන් නැවත සම්බන්ධ වන්න."}).catch(function(){})}
function share(){var t="බෝසෙවන බුදුරැස් මාලාව - බුද්ධ ප්‍රතිමාව පිටුපස ආලෝකමත් කරන, D WOLF LABS නිෂ්පාදනයක්. විස්තර සඳහා WhatsApp: +94 74 230 5206";location.href="whatsapp://send?text="+encodeURIComponent(t)}
// ----- state -----
var PH=["හුස්ම ගන්න","රඳවා ගන්න","හුස්ම පිටකරන්න","විවේක ගන්න"],DUR=[[4,7,8,0],[4,4,4,4]];
function poll(){fetch("/api/state",{cache:"no-store"}).then(function(r){return r.json()}).then(function(s){ok=true;S=s;ui()}).catch(function(){ok=false;conn()})}
function conn(){document.querySelectorAll(".dot").forEach(function(d){d.className="dot conn"+(ok?"":" off")});document.querySelectorAll(".connt").forEach(function(t){t.textContent=ok?"සම්බන්ධයි":"සම්බන්ධ නැත"})}
function ui(){conn();var fresh=Date.now()>busy;
if(fresh){$("f_bright").value=S.bright;setP($("f_bright"));$("v_bright").textContent=S.bright+"%";
$("f_speed").value=S.speed;setP($("f_speed"));$("f_cov").value=S.cov;setP($("f_cov"));$("v_cov").textContent=S.cov+"%";gap2(S.gap);drawList()}
if(!$("sheet").className.match("open")){$("f_sched").checked=!!S.sched;$("f_on").value=t24(S.onM);$("f_off").value=t24(S.offM)}
$("s_sum").textContent=S.sched?(t12(S.onM)+" - "+t12(S.offM)):"නැත (සෑම විටම දැල්වේ)";
$("sh_on").textContent="දැන්: "+(S.on?"දැල්වී ඇත":"නිවී ඇත");$("sh_time").textContent="උපාංග වේලාව "+(S.timeSet?t24(S.now):"-");
$("i_on").textContent=S.on?"දැල්වී ඇත":"නිවී ඇත";$("i_time").textContent=S.timeSet?t12(S.now):"ෆෝනයෙන් ලබාගෙන නැත";
var tt=["සාමාන්‍යයි","උණුසුම්: දීප්තිය අඩු කර ඇත","ඉහළයි: ආරක්ෂිතව නිවා ඇත","සංවේදකය පරීක්ෂා කරන්න"][S.temp]||"-";$("i_temp").textContent=tt;
var w=$("warn");if(S.temp>0){w.style.display="block";w.textContent="උෂ්ණත්වය: "+tt}else w.style.display="none";
var b=S.breath,on=b&&b.on;
$("m_play").innerHTML=on?'<svg width="22" height="22" viewBox="0 0 24 24" fill="#fff"><rect x="5" y="5" width="14" height="14" rx="2"/></svg>':'<svg width="26" height="26" viewBox="0 0 24 24" fill="#fff"><path d="M7 4l13 8-13 8z"/></svg>';
$("b_btn").textContent=on?"නවත්වන්න":"ආරම්භ කරන්න";
if(on){$("m_t").textContent=PH[b.ph];$("m_s").textContent="ඉතිරි: "+Math.floor(b.left/60)+":"+pad(b.left%60);$("b_txt").textContent=PH[b.ph];$("b_left").textContent="ඉතිරි: "+Math.floor(b.left/60)+":"+pad(b.left%60);orb(b.ph)}
else{$("m_t").textContent="භාවනා ආරම්භ කරන්න";$("m_s").textContent="සිත සන්සුන් කර ගන්න...";$("b_txt").textContent="සූදානම්";$("b_left").textContent="හුස්ම රටාවක් තෝරන්න";var o=$("orb");o.style.transitionDuration="1s";o.style.transform="scale(.6)"}
clearTimeout(poll.t);poll.t=setTimeout(poll,on?1000:2500)}
function gap2(g){$("g0").className=g==0?"on":"";$("g1").className=g==1?"on":""}
var lastPh=-1;function orb(ph){if(ph==lastPh)return;lastPh=ph;var o=$("orb"),d=DUR[medPat][ph]||1;o.style.transitionDuration=(ph==1?0.5:d)+"s";o.style.transform=ph==0||ph==1?"scale(1.15)":"scale(.6)"}
// ----- add to home screen -----
var dip=null;
function standalone(){return (window.matchMedia&&matchMedia("(display-mode: standalone)").matches)||navigator.standalone===true}
window.addEventListener("beforeinstallprompt",function(e){e.preventDefault();dip=e;showInst()});
function showInst(force){if(standalone())return;try{if(!force&&localStorage.getItem("instX"))return}catch(e){}
var ios=/iphone|ipad|ipod/i.test(navigator.userAgent),t;
if(dip){t="මෙම යෙදුම ඔබේ දුරකථනයේ ඉකොනයක් ලෙස එක් කරන්න.";$("inst_b").style.display="block"}
else if(ios)t="Safari හි පහළ Share බොත්තම (⬆) ඔබා, ‘Add to Home Screen’ තෝරන්න.";
else t="Chrome හි ඉහළ දකුණු මෙනුව (⋮) ඔබා, ‘Add to Home screen’ (හෝ ‘Install app’) තෝරන්න.";
$("inst_t").textContent=t;$("inst").style.display="block"}
function doInst(){if(dip){dip.prompt();dip=null}$("inst").style.display="none"}
function instX(){$("inst").style.display="none";try{localStorage.setItem("instX","1")}catch(e){}}
setTimeout(function(){showInst()},1500);
//PREVIEW-START
var NS=36,NR=9;
var F5=[[0,70,255],[255,200,0],[255,0,0],[255,255,255],[255,90,0]];
function cl(v,a,b){a=a===undefined?0:a;b=b===undefined?1:b;return v<a?a:(v>b?b:v)}
function sm(x){x=cl(x);return x*x*(3-2*x)}
function pmod(a,m){var r=a%m;return r<0?r+m:r}
function sixth(ph){var sw=0,c=[0,0,0];for(var k=0;k<5;k++){var w=0.55+0.45*Math.sin(ph*6.2831853+k*1.2566371);sw+=w;for(var j=0;j<3;j++)c[j]+=F5[k][j]*w}return [c[0]/sw,c[1]/sw,c[2]/sw]}
function fc(k,ph){k=((k%6)+6)%6;return k<5?F5[k]:sixth(ph)}
function newF(){var f=[];for(var s=0;s<NS;s++){f.push([]);for(var r=0;r<NR;r++)f[s].push([0,0,0])}return f}
function add(d,c,m){d[0]+=c[0]*m;d[1]+=c[1]*m;d[2]+=c[2]*m}
function renderAnim(a,at){var f=newF(),s,r;
if(a==2){for(s=0;s<NS;s++)for(r=0;r<NR;r++){var v=(10*s-28*at+11*r)/60,fl=Math.floor(v),fr=v-fl,arm=Math.floor(pmod(fl,6)),b=Math.sin(Math.PI*fr);b=b*b*b;f[s][r]=[0,1,2].map(function(j){return fc(arm,at*0.1)[j]*b})}}
else if(a==5){var g=[255,170,0],sh=0.9+0.1*Math.sin(at*1.7);for(s=0;s<NS;s++){var ang=10*s;add(f[s][NR-1],g,sh);add(f[s][0],g,0.9*sh);add(f[s][1],g,0.9*sh);for(var k=0;k<8;k++){var sa=45*k+12*at,d=Math.abs(pmod(ang-sa+180,360)-180),b2=cl(1-d/12);b2*=b2;if(b2>0)for(r=2;r<NR-1;r++)add(f[s][r],g,b2*sh)}}}
else if(a==1){var gd=[255,160,10],br=0.55+0.45*Math.sin(at*1.05);for(r=0;r<NR;r++){var m=br*(0.65+0.35*Math.sin(at*1.3-r*0.6));for(s=0;s<NS;s++)f[s][r]=[gd[0]*m,gd[1]*m,gd[2]*m]}}
else if(a==4){var n2=Math.floor(at/9),bl=0.5-0.5*Math.cos(6.2831853*(at-n2*9)/9),cc2=fc(n2,at*0.1),reach=bl*(NR-1+0.8);for(s=0;s<NS;s++){var an=10*s,dd=Math.abs(pmod(an-11.25+22.5,45)-22.5);for(r=0;r<NR;r++){var gate=cl(reach-r+1),w=6+16*Math.sin(Math.PI*(r+0.5)/NR),b4=cl(1-dd/w)*gate;if(r<2)b4=Math.max(b4,0.5*bl);f[s][r]=[cc2[0]*b4,cc2[1]*b4,cc2[2]*b4]}}}
else if(a==3){for(s=0;s<NS;s++){var v2=(10*s-10*at)/60,fl2=Math.floor(v2),fr2=v2-fl2,e=sm(fr2/0.15)*sm((1-fr2)/0.15),cc=fc(Math.floor(pmod(fl2,6)),at*0.1);for(r=0;r<NR;r++)f[s][r]=[cc[0]*e,cc[1]*e,cc[2]*e]}}
else{var cy=4.85,n=Math.floor(at/cy),t0=at-n*cy;if(t0>=1.25){var pr=(t0-1.25)/3.6,c0=-0.8+pr*(NR-1+1.6),fd=1-0.85*pr,col=fc(n,at*0.1);for(r=0;r<NR;r++){var b3=cl(1.6-Math.abs(r-c0))*fd;for(s=0;s<NS;s++)add(f[s][r],col,b3)}}}
return f}
function lvl(sp,cov,st){if(cov>=100)return 1;if(cov<=0)return 0;var lit=NS*cov/100,gone=NS-lit,k=((sp-18)%NS+NS)%NS,b;if(st==0)b=1-(gone-k);else{var d=k>NS/2?NS-k:k,bf=d==0?0:(2*d-1),cn=(d==0||d==NS/2)?1:2;b=1-(gone-bf)/cn}return cl(b)}
//PREVIEW-END
var cv=$("cv"),cx=cv.getContext("2d");
function draw(ts){requestAnimationFrame(draw);if(!$("v_set").className.match("on")){last=0;return}
var dt=last?Math.min(0.1,(ts-last)/1000):0;last=ts;var a=S?S.anim:0,sp=SP[(S?S.speed:3)-1],br=(+$("f_bright").value||70)/100;
at+=dt*sp;var f=renderAnim(a,at),cov=+$("f_cov").value,gp=S?S.gap:0;
cx.clearRect(0,0,600,600);
for(var s=0;s<NS;s++){var L=lvl(s,cov,gp),isLong=(s%2==1),ang=(10*s-90)*Math.PI/180;
for(var r=0;r<NR;r++){if(!isLong&&r<2)continue;var c=f[s][r],m=br*L,rad=66+r*26;
var R=Math.min(255,c[0]*m),G=Math.min(255,c[1]*m),B=Math.min(255,c[2]*m);
cx.fillStyle="rgb("+(R+18|0)+","+(G+15|0)+","+(B+10|0)+")";cx.beginPath();cx.arc(300+rad*Math.cos(ang),300+rad*Math.sin(ang),isLong?7:6,0,6.2832);cx.fill()}}}
requestAnimationFrame(draw);
mkChips("m_chips");mkChips("m_chips2");drawList();
fetch("/api/time?t="+Math.floor(Date.now()/1000)+"&tz="+(-new Date().getTimezoneOffset())).catch(function(){});
poll();
</script></body></html>
)HTML";
