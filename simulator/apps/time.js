const repeat04=['Una vez','Diaria','Lun a vie','Sáb y dom','Lunes','Martes','Miércoles','Jueves','Viernes','Sábado','Domingo'];
const chime04=['Apagada','Todo el día','Por horario'];
let alarms=Array.from({length:8},()=>[7,0,0,0]),chime=0,startHour=8,endHour=21,draft98,field98,alarmDraft=null,alarmField=0;
let ringing=0,snoozeAt=Array(8).fill(0),timerNotified=false,laps=[],lapIndex=0;
try{
 const t=JSON.parse(localStorage.getItem('AltirOS04'));
 if(t&&t.alarms?.length===8){alarms=t.alarms;chime=t.chime;startHour=t.startHour??8;endHour=t.endHour??21;timerMax=t.timerMax}
}catch{}
function store04(){
 try{localStorage.setItem('AltirOS04',JSON.stringify({alarms,chime,startHour,endHour,timerMax}))}catch{}
}
let alertStart04=null,alertTimeout04=null;
const beats04=[0,65,145,210,710,775,855,920,1420,1485,1565,1630];
function showAlert04(){
 const ms=performance.now()-alertStart04;
 const next=beats04.findIndex(t=>t>ms);
 if(next<0){
  alertStart04=null;alertTimeout04=null;
  if(page==='Temporizador'&&!editTime){refresh('Timer finalizado');diagnose()}
  $('signal04').textContent='Fin del temporizador · 3 pares completados';
  return
 }
 const pair=Math.ceil(next/4);
 $('signal04').textContent='Timer · '+pair+'/3 · '+(next%2?'● Vibrando':'○ Pausa');
 alertTimeout04=setTimeout(showAlert04,Math.max(1,Math.ceil(beats04[next]-ms)))
}
function silence04(){
 if(alertStart04===null)return false;
 clearTimeout(alertTimeout04);
 const active=performance.now()-alertStart04<1630;
 alertStart04=null;alertTimeout04=null;
 $('signal04').textContent=active?'Temporizador silenciado':'Fin del temporizador · 3 pares completados';
 if(active){last=now;refresh('Aviso silenciado');diagnose()}
 return active
}
function signals04(start,end){
 if(page==='Apagado')return;
 let finished=false;
 let notes=[];
 if(timer.start!==null&&!timerNotified&&timer.total+end-timer.start>=timerMax*1000){
  timer={start:null,total:timerMax*1000};
  timerNotified=true;finished=true;notes.push('Fin del temporizador')
 }
 snoozeAt.forEach((at,i)=>{if(at&&end>=at){ringing|=1<<i;snoozeAt[i]=0;notes.push('Alarma pospuesta '+(i+1))}})
 for(let m=Math.floor(start/60000)+1;m<=Math.floor(end/60000);m++){
  let d=new Date(m*60000),h=d.getHours(),min=d.getMinutes(),w=(d.getDay()+6)%7;
  if(min===0&&(chime===1||chime===2&&(startHour<=endHour?h>=startHour&&h<=endHour:h>=startHour||h<=endHour)))notes.push('Señal horaria');
  alarms.forEach(([hour,minute,r,on],i)=>{
   if(on&&hour===h&&minute===min&&(r<2||r===2&&w<5||r===3&&w>=5||r===4+w)){
    ringing|=1<<i;notes.push('Alarma '+(i+1));
    if(!r){alarms[i][3]=0;store04()}
   }
  })
 }
 if(notes.length&&alertStart04!==null){clearTimeout(alertTimeout04);alertStart04=null}
 if(finished&&!notes.some(n=>n.startsWith('Alarma'))){
  alertStart04=performance.now();showAlert04();
  if(pressed.size){for(let k of pressed.keys())endKeySilently04(k);silence04()}
  return
 }
 if(notes.length)$('signal04').textContent=stamp(new Date(end))+' · '+notes.join(' · ')+(ringing?' · Pulsa un botón del reloj':'')
}
function alarmKey04(k,v){
 if(!alarmDraft){
  if(k==='back')leave();
  else if(v)idx=wrap(idx+v,8);
  else{alarmDraft=[...alarms[idx]];alarmField=0}
 }else if(k==='back'){if(alarmField)alarmField--;else alarmDraft=null}
 else if(v)alarmDraft[alarmField]=wrap(alarmDraft[alarmField]-v,[24,60,11,2][alarmField]);
 else if(++alarmField===4){
  alarms[idx]=alarmDraft;alarmDraft=null;store04();
  snoozeAt[idx]=0
 }
}
function alarmDraw04(){
 const a=alarmDraft||alarms[idx];
 center(alarmDraft?['Hora','Minutos','Repetir','Estado'][alarmField]:'Horario de 24 h',40,12);
 for(let i=0;i<4;i++){
  let on=alarmDraft&&i===alarmField,x=i<2?55+i*90:100,y=i<2?75:117+27*(i-2);
  if(on)box(x-(i<2?35:87),y-(i<2?23:12),i<2?70:174,i<2?46:24);
  text(i<2?pad(a[i]):i===2?repeat04[a[2]]:a[3]?'Activada':'Apagada',x,y,i<2?41:16,'center',on)
 }
 center(':',73,35);
 center(alarmDraft?(alarmField===3?'OK guardar':'OK siguiente'):'OK editar',169,15);
 center(alarmDraft?'↑ ↓ Cambiar    Atrás volver':'↑ ↓ Elegir alarma',190,12)
}
const duration04=n=>splitTime(n).map(pad).join(':');
function hundredths92(ms){return duration04(Math.floor(ms/1000))+':'+pad(Math.floor(ms/10)%100)}
function chronoDraw04(){
 let run=chrono.start!==null;
 center(run?'En marcha':chrono.total?'En pausa':'Listo',43,13);
 center(hundredths92(elapsed(chrono)),79,29);box(9,105,182,1);
 if(laps.length){center('Marca '+(lapIndex+1)+'/'+laps.length+'   ·   1 = reciente',119,12);center(hundredths92(laps[lapIndex]),139,18)}
 else center('Sin marcas',129,14);
 center(run?'OK pausar':chrono.total?'OK reanudar':'OK iniciar',164,16);
 center(run?'↑ Consultar   ↓ Marcar':'↑ Marcas   ↓ Reiniciar',187,13)
}

