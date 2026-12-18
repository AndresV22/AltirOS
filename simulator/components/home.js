function nativeHome(d){let s=clock(d),day=date(d),mer=pref.fmt?(d.getHours()<12?'AM':'PM'):'';
 switch(pref.face){
 case 0:drawHeader(d);digits(s,10,49,36,64,8);if(mer)text(mer,188,124,10,'right');box(10,133,180,2);sun(22,153,6);text('24°C',37,154,15);text(steps05()+' pasos',190,154,14,'right');for(let i=0;i<20;i++){frame(10+9*i,171,7,15);if(i*5<battery05())box(10+9*i,171,7,15)}break;
 case 1:for(let i=0;i<7;i++)box(21+23*i,173,19,i===d.getDay()?6:1);frame(5,6,190,188,3);frame(11,12,178,176);box(15,17,170,30);center(day,33,18,true);digits(s,19,65,31,58,7);center(mer+'   '+d.getFullYear()+'   •   '+battery05()+'%',157,16);break;
 case 11:activity05(d,true);frame(4,77,192,37);break;
 case 2:for(let i=0;i<12;i++)circle(45+10*i,37,i===d.getHours()%12?3:1);box(78,126,44,1);status05()&&center(status05(),181,12);center(s,92,69);center(day+' '+mer,143,15);break;
 case 3:frame(6,149,188,43);drawHeader(d);center(s+' '+mer,65,52);box(8,95,184,2);text('24°C',12,116,21);text(steps05()+' pasos',187,116,15,'right');bar(134);center('18 SEP  /  '+until(d)+' días',171,16);break;
 case 4:pixelView(d,s,day,mer);break;
 case 5:terminal(d,s,mer);break;
 case 6:{for(let i=0;i<34;i++){let x=7+i*71%187;if(Math.abs(x-100)>49)circle(x,5+i*37%83,1)}let m=lunar(d);moon(100,47,39,m);center(m.name+' · '+m.percent+'%',104,14);center(s+' '+mer,141,42);center(day,181);break}
 case 7:analog(d);ctx.beginPath();ctx.arc(100,98,93,0,Math.PI*2);ctx.stroke();break;
 case 8:{
 const p=animal();for(let x of [28,48,151,171]){box(x-3,73+x%31,7,1);box(x,70+x%31,1,7)}center(s+' '+mer,23,36);creature(100,145,3,group().active,p.age,sad(p));
 center(p.name+' · '+(dead(p)?'Murió':stageName(p)),157,15);center(day+' · Día '+p.age,182,13);break}
 case 9:for(let i=0;i<12;i++)for(let j=0;j<7;j++)box(4+16*i+j,73+j,13-2*j,1);center(s+' '+mer,27,32);center(day,57);box(10,72,180,2);countdown(d);break;
 case 12:{let i=currentArc(d);center(s+' '+mer,14,25);arcPic(i,32);text(shortDate99(d),4,14,11);center(deck08[i][0]+' '+deck08[i][1],192,12);break}
 }
}
function list(items,i){let first=clamp(i-2,0,Math.max(0,items.length-6));items.slice(first,first+6).forEach((a,j)=>{let on=i===first+j;if(on)box(6,32+j*27,188,25);text(a,13,45+j*27,14,'left',on);if(on)text('›',182,44+j*27,20,'right',true)})}
function card(big,desc,hint){center(big,89,34);center(desc,132,14);box(7,165,186,1);center(hint,181,12)}
let run081=null,fsState09=0;
$('fs09').onchange=()=>{fsState09=$('fs09').selectedIndex;if(page==='Sistema'&&idx===4)draw(new Date(now))};
function capture081(){
 let r=run081;if(!r?.active)return;
 r.end=battery05();r.min=Math.min(r.end,r.min);if(r.end-r.min>=17)r.rise=true;
 r.time=Math.max(0,Math.floor((now-r.start)/60000))
}
function repair95(k,v,long){
 if(long)return;
 if(k==='back'||repairStage===3){
  if(v)return;
  if(!repairStage){setPage('Sistema');idx=4}
  repairStage=0;return
 }
 if(v){if(repairStage)repairChoice^=1;else idx=wrap(idx+v,6);return}
 if(k!=='ok')return;
 if(!repairStage){repairStage=1;repairChoice=0;return}
 if(!repairChoice){repairStage=0;return}
 if(idx===5&&repairStage===1){repairStage=2;repairChoice=0;return}
 repairStage=3;
 if(idx===0){safe95=!safe95;capacity94();return}
 if(idx===1){plugins94.forEach(a=>a.disabled=true);groups98.forEach(g=>g.disabled=true);external093.forEach(p=>p.disabled=true);pref.face=2}
 if(idx===4||idx===5){
  pending=null;pref={...defaults,face:2};style=Array(31).fill(0);
  style.splice(0,13,0,9,10,11,12,4,13,14,1,5,6,16,2);style[27]=22;
  appOrder=style.slice(0,13).map(i=>shortcuts[i]);
  try{localStorage.removeItem('style080')}catch{}
 }
 if(idx===5){
  safe95=false;groups98.splice(0);plugins94.splice(0);external093.splice(0);faces.splice(14);
  const opts=$('face').options;if(opts)while(opts.length>14)opts[14].remove();
  homePets=family();previewPets=null;storePets();
  alarms=Array.from({length:8},()=>[7,0,0,0]);chime=0;startHour=8;endHour=21;timerMax=300;store04();
  chrono={total:0,start:null};timer={total:0,start:null};laps=[];lapIndex=0;snoozeAt.fill(0);
  ringing=0;timerNotified=false;alarmDraft=editTime=null;
  clearTimeout(alertTimeout04);alertStart04=alertTimeout04=null;
  $('signal04').textContent='';wifi06=false;weather06=run081=null;
 }
 if(idx===2||idx===5){
  for(let a of factoryApps95())if(!plugins94.some(t=>t.id===a.id))plugins94.push(a);
  if(!faces.slice(14).includes('cumbre')){external093.push(built091);faces.push('cumbre');$('face').add(new Option('cumbre'));if(pref.face<14)pref.face=faces.length-1}
 }
 syncForm();save()
}
function drawRepair95(){
 const names=[safe95?'Salir del modo seguro':'Modo seguro','Desactivar todo','Recuperar cinco','Limpiar restos','Ajustes iniciales','Restablecer de fábrica'];
 center('Recuperación',15,17);box(8,27,184,1);center(names[idx],53,17);
 if(repairStage===3){center(idx===3?'Sin restos simulados':'Listo',103,17);center('OK volver',175);return}
 if(!repairStage){
  center(['Pausa temporal de plugins','Conserva los archivos','Instala solo los ausentes','Sin archivos huérfanos','Conserva WiFi y mascotas','Vuelven los 5 plugins de fábrica'][idx],87,13);
  center(safe95?'Modo seguro activo':'Modo normal',115,12);center((idx+1)+' / 6',147);
  center('↑ ↓ elegir   OK continuar',182,13);return
 }
 center(idx===5?'Borra los datos del simulador':'Confirmar cambio',83,13);
 ['Cancelar',repairStage===2?'Borrar mis datos':'Continuar'].forEach((t,i)=>{if(i===repairChoice)box(5,100+34*i,190,31);center(t,116+34*i,16,i===repairChoice)});
 center('OK elegir   Atrás cancelar',184,12)
}
function system081(){
 center(['Diagnóstico','RAM libre','Flash','Autonomía','Recuperación','Archivos'][idx],47,17);
 if(idx===0){center('AltirOS 0.9.10-alpha.2',86,13);center('Simulador local',126)}
 if(idx===1){center('Portal · HTTPS · Dibujo',88);center('Medición solo en el reloj',125,13)}
 if(idx===2){center('Huge APP · 3072 KiB',87);center('SPIFFS · 896 KiB',115);center('Distribución de referencia',146,11)}
 if(idx===3){
  capture081();let r=run081;
  if(!r)center('Prueba simulada',98);
  else{center(Math.floor(r.time/60)+' h '+pad(r.time%60)+' min',77,18);center(r.level+'% → '+r.end+'%',103,17);center(r.rise?'Posible recarga':r.active?'En curso':'Finalizada',128,12)}
  center(r?.active?'OK terminar':r?'OK nueva prueba':'OK iniciar',154,15)
 }
 if(idx===4){center(safe95?'Modo seguro':'Modo normal',99,18);center('OK abrir',151)}
 if(idx===5){
  center(['Sin inicializar','Disponible','Disponible','Protegido','Poco espacio','Verificado','Recuperado'][fsState09],79,18);
  center(['896 KiB asignados','0 / 800 KiB','Marca pendiente','Sin borrado automático','799 / 800 KiB','1 / 800 KiB','1 / 800 KiB'][fsState09],104,14);
  center('Datos simulados',124,12);
  center(!fsState09?'OK preparar':fsState09<3?'OK probar':'OK revisar',154,15)
 }
 center((idx+1)+'/6   ↑ ↓ páginas    Atrás',185,12)
}
