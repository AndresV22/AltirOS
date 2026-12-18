function act(k,long=false){
 if(page==='Apagado'){
  if(k==='ok'){last=now;setPage('Reloj');refresh('OK');diagnose()}
  return
 }
 if(page==='Sincronizando')return;
 if(silence04())return;
 if(pending){pref=pending;pending=null;$('saved').textContent='Cambios aplicados en el simulador.'}
 advancePets(now);last=now;let v=k==='up'?-1:k==='down'?1:0;
 if(page==='Red temporal'){
  if(k==='up')showQR072=true;
  else if(k==='back'&&showQR072)showQR072=false;
  else if(k==='back'){setPage('WiFi');idx=wifi06?0:1}
  else if(k==='ok'&&!showQR072)saved061=saveCity071()
 }
 else if(ringing){
  if(page!=='Alarma')setPage('Alarma');
  else if(k==='ok'||k==='back'){
   if(k==='ok'){for(let i=0;i<8;i++)if(ringing&(1<<i))snoozeAt[i]=now+300000}
   ringing=0;setPage('Reloj');$('signal04').textContent=k==='ok'?'Pospuesta 5 min':'Descartada'
  }
 }
 else if(page==='Energía')energyKey99(k,v);
 else if(page==='Créditos'||long&&k==='back')setPage('Reloj');
 else if(page==='Recuperación')repair95(k,v,long);
 else if(page==='Plugins')manage94(k,v,long);
 else if(page==='App externa'||page==='Opciones externas'){
  const app=plugins94[selected-100],counter=app.p[15]===129;
  if(page==='Opciones externas'){
   if(k==='back'||long)setPage('App externa');
   else if(v)idx=wrap(idx+v,counter?3:1);
   else if(idx===0)app.inv=!app.inv;
   else if(idx===1)app.step=app.step===1?5:1;
   else app.count=0
  }else if(k==='back')leave();
  else if(counter&&app.p.owner98&&!long){if(v)app.count=wrap(app.count-v,64);else app.p.owner98.count=app.count}
  else if(long||(!v&&counter))setPage('Opciones externas');
  else if(app.p[32]===37)app.key10=k==='up'?1:k==='down'?2:3;
  else if(counter)app.count=clamp(app.count-v*app.step,0,9999);
  else if(app.p[32]===18&&!v){$('result091').textContent='Pulso de 60 ms · simulación'}
  else app.index=wrap(app.index+(v||1),app.p[15])
 }
 else if(long&&k==='ok'&&page!=='Botones')launch(15,true);
 else if(page==='Botones'){
  keysTest|=1<<['up','down','ok','back'].indexOf(k)
 }
 else if(page==='Fecha y hora'){if(clockKey(k,v))return}
 else if(page==='Reloj'){if(k==='ok'){selected=visible05()[0];setPage('Menú')}else launch(pref[k],true)}
 else if(page==='Pruebas'&&k!=='back'){
  if(v){idx=1-idx;motorTest=false}
  else if(idx)motorTest=true;
  else{keysTest=0;setPage('Botones')}
 }
 else if(page==='Temporizador'&&(editTime||k!=='back'))timerKey(k);
 else if(page==='Alarmas')alarmKey04(k,v);
 else if(page==='Sincronizado'||page==='Hora del reloj'){
  if(k==='back'){setPage(syncFrom062);idx=syncIndex062}
  else if(k==='ok'&&page==='Sincronizado')setPage('Hora del reloj')
 }
 else if(page==='WiFi'&&k!=='back'){
  if(v)idx=wrap(idx+v,3);
  else if(idx===2){syncFrom062=page;syncIndex062=idx;setPage('Hora del reloj')}
  else if(idx||!wifi06){saved061=false;showQR072=false;pass062=demoKey062();setPage('Red temporal')}
  else beginSync062()
 }
 else if(page==='Clima'&&k!=='back'){
  if(v)idx=wrap(idx+v,3);
  else if(!wifi06)launch(12,fromHome);
  else beginSync062()
 }
 else if(page==='Menú visible'){
  if(k==='back'){setPage('Ajustes');idx=12}
  else if(v)idx=wrap(idx+v,appOrder.filter(available94).length);
  else if(appOrder.filter(available94)[idx]!==15){pref.hidden^=1<<appOrder.filter(available94)[idx];save()}
 }
 else if(page==='Señal horaria'){
  if(v)draft98[field98]=wrap(draft98[field98]-v,field98?24:3);
  else if(k==='ok'&&draft98[0]===2&&field98<2)field98++;
  else{if(k==='ok'){[chime,startHour,endHour]=draft98;store04()}setPage('Ajustes');idx=8}
 }
 else if(page==='Peso en kg'){
  if(v){weightDraft=weightDraft?weightDraft-v:70;if(weightDraft<20||weightDraft>250)weightDraft=0}
  else{if(k==='ok'){pref.weight=weightDraft;save();syncForm()}setPage('Ajustes');idx=13}
 }
 else if(page==='Astronomía'&&k!=='back'){if(v)idx=wrap(idx+v,5);else skyDay=(skyDay+1)%8}
 else if(page==='Actividad'&&k!=='back')idx=1-idx;
 else if(page==='Mascota')petKey(k,v);
 else if(page==='Tarot'&&arcMode&&k==='back')arcMode=0;
 else if(k==='back'){if(page==='Menú')setPage('Reloj');else leave()}
 else if(page==='Menú'){if(v){let ids=visible05();selected=ids[wrap(ids.indexOf(selected)+v,ids.length)]}else launch(selected,false)}
 else if(page==='Sistema'){
  if(v)idx=wrap(idx+v,6);
  else if(idx===4){repairStage=repairChoice=0;setPage('Recuperación')}
  else if(idx===5){
   if(fsState09===2)fsState09=6;
   else if([0,1,6].includes(fsState09))fsState09=5;
  }
  else if(idx===3){
   if(run081?.active){capture081();run081.active=false}
   else{run081={active:true,start:now,level:battery05(),min:battery05()};capture081()}
  }else leave()
 }
 else if(['Batería','Cuenta regresiva'].includes(page)){if(!v)leave()}
 else if(page==='Tarot'){
  if(v){if(arcMode)arcMode=wrap(arcMode-1+v,3)+1;else idx=wrap(idx+v,22)}
  else if(!arcMode)arcMode=1;
  else if(arcMode===3)arcMode=0;
  else{style[27]=arcMode===1?idx:22;pref.face=12;try{localStorage.setItem('style080',JSON.stringify(style))}catch{}save();syncForm();setPage('Reloj')}
 }
 else if(page==='Esferas'){if(v){do{idx=wrap(idx+v,faces.length)}while(!face94(idx))}else{pref.face=idx;save();syncForm();setPage('Reloj')}}
 else if(page==='Calendario'){
  let d=new Date(now),p=(d.getFullYear()-2000)*12+d.getMonth();month=v?clamp(month+v,-p,1199-p):0
 }

 else if(page==='Cronómetro'){
  if(k==='down'){
   lapIndex=0;
   if(chrono.start===null){chrono.total=0;laps=[]}
   else{laps.unshift(elapsed(chrono));laps.length=Math.min(8,laps.length)}
  }
  if(k==='up'&&chrono.start===null&&laps.length)lapIndex=(lapIndex+1)%laps.length;
  if(k==='ok'){lapIndex=0;if(chrono.start===null)chrono.start=now;else chrono={total:elapsed(chrono),start:null}}
 }
 else if(page==='Ajustes'){if(v)idx=settingOrder99[wrap(settingOrder99.indexOf(idx)+v,20)];else adjust()}
 else idx=wrap(idx+(v||1),3);
 refresh(long?'Pulsación larga':'Botón');diagnose()
}
