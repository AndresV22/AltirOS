const pressed=new Map(),keys={ArrowUp:'up',ArrowDown:'down',Enter:'ok',Escape:'back'};
const chordKeys=new Set();
let eggTimeout=null,chordStart=0;
function revealEgg(){
 if(['Red temporal','Apagado','Sincronizando','Botones'].includes(page)||ringing)return;
 if(chordKeys.size===3&&['up','down','back'].every(k=>pressed.has(k))){
  last=now;openPower99();refresh('Energía');diagnose();eggTimeout=null;return
 }
 if(!pressed.has('up')||!pressed.has('down')||chordKeys.size!==2)return;
 if(!paused){let t=Date.now()+offset;signals04(now,t);now=t}
 last=now;setPage('Créditos');refresh('Pulsación doble');diagnose();
 eggTimeout=null
}
function endKeySilently04(k){
 pressed.delete(k);chordKeys.delete(k);clearTimeout(eggTimeout);eggTimeout=null;
 all('[data-key="'+k+'"]').forEach(b=>b.classList.remove('pressed'))
}
function start(k){
 if(silence04())return;
 if(pressed.has(k))return;
 last=now;pressed.set(k,performance.now());all('[data-key="'+k+'"]').forEach(b=>b.classList.add('pressed'));
 if(page==='Botones'){refresh('Botones');return}
 if(['up','down','back'].includes(k)&&pressed.has('up')&&pressed.has('down')){
  clearTimeout(eggTimeout);
  if(pressed.has('back'))chordKeys.add('back');
  chordKeys.add('up');chordKeys.add('down');chordStart=performance.now();
  eggTimeout=setTimeout(revealEgg,3000)
 }
}
function end(k,cancel=false){
 if(!pressed.has(k))return;
 let held=performance.now()-pressed.get(k),combo=chordKeys.has(k);
 if(combo){
  if(eggTimeout!==null){
   clearTimeout(eggTimeout);
   if(!cancel&&performance.now()-chordStart>=3000)revealEgg();
   eggTimeout=null
  }
  chordKeys.delete(k)
 }
 pressed.delete(k);all('[data-key="'+k+'"]').forEach(b=>b.classList.remove('pressed'));
 if(page==='Botones'&&cancel)refresh('Botones');
 if(!cancel&&!combo){if(!paused){let t=Date.now()+offset;signals04(now,t);now=t}act(k,held>=650)}
}
all('[data-key]').forEach(b=>{let k=b.dataset.key;
 b.onpointerdown=e=>{if(e.button!==0)return;b.setPointerCapture(e.pointerId);start(k)};
 b.onpointerup=()=>{end(k);b.blur()};b.onpointercancel=()=>end(k,true);b.onlostpointercapture=()=>end(k,true);b.onclick=e=>{if(e.detail===0){if(!paused){let t=Date.now()+offset;signals04(now,t);now=t}act(k)}}});
window.onkeydown=e=>{if(e.altKey||e.metaKey||e.ctrlKey||!keys[e.key]||e.target.matches('input,select,textarea')||(e.key==='Enter'&&e.target.matches('button')))return;e.preventDefault();if(!e.repeat)start(keys[e.key])};
window.onkeyup=e=>end(keys[e.key]);window.onblur=()=>[...pressed.keys()].forEach(k=>end(k,true));
document.addEventListener('visibilitychange',update);refresh('Inicio');diagnose();setInterval(update,250);