const stepDates05=new Map();
function dayKey05(t){let d=new Date(t);return Date.UTC(d.getFullYear(),d.getMonth(),d.getDate())/86400000}
function shiftSteps05(t){
 if(dayKey05(now)===dayKey05(t))return;
 stepDates05.set(dayKey05(now),steps05());
 $('steps05').value=stepDates05.get(dayKey05(t))??0
}
function wifiPinned(){return page==='Apagado'|| page==='WiFi'||page==='Red temporal'}
function tick(t){
 shiftSteps05(t);
 signals04(now,t);
 now=t;capture081();
 if(page!=='Reloj'&&!wifiPinned()&&now-last>=120000){setPage('Reloj');refresh('2 min sin actividad')}
 else if(page==='Reloj'&&Math.floor(now/60000)!==minute){
 ticks03+=Math.max(1,Math.floor(now/60000)-minute);let full=ticks03>=rates[pref.rate];
 if(full)ticks03=0;refresh(full?'Refresco completo':'Cambio de minuto')
 }
}
let editTime=null,field=0;
const splitTime=n=>[Math.floor(n/3600),Math.floor(n/60)%60,n%60];
const remaining=()=>Math.max(0,timerMax-seconds(timer));
function timerKey(k){
 const left=remaining();
 if(editTime){
  if(k==='back'){if(field>0)field--;else editTime=null}
  else if(k==='up'||k==='down')editTime[field]=wrap(editTime[field]+(k==='up'?1:-1),field===0?100:60);
  else if(field<2)field++;
  else{
   const value=editTime[0]*3600+editTime[1]*60+editTime[2];
   if(value>0){timerMax=value;timerNotified=false;store04();timer={start:null,total:0};editTime=null}
  }
  return
 }
 if(k==='ok'){
  timerNotified=false;
  if(!left)timer={start:now,total:0};
  else if(timer.start===null)timer.start=now;
  else timer={start:null,total:elapsed(timer)};
 }else if(timer.start===null||!left){
  if(k==='down'){editTime=splitTime(left||timerMax);field=0}
  else if(k==='up')timer={start:null,total:0}
 }
}
function drawTimer(){
 const left=remaining(),running=left>0&&timer.start!==null,pausedTimer=left>0&&timer.start===null&&timer.total>0;
 const values=editTime||splitTime(left);
 const label=editTime?'Ajustar '+['horas','minutos','segundos'][field]:!left?'Finalizado':running?'En marcha':pausedTimer?'En pausa':'Duración';
 center(label,46,14);
 values.forEach((v,i)=>{
  const x=38+62*i,active=!!editTime&&field===i;
  if(active)box(x-25,62,50,43);
  text(pad(v),x,85,34,'center',active,700,47);
  text(['HORAS','MIN','SEG'][i],x,117,10,'center');
  if(i<2)text(':',x+31,83,25,'center')
 });
 box(9,132,182,1);
 if(editTime){
  const zero=field===2&&!values.some(Boolean);
  center(zero?'Mínimo 1 segundo':'↑ Sumar    ↓ Restar',150,14);
  center((field?'Atrás':'Cancelar')+'   ·   OK '+(field===2?'guardar':'siguiente'),179,13)
 }else{
  center('OK '+(!left?'repetir':running?'Pausar':pausedTimer?'Reanudar':'Iniciar'),150,16);
  center(running?'↑ Consultar tiempo':pausedTimer||!left?'↑ Reiniciar   ↓ Editar':'↓ Editar duración',179,13)
 }
}

