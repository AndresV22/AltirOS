function battery05(){return clamp(Math.round(Number($('level05').value)),0,100)}
function steps05(){return clamp(Math.round(Number($('steps05').value)),0,99999)}
function kcal05(n){return pref.weight?Math.round(n*pref.stride*pref.weight*24/4184000):'—'}
function activity05(d,face){
 if(face){
  text(date(d),8,15,16);text(battery05()+'%',192,15,16,'right');
  box(8,29,184,1);center(clock(d),56,47);
  if(pref.fmt)text(d.getHours()<12?'AM':'PM',193,55,11,'right')
 }
 let y=face?82:39,n=steps05(),percent=Math.floor(n*100/pref.goal);
 text(n,9,y+12,27);text('PASOS',10,y+29,10);text('META',190,y+5,10,'right');text(pref.goal,190,y+23,19,'right');
 frame(10,y+37,180,12);box(12,y+39,Math.floor(176*Math.min(1,n/pref.goal)),8);
 text(kcal05(n)+' kcal',9,y+65,17,'left',false,700,89);
 text((n*pref.stride/100000).toFixed(1).replace('.',lang99==='es'?',':'.')+' km',191,y+65,17,'right');
 if(face){text(percent+'%',9,186,16);text(status05(),192,187,11,'right')}
 else{center(percent+'% de la meta',133,17);center(pref.weight?'Calorías y km estimados':'Para kcal, ajusta tu peso',155,12);center('OK o flechas · 7 días',183,12)}
}
function history05(d){
 let counts=[7504,3120,1904,10005,9158,4700,steps05()].map((n,i)=>i===6?n:stepDates05.get(dayKey05(now)-6+i)??n),peak=Math.max(...counts,pref.goal);
 center('Últimos 7 días',42,13);
 for(let i=6;i<195;i+=6)box(i,130-Math.round(75*pref.goal/peak),3,1);
 counts.forEach((n,i)=>{
  let x=18+i*27,h=Math.round(n*75/peak);
  box(x-9,131-h,18,h);if(i===6)box(x-13,133,26,16);
  text(days[(d.getDay()+1+i)%7],x,141,10,'center',i===6);
  text(n,x,i%2?167:155,10,'center',false,700,27)
 });
 box(6,131,188,1);center('Meta '+pref.goal+' · OK hoy',186,12)
}
function power05(){
 const n=battery05();
 center(n+'%',54,34);center((3.3+n*.009).toFixed(2)+' V',83,17);
 frame(8,95,184,51);
 for(let i=0;i<25;i++){
  let x=14+i*7,y=142-Math.round(.43*Math.min(100,n+24-i));
  box(x-1,y-1,i===24?3:7,2)
 }
 text('−24 h',8,155,11);text('Ahora',191,155,11,'right');
 center(pref.low&&n<=pref.low?'Batería baja':n>95?'Sin tendencia':('Aprox. '+n+' h'),178,16);
 center('Descarga simulada',193,10)
}
function isoWeek05(d){
 const th=new Date(Date.UTC(d.getFullYear(),d.getMonth(),d.getDate()));
 th.setUTCDate(th.getUTCDate()+3-(th.getUTCDay()+6)%7);
 return 1+Math.floor((th-Date.UTC(th.getUTCFullYear(),0,1))/604800000)
}
function calendar05(d){
 let a=new Date(d.getFullYear(),d.getMonth()+month,1),n=new Date(a.getFullYear(),a.getMonth()+1,0).getDate(),first=(a.getDay()+6)%7;
 let s=a.toLocaleDateString(locales99[lang99].region,{month:'long'});
 center(s[0].toUpperCase()+s.slice(1)+' '+a.getFullYear(),13,18);
 box(143,24,55,19);
 ['LU','MA','MI','JU','VI','SA','DO'].forEach((w,i)=>text(w,16+28*i,34,14,'center',i>4));
 box(3,43,194,1);
 for(let j=0;j<n;j++){
  let k=j+first,x=16+28*(k%7),y=56+21*Math.floor(k/7),on=!month&&d.getDate()===j+1;
  if(on)box(x-13,y-10,26,20);text(j+1,x,y,16,'center',on)
 }
 box(3,174,194,1);text(date(d),6,187,12);text(month?'OK volver a hoy':'Semana '+isoWeek05(d),194,187,12,'right')
}
function visibility05(){
 let start=clamp(idx-2,0,appOrder.filter(available94).length-5);
 appOrder.filter(available94).slice(start,start+5).forEach((id,i)=>{
  let y=46+i*28,on=idx===start+i;
  if(on)box(5,y-13,190,25);
  text(apps[id],10,y,15,'left',on,700,133);text(id===15?'Fijo':pref.hidden&(1<<id)?'No':'Sí',183,y,12,'right',on)
 });
 center('OK cambiar   Atrás salir',186,12)
}
let confirmPower99=false,acceptPower99=false;
const settingOrder99=[0,1,2,3,4,5,6,7,8,9,10,11,12,13,19,14,15,16,17,18];
function openPower99(){
 confirmPower99=acceptPower99=false;setPage('Energía')
}
function energyKey99(k,v){
 if(k==='back'){
  if(confirmPower99)confirmPower99=false;
  else{setPage('Ajustes');idx=19}
 }else if(v){
  if(confirmPower99)acceptPower99=!acceptPower99;else idx^=1
 }else if(k==='ok'){
  if(!confirmPower99){confirmPower99=true;acceptPower99=false}
  else if(!acceptPower99)confirmPower99=false;
  else{
   timer={start:null,total:0};chrono={start:null,total:0};laps=[];lapIndex=0;
   timerNotified=false;ringing=0;snoozeAt.fill(0);
   setPage(idx?'Apagado':'Reloj')
  }
 }
}
function adjust(){
 if(idx===19){openPower99();return}
 if(idx===18){toggleLocale99();return}
 if(idx===9||idx===10||idx===11){
  if(idx===9)pref.goal=pref.goal>=30000?1000:pref.goal+1000;
  if(idx===10)pref.stride=pref.stride>=120?40:pref.stride+5;
  if(idx===11)pref.low=(pref.low+5)%35;
  save();syncForm();return
 }
 if(idx===12){setPage('Menú visible');return}
 if(idx===13){weightDraft=pref.weight;setPage('Peso en kg');return}

 if(idx===14){mode94='browse';setPage('Plugins');return}
 if(idx>=15&&idx<=17){let row=idx;launch([12,18,19][row-15],fromHome);viaSettings=row;return}
 if(idx===7){setPage('Fecha y hora');viaSettings=7;beginClock();return}
 if(idx===8){draft98=[chime,startHour,endHour];field98=0;setPage('Señal horaria');return}
 if(idx<4){
  let key=['fmt','theme','vibe','rate'][idx];pref[key]=wrap(pref[key]+1,idx<2?2:4)
 }else{
  let key=['up','down','back'][idx-4];
  const links=shortcuts.filter(available94);pref[key]=links[wrap(links.indexOf(pref[key])+1,links.length)]
 }
 save();syncForm()
}
function drawSettings(){
 let rows=[['Formato',pref.fmt?'12 h':'24 h'],['Tema',pref.theme?'Oscuro':'Claro'],['Vibración',patterns[pref.vibe]],['Refresco completo',rates[pref.rate]+' min'],['Arriba',apps[pref.up]],['Abajo',apps[pref.down]],['Atrás',apps[pref.back]],['Fecha y hora','Editar'],['Señal horaria',chime04[chime]],['Meta de pasos',pref.goal],['Paso en cm',pref.stride+' cm'],['Batería baja',pref.low?pref.low+'%':'Apagado'],['Menú visible','Editar'],['Peso en kg',pref.weight?pref.weight+' kg':'Sin definir'],['Plugins','Abrir'],['WiFi','Abrir'],['Pruebas','Abrir'],['Sistema','Abrir'],['Idioma',locales99[lang99].name]];
 rows.push(['Energía','Abrir']);
 rows=settingOrder99.map(i=>rows[i]);
 const cursor=settingOrder99.indexOf(idx);
 let start=clamp(cursor-1,0,rows.length-4);
 rows.slice(start,start+4).forEach(([k,v],j)=>{
  let y=31+39*j,on=cursor===j+start;
  if(on)box(6,y,188,37);
  text(k,13,y+10,11,'left',on);text(v,13,y+26,15,'left',on,700,155);if(on)text('›',183,y+19,18,'right',true)
 });
 center('OK cambiar   Atrás salir',192,11)
}
function extraIcon(n,x,y,c,base){
 const b=(dx,dy,w,h,col=c)=>box(x+dx,y+dy,w,h,col);
 const ring=(dx,dy,r)=>{circle(x+dx,y+dy,r,c);circle(x+dx,y+dy,r-2,base)};
 const stroke=(u,v,a,d)=>{for(let i=0;i<=28;i++)b(Math.round(u+i*(a-u)/28),Math.round(v+i*(d-v)/28),2,2)};
 switch(n){
 case 0:b(-11,-10,23,22);b(-9,-4,19,14,base);b(-7,-13,3,5);b(4,-13,3,5);for(let j=-6;j<7;j+=5)b(j,-1,3,7);break;
 case 1:ring(0,0,7);for(let i=0;i<8;i++){let a=i*Math.PI/4;stroke(9*Math.sin(a),9*Math.cos(a),12*Math.sin(a),12*Math.cos(a))}break;
 case 2:stroke(-13,1,-8,1);stroke(-8,1,-4,-10);stroke(-4,-10,1,10);stroke(1,10,6,-5);stroke(6,-5,8,1);stroke(8,1,12,1);break;
 case 3:case 4:case 5:
 ring(0,1,11);b(-1,-6,2,8);b(0,0,6,2);
 if(n===3){stroke(-12,-8,-7,-12);stroke(6,-12,11,-8);b(-8,10,3,3);b(6,10,3,3)}
 if(n===4){b(-4,-13,8,3);b(9,-9,4,4)}
 if(n===5){b(-1,-6,2,8,base);b(-5,-3,3,9);b(2,-3,3,9)}
 break;
 case 6:ring(0,0,12);b(-11,-1,23,2);for(let k of [-1,1]){stroke(0,-11,k*5,-5);stroke(k*5,-5,k*5,5);stroke(k*5,5,0,10)}break;
 case 7:b(-13,-9,26,19);b(-11,-7,22,15,base);stroke(-12,-8,-1,0);stroke(-1,0,10,-8);break;
 case 8:for(let r of [8,14,20])for(let j=-36;j<=36;j++){let t=j/45;b(Math.round(r*Math.sin(t))-1,10-Math.round(r*Math.cos(t)),3,3)}circle(x,y+10,2,c);break;
 case 9:b(-1,-13,2,27);for(let k of [-1,1]){stroke(0,k*12,7,k*6);stroke(7,k*6,-8,-k*6)}break;
 case 10:b(-13,-10,26,20);b(-11,-6,22,14,base);b(-9,-4,6,10);b(-1,-4,10,3);b(-1,1,10,5);break
 }
}
function drawGrid(){
 let visible=visible05(),cursor=visible.indexOf(selected),base=Math.floor(cursor/9)*9;
 text('Aplicaciones',9,15,16);text((1+base/9)+'/'+Math.ceil(visible.length/9),190,15,13,'right');box(7,27,186,2);
 for(let n=0;n<9&&n+base<visible.length;n++){
  let x=34+66*(n%3),y=30+56*Math.floor(n/3),on=cursor===base+n,c=on?paper:ink;
  if(on)box(x-30,y,61,54);
  const icon=shortcuts.indexOf(visible[base+n]);
  if(visible[base+n]>=100){
   let ext=plugins94[visible[base+n]-100];
   text(ext.p[15]===129?'+ −':'▤',x,y+19,21,'center',on);
   text(ext.id,x,y+44,11,'center',on,700,57);continue
  }
  if(icon===5){
   const a=x-18,b=y+8,black=pref.theme?paper:ink,white=pref.theme?ink:paper;
   box(a-1,b-1,38,26,white);box(a,b,36,24,black);box(a+1,b+1,34,22,white);box(a,b,12,12,black);
   [8,8,127,62,28,54,34].forEach((row,r)=>{for(let j=0;j<7;j++)if(row&(64>>j))box(a+3+j,b+2+r,1,1,white)});
   for(let r=12;r<23;r++)for(let j=1;j<35;j++)if(r===12||(r+j)%2===0)box(a+j,b+r,1,1,black)
  }else if(icon===16){ctx.strokeStyle=c;ctx.lineWidth=2;ctx.strokeRect(x-11,y+5,22,29);text('✦',x,y+20,21,'center',on)
  }else if(icon<16){
   iconRows[icon].forEach((row,r)=>{for(let j=0;j<14;j++)if(row&(1<<(13-j)))box(x-14+2*j,y+6+2*r,2,2,c)})
  }else{
   extraIcon([3,4,5,0,2,1,8,6,7,9,10][icon-9],x,y+19,c,on?ink:paper)
  }
  text(shortLabels[icon],x,y+44,11,'center',on,700,57)
 }
}
function preview(d){
 let old=pref.face;pref.face=idx;
 try{home(d)}finally{pref.face=old}
 let source=ctx.getImageData(0,0,200,200),dest=ctx.createImageData?ctx.createImageData(152,152):null;
 if(dest){
  for(let y=0;y<152;y++)for(let x=0;x<152;x++){
   let a=4*(Math.floor(y*200/152)*200+Math.floor(x*200/152)),b=4*(y*152+x);
   dest.data[b]=dest.data[b+1]=dest.data[b+2]=source.data[a];dest.data[b+3]=255
  }
  box(0,0,200,200,paper);ctx.putImageData(dest,24,3)
 }
 box(8,158,184,1);center(faces[idx],171,16);
 center(faces.slice(0,idx+1).filter((_,i)=>face94(i)).length+'/'+faces.filter((_,i)=>face94(i)).length+'    '+(idx===old?'Actual':'OK elegir'),190,12)
}
