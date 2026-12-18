function studio08(initial,saveStyle,enabled){
 const available=id=>![1,4,5,16].includes(id)||enabled.includes(id);
 const owner={3:1,4:5,9:1,10:4,12:16};
 const allowed=i=>i!==5&&i!==13&&available(owner[i]);
 function hide(id,i,off){let o=el(id).options?.[i];if(o)o.hidden=o.disabled=off}
 const el=id=>document.getElementById(id),val=id=>el(id).selectedIndex;
 const names=['Esferas','Mascota','Ajustes','Fecha','Astro','18 SEP','Batería','Pruebas','Sistema','Alarmas','Crono','Timer','Calendario','Actividad','Clima','WiFi','Tarot'];
 const defaults=[0,9,10,11,12,4,13,14,1,5,6,16,2,...Array(13).fill(0),0,22,0,1,8];
 const options=(id,labels)=>{el(id).innerHTML='';labels.forEach(a=>el(id).add(new Option(a)))};
 options('sf',['Minimal','Terminal','Analógica','Mascota','18 SEP','','Principal','Clásica','Resumen','Pixel','Lunar','Actividad','Tarot','Cumbre']);
 options('st',["El Loco", "El Mago", "La Papisa", "La Emperatriz", "El Emperador", "El Papa", "El Enamorado", "El Carro", "La Justicia", "El Ermitaño", "La Rueda", "La Fuerza", "El Colgado", "Arcano XIII", "La Templanza", "El Diablo", "La Torre", "La Estrella", "La Luna", "El Sol", "El Juicio", "El Mundo",'Carta diaria']);
 let a=initial||defaults.slice();
 const links=['su','sd','sa'];links.forEach(id=>options(id,names));
 const rows=()=>a.slice(0,13).map((id,i)=>available(id)?i:-1).filter(i=>i>=0);
 function order(i){options('so',rows().map((id,j)=>(j+1)+'. '+names[a[id]]));el('so').selectedIndex=i}
 for(let i=0;i<14;i++)hide('sf',i,!allowed(i));
 for(let id of links)names.forEach((_,i)=>hide(id,i,!available(i)));
 el('st').hidden=!available(16);if(el('st').previousElementSibling)el('st').previousElementSibling.hidden=!available(16);
 function face(){a[26]=val('sf');for(const id of ['si','sb','sw'])el(id).disabled=a[26]===13;let k=a[26]===13?0:a[13+a[26]];el('si').selectedIndex=k%2;el('sb').selectedIndex=(k>>1)%2;el('sw').selectedIndex=k>>2}
 function fill(){if(!allowed(a[26]))a[26]=0;for(let i=28;i<31;i++)if(!available(a[i]))a[i]=0;if(el('sf').options)el('sf').options[5].disabled=el('sf').options[5].hidden=true;el('sf').selectedIndex=a[26];face();el('st').selectedIndex=a[27];links.forEach((id,j)=>el(id).selectedIndex=a[j+28]);order(0)}
 fill();el('sf').onchange=face;
 for(const id of ['si','sb','sw'])el(id).onchange=()=>a[13+a[26]]=val('si')+2*val('sb')+4*val('sw');
 function move(d){let i=val('so'),j=i+d;let r=rows();if(i<0||j<0||j>=r.length)return;[a[r[i]],a[r[j]]]=[a[r[j]],a[r[i]]];order(j)}
 el('before08').onclick=()=>move(-1);el('after08').onclick=()=>move(1);
 el('reset08').onclick=()=>{a=defaults.slice();fill();el('msg08').textContent='Pulsa Guardar para confirmar.'};
 el('store08').onclick=()=>{a[27]=val('st');links.forEach((id,j)=>a[28+j]=val(id));saveStyle(a.slice())}
}

function syncForm(){
 if(!safe95&&!face94(pref.face))pref.face=2;
 if(!safe95&&!face94(integrated94))integrated94=2;
 for(const key of ['up','down','back'])if(!available94(pref[key]))pref[key]=0;
 for(const key of ['face','up','down','back']){
  const options=$(key).options;if(options)Array.from(options).forEach((o,i)=>o.hidden=o.disabled=!(key==='face'?face94(i):available94(i)))
 }
 for(const id of ['breed','viewPet','daily','petInfo'])$(id).hidden=!available94(5);
 capacity94();
 if(pref.face<14)integrated94=pref.face<14?pref.face:2;
 style[26]=Math.max(0,faceIDs.indexOf(pref.face));['up','down','back'].forEach((k,i)=>style[i+28]=Math.max(0,shortcuts.indexOf(pref[k])));
 studio08(style.slice(),applyStyle,enabled94());
 $('weight05').value=pref.weight||'';$('stride05').value=pref.stride;$('breed').selectedIndex=group().active;for(let k of ['face','up','down','back','vibe','rate','fmt','theme'])$(k).selectedIndex=pref[k];$('goal').value=pref.goal;$('battery').checked=pref.battery}
