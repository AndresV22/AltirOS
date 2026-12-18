function draw(d){
 box(0,0,200,200,paper);
 if(page==='Reloj'&&safe95){center('MODO SEGURO',38);center(clock(d),95,40);center('Plugins en pausa',145)}
 else if(page==='Recuperación')drawRepair95();
 else if(page==='Reloj')home(d);
 else if(page==='Astronomía')drawSky07(d);
 else if(page==='Calendario')calendar05(d);
 else if(page==='Tarot')arcPage();
 else if(page==='App externa')draw091(d,plugins94[selected-100]);
 else if(page==='Opciones externas'){
  const a=plugins94[selected-100];center(a.id,17,16);
  let rows=[a.inv?'Tono invertido':'Tono normal'];
  if(a.p[15]===129)rows.push('Paso '+a.step,'Poner a cero');
  list(rows,idx);center('OK cambiar · Atrás volver',181,12)
 }
 else if(page==='Menú')drawGrid();
 else if(page==='Esferas')preview(d);
 else if(page==='Créditos'){
  frame(6,6,188,188,2);
  for(let i=-1;i<=1;i++){let x=100+i*23;box(x-2,27,4,12);box(x-6,31,12,4)}
  center('AltiroOS 0.9.10-alpha.2',67,12);
  box(24,88,152,2);
  center('Creado por Relojes Altiro',112,14);
  center('Chatgpt Astra 6.3',137,15);
  box(96,164,8,8)
 }
 else{
 let pos=page==='Ajustes'?(settingOrder99.indexOf(idx)+1)+'/20':page==='Alarmas'?(idx+1)+'/8':'';
 text(page==='Mascota'&&petMode==='main'?'Mascota · '+animal().name:page,9,15,16);text(pos,191,15,12,'right');box(7,27,186,2);
 switch(page){
 case 'Apagado':center('OK para encender',110,15);break;
 case 'Energía':{
  if(confirmPower99){
   center(idx?'¿Apagar?':'¿Reiniciar?',44,16);
   center(idx?'Sin alarmas hasta encender':'Se detienen los contadores',66,12)
  }
  const labels=confirmPower99?['Cancelar','Confirmar']:['Reiniciar','Apagar'];
  labels.forEach((name,i)=>{
   const on=i===(confirmPower99?Number(acceptPower99):idx),y=85+39*i;
   if(on)box(8,y,184,33);
   center(name,y+17,16,on)
  });
  center('OK elegir   Atrás volver',180,11);break
 }
 case 'Plugins':drawManager94();break;
 case 'Fecha y hora':{
 const [y,m,day,h,min]=clockFields;
 center(['Año','Mes','Día','Hora','Minuto'][clockIndex],48);
 center(pad(day)+'/'+pad(m)+'/'+y,84,26);center(pad(h)+':'+pad(min),129,38);
 center(clockIndex===4?'OK guardar':'OK siguiente',177);break}
 case 'Pruebas':list(['Botones','Vibración'],idx);center(motorTest?'Pulso simulado':keysTest===15?'4 de 4 botones':'OK probar',145);center('Solo simulación',180,12);break;
 case 'Botones':['Arriba','Abajo','OK','Atrás'].forEach((s,i)=>{
 let x=i<2?103:9,y=(i===0||i===3)?52:102,on=pressed.has(['up','down','ok','back'][i]);
 if(on)box(x,y,88,42);else frame(x,y,88,42);text(s,x+44,y+21,15,'center',on)
 });center(keysTest===15?'4 de 4 botones':'Pulsa los cuatro botones',168,13);center('Mantén Atrás para salir',186,11);break;
 case 'Sistema':system081();break;
 case 'Menú visible':visibility05();break;
 case 'Señal horaria':
  center(chime04[draft98[0]],53,18);
  if(draft98[0]===2){center(draft98.slice(1).map(h=>String(h).padStart(2,'0')+':00').join(' - '),90,20);center('Incluye ambas horas',114,12)}
  center(['Modo','Inicio','Fin'][field98],142,16);
  center(draft98[0]===2&&field98<2?'OK siguiente · Atrás salir':'OK guardar · Atrás salir',178,12);break;
 case 'Peso en kg':center(weightDraft||'Sin definir',73,30);center('Arriba +    Abajo −',115);center('OK guardar',150);center('Atrás cancelar',180,12);break;
 case 'Sincronizando':case 'Sincronizado':case 'Hora del reloj':case 'WiFi':case 'Red temporal':case 'Clima':onlineView06();break;
 case 'Actividad':if(idx)history05(d);else activity05(d,false);break;
 case 'Mascota':drawPet();break;
 case 'Alarmas':alarmDraw04();break;
 case 'Alarma':center(alarms.map((_,i)=>ringing&(1<<i)?i+1:'').filter(Boolean).join(' '),53,19);center(stamp(d).slice(0,5),94,48);center('OK +5 min',145,18);center('Atrás descartar',175);break;
 case 'Temporizador':drawTimer();break;
 case 'Cronómetro':chronoDraw04();break;
 case 'Cuenta regresiva':center(date(d),53);countdown(d);break;
 case 'Hora mundial':card(d.toLocaleTimeString(locales99[lang99].region,{timeZone:['America/Santiago','Europe/Madrid','Asia/Tokyo'][idx],hour:'2-digit',minute:'2-digit',hourCycle:'h23'}),['Santiago','Madrid','Tokio'][idx],'↑ ↓ Cambiar ciudad');break;
 case 'Notificaciones':card('Ejemplo',['Mensaje recibido','Llamada perdida','Reunión a las 16 h'][idx],'↑ ↓ Ver avisos');break;
 case 'Bluetooth':card('Sin enlace','Modo simulador','Sin radio física');break;
 case 'Panel web':card('Ajustes','Usa el panel del Mac','Vista previa local');break;
 case 'Ajustes':drawSettings();break;
 case 'Batería':power05();break;
 }}
 let img=ctx.getImageData(0,0,200,200),a=img.data;
 for(let k=0;k<a.length;k+=4){let dark=(a[k]<150)!==!!(pref.theme&&!(page==='Red temporal'&&showQR072));a[k]=dark?22:220;a[k+1]=dark?27:225;a[k+2]=dark?24:212}
 ctx.putImageData(img,0,0);canvas.setAttribute('aria-label',page==='Reloj'?clock(d)+' '+date(d):page==='Menú'?(plugins94[selected-100]?.id||apps[selected]):page)
}

$('steps05').value=6842;$('level05').value=77;
$('viewSteps05').onclick=()=>{launch(4,true);last=now;refresh('Actividad');diagnose();$('viewSteps05').blur()};
$('viewBattery05').onclick=()=>{launch(16,true);last=now;refresh('Batería');diagnose();$('viewBattery05').blur()};
