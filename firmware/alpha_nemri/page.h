#pragma once
const char PAGE[] PROGMEM = R"HTML(<!doctype html><html lang="en"><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>alpha_nemri</title>
<style>body{font:17px system-ui,sans-serif;margin:0 auto;max-width:460px;padding:16px;background:#eaf4fb;color:#14283a}h1{font-size:24px;margin:0 0 4px;color:#1b6fb3}#s{color:#46596a;min-height:3em}
.g{display:grid;grid-template-columns:repeat(3,1fr);gap:10px;margin:14px 0}button,select{font:inherit;padding:16px 4px;border:0;border-radius:16px;background:#fff;color:#14283a;box-shadow:0 2px 0 #c3d8e6;touch-action:manipulation;user-select:none;-webkit-user-select:none}
button:active,.on{background:#ff9a4d}[data-f]{touch-action:none;background:#a9d4f3}#off{background:#c0301f;color:#fff;width:100%}input[type=range]{width:100%;accent-color:#e8661b}h2,summary{font-size:19px;margin:22px 0 0;font-weight:700}.t{display:flex;align-items:center;gap:8px;margin:6px 0}.t span{flex:1}.t button,.t select{padding:10px 14px}
#pl{padding:0;margin:10px 0;list-style:none;counter-reset:n}#pl li{counter-increment:n;display:flex;align-items:center;gap:8px;background:#fff;border-radius:12px;padding:6px 6px 6px 12px;margin:6px 0}#pl li::before{content:counter(n)}#pl li span{flex:1}#pl li button{padding:8px 13px;box-shadow:none;background:#eaf4fb}#pl li.on{background:#ff9a4d}#ps{flex:1}</style>
<h1>alpha_nemri</h1><div id="s" role="status">Connecting...</div>
<div class="g"><button data-c="wake">Wake</button><button data-c="stand">Stand</button><button data-c="sleep">Sleep</button></div>
<div class="g" style="grid-template-columns:1fr 1fr"><button id="slow" class="on">Slow walk</button><button id="fast">Trot</button></div>
<div class="g"><button data-f="1" data-t=".5">&#8598; Left</button><button data-f="1" data-t="0">&#8593; Forward</button><button data-f="1" data-t="-.5">Right &#8599;</button>
<button data-f="0" data-t="1">&#8634; Turn</button><button data-c="stop">Stop</button><button data-f="0" data-t="-1">Turn &#8635;</button><i></i><button data-f="-1" data-t="0">&#8595; Back</button><i></i></div>
<label>Speed<input id="v" type="range" min="50" max="140" value="100"></label><label>Head<input id="h" type="range" min="-60" max="60" value="0"></label>
<h2>Tricks</h2><div class="g" id="tk"></div>
<h2>My program</h2><p style="margin:6px 0">Choose a step, press Add, then Run.</p><div class="t"><select id="ps" aria-label="Step"></select><button id="pa">Add</button></div><ol id="pl"></ol>
<div class="t"><span>Repeat <b id="pn">1</b> times</span><button id="pm" aria-label="Fewer times">-</button><button id="pp" aria-label="More times">+</button></div><div class="g" style="grid-template-columns:1fr 1fr"><button id="pr">Run</button><button id="pc">Clear</button></div>
<h2>Settings</h2><div class="g" id="sw"></div><button id="off" data-c="off">Motors off now</button>
<details><summary>Set up the legs</summary><p>Hold the robot in the air first. "Middle" moves every motor to its middle, for fixing the legs on.</p><div class="g" style="grid-template-columns:1fr 1fr"><button data-c="middle">Middle</button><button data-c="zero">Flat table</button></div><p>"Flat table": press it while the robot stands on a flat table, so it knows what level is.</p><div id="tr"></div></details>
<script>
const N=['Front left hip','Front left knee','Front right hip','Front right knee','Rear left hip','Rear left knee','Rear right hip','Rear right knee','Neck'],
T={sit:'Sit',rest:'Lie down',hi:'Say hi',shake:'Shake hands',pushup:'Push-ups',stretch:'Stretch',buttup:'Tail up',look:'Look around',nod:'Nod',sniff:'Sniff',dance:'Dance',box:'Boxing',kick:'Kick'},W={voice:'Voice',sound:'Sound',level:'Keep level',alone:'Play alone'};
const $=i=>document.getElementById(i),add=(p,t,c,k)=>{const b=document.createElement('button');b.textContent=t;b.dataset.c=c;if(k)b.id=k;$(p).append(b)};let h=null,fast=0,last={};
for(const k in T)add('tk',T[k],k);for(const k in W)add('sw',W[k],k,'w_'+k);
const get=u=>fetch(u).then(r=>r.json()).then(show).catch(()=>{$('s').textContent='No connection to the robot'}),go=c=>get('/do?c='+encodeURIComponent(c)),mv=()=>{if(h)go(`${fast?'trot':'go'} ${h.dataset.f} ${h.dataset.t} ${$('v').value/100}`)};
document.querySelectorAll('[data-c]').forEach(b=>b.onclick=()=>{end();go(b.dataset.c=='sound'&&last.sound?'mute':b.dataset.c)});
document.querySelectorAll('[data-f]').forEach(b=>{b.oncontextmenu=e=>e.preventDefault();b.onpointerdown=e=>{b.setPointerCapture(e.pointerId);end();h=b;mv()};b.onpointerup=b.onpointercancel=()=>{if(h){h=null;go('stop')}}});
for(const k of['slow','fast'])$(k).onclick=()=>{fast=k=='fast'?1:0;$('fast').className=fast?'on':'';$('slow').className=fast?'':'on'};
$('h').oninput=()=>go('m0 '+-$('h').value);setInterval(()=>h?mv():get('/state'),300);
N.forEach((n,i)=>{const d=document.createElement('div');d.className='t';d.innerHTML=`<span>${n}: <b id="t${i}">0</b>&deg;</span><button aria-label="${n} minus">-</button><button aria-label="${n} plus">+</button>`;const b=d.querySelectorAll('button');b[0].onclick=()=>get(`/trim?j=${i}&d=-1`);b[1].onclick=()=>get(`/trim?j=${i}&d=1`);$('tr').append(d)});
function show(s){last=s;$('s').textContent=[s.mode+(s.doing?': '+(T[s.doing]||s.doing).toLowerCase():''),s.battery>3?'battery '+s.battery.toFixed(1)+' V':'',s.sensor?'shaking '+s.shake.toFixed(0)+' °/s':'balance sensor not found',s.listening?(s.heard?'heard "'+s.heard+'"':'listening'):'',s.note].filter(Boolean).join(' · ');
$('w_voice').hidden=!s.listening;s.trim.forEach((v,i)=>$('t'+i).textContent=v);for(const k in W)$('w_'+k).className=s[k]?'on':''}
// my program: a list of steps [name, seconds]. Walking steps repeat their command, tricks wait until the robot is done
const M={fwd:['Forward','go 1 0'],back:['Back','go -1 0'],left:['Turn left','go 0 1'],right:['Turn right','go 0 -1'],wait:['Wait'],stand:['Stand']},HOLD=['sit','rest','stretch','buttup','stand'];let pr=[],pn=1,run=0;
try{pr=JSON.parse(localStorage.pr||'[]').filter(x=>M[x[0]]||T[x[0]])}catch(e){}
for(const k of[...Object.keys(M),...Object.keys(T)])$('ps').add(new Option(M[k]?M[k][0]:T[k],k));
const timed=k=>k=='wait'||(M[k]&&M[k][1]),zz=ms=>new Promise(r=>setTimeout(r,ms));
function end(){if(run){run=0;$('pr').textContent='Run';mark(-1)}}
function mark(i){[...$('pl').children].forEach((l,j)=>l.className=i==j?'on':'')}
function draw(){try{localStorage.pr=JSON.stringify(pr)}catch(e){}$('pl').replaceChildren(...pr.map((x,i)=>{const l=document.createElement('li'),b=(t,a,f)=>{const q=document.createElement('button');q.textContent=t;q.ariaLabel=a;q.onclick=()=>{end();f();draw()};l.append(q)},n=document.createElement('span');n.textContent=(M[x[0]]?M[x[0]][0]:T[x[0]])+(timed(x[0])?' '+x[1]+' s':'');l.append(n);
if(timed(x[0])){b('-','Shorter',()=>x[1]=Math.max(1,x[1]-1));b('+','Longer',()=>x[1]=Math.min(20,x[1]+1))}b('\u2715','Remove',()=>pr.splice(i,1));return l}));$('pn').textContent=pn}
$('pa').onclick=()=>{end();if(pr.length<30)pr.push([$('ps').value,3]);draw()};$('pc').onclick=()=>{if(run)go('stop');end();pr=[];draw()};$('pm').onclick=()=>{pn=Math.max(1,pn-1);draw()};$('pp').onclick=()=>{pn=Math.min(20,pn+1);draw()};
$('pr').onclick=async()=>{if(run){end();go('stop');return}if(!pr.length)return;if(last.mode!='Ready'){$('s').textContent='Press Wake first, then Run';return}const id=run=Date.now();$('pr').textContent='Stop';
for(let n=0;n<pn;n++)for(let i=0;i<pr.length;i++){const[k,sec]=pr[i];mark(i);if(timed(k)){for(let t=0;t<sec*1000&&run==id;t+=300){if(M[k][1])go(M[k][1]+' '+$('v').value/100);await zz(300)}if(run==id&&M[k][1]){go('stop');await zz(1500)}}
else{go(k);await zz(1200);for(let t=0;t<(HOLD.includes(k)?2300:15000)&&run==id&&(HOLD.includes(k)||last.doing==k);t+=200)await zz(200)}if(run!=id)return;if(last.mode!='Ready'){end();return}}end()};draw();
</script></html>)HTML";