for(let k of ['face','up','down','back'])(k==='face'?faces:apps).forEach(s=>$(k).add(new Option(s)));
if($('face').options)$('face').options[10].disabled=$('face').options[10].hidden=true;
syncForm();
$('config').onsubmit=e=>{e.preventDefault();pending={...pref,weight:Number($('weight05').value)||0,stride:Number($('stride05').value)||75};for(let k of ['face','up','down','back','vibe','rate','fmt','theme'])pending[k]=$(k).selectedIndex;
pending.goal=Number($('goal').value);pending.battery=$('battery').checked;
const stored=save();if(!paused){let t=Date.now()+offset;signals04(now,t);now=t}advancePets(now);
chooseBreed($('breed').selectedIndex);
setPage('Reloj');last=now;refresh('Ajustes');diagnose();
$('saved').textContent=(previewPets?'Mascotas en modo de prueba. ':stored&&petStorage?'Guardado. ':'Solo para esta sesión. ')+'Esfera activa · '+faces[pref.face];document.activeElement.blur()};
$('defaults').onclick=()=>{pending={...defaults};$('weight05').value='';$('stride05').value=75;save();for(let k of ['face','up','down','back','vibe','rate','fmt','theme'])$(k).selectedIndex=pending[k];$('goal').value=pending.goal;$('battery').checked=true;$('defaults').textContent='Listo · pulsa Atrás para aplicar'};
all('nav button').forEach((b,i)=>b.onclick=()=>{all('.tab').forEach((el,j)=>el.hidden=i!==j);all('nav button').forEach((el,j)=>el.classList.toggle('active',i===j));b.blur()});
let moonMinute;
function diagnose(){
 const p=animal();
 $('petInfo').textContent=p.name+' · '+(dead(p)?'Murió':stageName(p))+' · Día '+p.age;
 $('trial').textContent=(previewPets?'Prueba temporal. Volver a hoy restaura tu mascota. ':'Los saltos de tiempo usan una copia temporal. ')+(petStorage?'':'Almacenamiento local no disponible.');
 $('daily').disabled=dead(p)||(p.fed&&p.clean);
 $('daily').textContent=dead(p)?'Adopta desde Mascota':p.fed&&p.clean?'Cuidados de hoy completos':p.fed?'Limpiar':p.clean?'Alimentar':'Dar comida y limpiar';

 if(moonMinute!==Math.floor(now/60000)){
  moonMinute=Math.floor(now/60000);let d=new Date(now),m=lunar(d);
  $('dateLabel').textContent=date(d)+' '+d.getFullYear();$('phase').textContent=m.name;$('lit').textContent=m.percent+'% iluminada'
 }
 $('time').textContent=stamp(new Date(now));$('remain').textContent=page==='Reloj'?'En inicio':wifiPinned()?'Solo con Atrás':Math.ceil((last+120000-now)/1000)+' s';
 $('next').textContent=page==='Reloj'?'En '+Math.ceil((60000-now%60000)/1000)+' s':wifiPinned()?'Botón':'Botón o retorno';
}
function update(){if(!paused)tick(Date.now()+offset);diagnose()}
$('pause').onclick=()=>{if(paused)offset=now-Date.now();paused=!paused;$('pause').textContent=paused?'Reanudar':'Pausar tiempo';$('pause').blur()};
$('viewPet').onclick=()=>{setPage('Mascota');last=now;refresh('Mascota');diagnose();$('viewPet').blur()};
$('daily').onclick=()=>{advancePets(now);let p=animal();if(dead(p)||p.fed&&p.clean)return;
 p.fed=p.clean=true;p.hunger=p.dirt=0;storePets();setPage('Mascota');petMessage='¡Todo listo!';last=now;refresh('Cuidados');diagnose();$('daily').blur()};
function moveDate(t,label){
 shiftSteps05(t);
 if(label==='Hoy'){previewPets=null;petMode='main';petMessage='';if(page==='Mascota')idx=0;advancePets(t);$('breed').selectedIndex=group().active;}
 else previewDate(t);
 const delta=t-now;snoozeAt=snoozeAt.map(at=>at?at+delta:0);
 for(let item of [chrono,timer])if(item.start!==null)item.start+=delta;
 now=t;offset=t-Date.now();last=now;
 if(page==='Astronomía')skyDay=0;
 if(page==='Calendario')month=0;
 refresh(label);diagnose()
}
$('fullMoon').onclick=()=>{
 let t=now,step=3600000;
 while(t<now+32*86400000 && lunar(new Date(t+step)).value>=lunar(new Date(t)).value)t+=step;
 while(t<now+32*86400000 && lunar(new Date(t+step)).value<lunar(new Date(t)).value)t+=step;
 setPage('Astronomía');moveDate(t,'Luna llena');$('fullMoon').blur()
};
$('viewMoon').onclick=()=>{setPage('Astronomía');last=now;refresh('Ver Luna');diagnose();$('viewMoon').blur()};
$('reset').onclick=()=>{moveDate(Date.now(),'Hoy');offset=0;paused=false;$('pause').textContent='Pausar tiempo';$('reset').blur()};
all('[data-days]').forEach(b=>b.onclick=()=>{
 let d=new Date(now);d.setDate(d.getDate()+Number(b.dataset.days));
 moveDate(d.getTime(),'Cambio de fecha');b.blur()
});
all('[data-jump]').forEach(b=>b.onclick=()=>{let n=Number(b.dataset.jump)*1000;startPreview();offset+=n;tick(now+n);diagnose();b.blur()});