const iconRows=[[1008, 2040, 1560, 4092, 6150, 4290, 4290, 4338, 4098, 6150, 4092, 1560, 2040, 1008], [0, 3084, 7710, 7166, 6150, 12291, 13851, 13851, 12483, 6150, 4092, 1560, 1560, 0], [192, 480, 6630, 8190, 3900, 7182, 15567, 15567, 7182, 3900, 8190, 6630, 480, 192], [1560, 1560, 8190, 12291, 16383, 12291, 13107, 13107, 12291, 13107, 13107, 12291, 8190, 0], [224, 896, 1800, 3868, 7944, 7936, 8064, 8128, 4094, 4092, 2040, 480, 0, 0], [0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0], [480, 480, 2040, 3084, 3084, 3564, 3084, 3564, 3084, 3564, 3084, 3564, 3084, 2040], [0, 480, 2340, 6630, 4098, 4914, 13107, 12291, 4914, 4914, 6150, 4092, 0, 0], [480, 1560, 2244, 4290, 4098, 8641, 8385, 8385, 8385, 4290, 4578, 2052, 1560, 480], [3612, 7198, 5106, 1548, 2244, 4290, 4290, 4322, 4098, 2052, 1548, 1008, 1560, 3084], [1008, 192, 1014, 1548, 2244, 4290, 4290, 4290, 4098, 2052, 1548, 1008, 0, 0], [8190, 8190, 2052, 2052, 2040, 1008, 480, 480, 816, 1560, 2532, 3060, 8190, 8190], [1560, 1560, 8190, 8190, 4098, 8190, 4098, 5814, 4098, 5814, 4098, 5814, 4098, 8190], [24, 60, 24, 992, 1648, 3321, 463, 896, 992, 1648, 15384, 24, 48, 112], [512, 4672, 3968, 2176, 14584, 2444, 3844, 2054, 6147, 12289, 8193, 12291, 8190, 0], [0, 1008, 4092, 7170, 12291, 1008, 4092, 6150, 0, 1008, 1560, 0, 192, 192]];
const shortcuts=[0,5,15,17,3,9,16,18,19,6,7,8,1,4,2,12,20];
