function launch(id,quick){
 fromHome=quick;viaSettings=false;
 if(!available94(id))id=0;
 if(id>=100){const a=plugins94[id-100];rollDay103(a.p.owner98,new Date(now));if(a.p.owner98)a.count=a.p.owner98.count;selected=id;setPage('App externa');return}
 setPage(apps[id]);if(id===12&&!wifi06)idx=1;
 if(page==='Mascota'&&!animal().namedOnce&&!legacyName){beginName(false);animal().namedOnce=true;storePets()}
 if(page==='Tarot'){arcMode=0;idx=currentArc(new Date(now))}
 if(page==='Fecha y hora')beginClock();
 if(page==='Pruebas'){keysTest=0;motorTest=false}
}
function leave(){
 if(viaSettings&&page!=='Ajustes'){let row=viaSettings;viaSettings=false;setPage('Ajustes');idx=row;return}
 if(!visible05().includes(selected))selected=visible05()[0];setPage(fromHome?'Reloj':'Menú')}
function beginClock(){
 const d=new Date(now);clockIndex=0;
 clockFields=[d.getFullYear(),d.getMonth()+1,d.getDate(),d.getHours(),d.getMinutes()]
}
function clockKey(k,v){
 if(k==='back'){
  if(clockIndex)clockIndex--;
  else if(viaSettings){setPage('Ajustes');idx=7}
  else leave();
  return
 }
 let a=clockFields,i=clockIndex,daysIn=()=>new Date(a[0],a[1],0).getDate();
 if(v){
  const lo=[2000,1,1,0,0][i],len=[100,12,daysIn(),24,60][i];
  a[i]=lo+wrap(a[i]-lo-v,len);a[2]=Math.min(daysIn(),a[2])
 }else if(++clockIndex===5){
  setPage('Reloj');moveDate(+new Date(a[0],a[1]-1,a[2],a[3],a[4]),'Fecha y hora');return true
 }
}
let weightDraft=0;
// The simulator reads package data without running the ESP32 interpreter.
