const places071=[["Antofagasta", -23.65, -70.4], ["Arica", -18.48, -70.31], ["Castro", -42.48, -73.76], ["Chillán", -36.61, -72.1], ["Concepción", -36.83, -73.05], ["Copiapó", -27.37, -70.33], ["Coquimbo", -29.95, -71.34], ["Coyhaique", -45.57, -72.07], ["Curarrehue", -39.36, -71.59], ["Iquique", -20.22, -70.14], ["La Serena", -29.9, -71.25], ["Lican Ray", -39.49, -72.16], ["Loncoche", -39.37, -72.63], ["Osorno", -40.57, -73.14], ["Panguipulli", -39.64, -72.33], ["Puerto Montt", -41.47, -72.94], ["Pucón", -39.28, -71.97], ["Punta Arenas", -53.16, -70.91], ["Rancagua", -34.17, -70.74], ["Santiago", -33.45, -70.66], ["Talca", -35.43, -71.66], ["Temuco", -38.74, -72.59], ["Valdivia", -39.82, -73.24], ["Valparaíso", -33.05, -71.62], ["Villarrica", -39.28, -72.2178], ["Viña del Mar", -33.02, -71.55]];
let place071=null;
function saveCity071(){
 const key=s=>s.trim().toLowerCase().normalize('NFD').replace(/[\u0300-\u036f]/g,'');
 const place=places071.find(([name])=>key(name)===key($('city071').value||''));
 if(!place){$('location071').textContent='Elige una sugerencia local para simular la ubicación.';return false}
 place071=place;wifi06=true;weather06=null;
 $('location071').textContent=place[0]+' · Clima simulado. Astro usa las coordenadas elegidas.';
 return true
}
$('setCity071').onclick=()=>{if(saveCity071()){launch(2,true);last=now;refresh('Ciudad guardada');diagnose()}};
let wifi06=false,weather06=null,saved061=false;
let syncFrom062='WiFi',syncIndex062=0,pass062='';
let showQR072=false;
function drawQR072(){

function product(a,b){
 let r=0;
 while(b){
  if(b&1)r^=a;
  b>>=1;a<<=1;if(a&256)a^=285;
 }
 return r;
}
function encode(payload,len,grid){
 let msg=new Uint8Array(70),gen=new Uint8Array(27);
 msg[0]=64|(len>>4);msg[1]=(len&15)<<4;
 for(let i=0;i<len;i++){
  let v=payload.charCodeAt(i);
  msg[i+1]|=v>>4;msg[i+2]=(v&15)<<4;
 }
 for(let i=len+2;i<44;i++)msg[i]=((i-len)&1)?17:236;
 gen[0]=1;
 let alpha=1;
 for(let i=1;i<=26;i++){
  for(let j=i;j>0;j--)gen[j]^=product(gen[j-1],alpha);
  alpha=product(alpha,2);
 }
 for(let i=0;i<44;i++){
  let lead=msg[i]^msg[44];
  for(let j=0;j<26;j++)msg[44+j]=(j==25?0:msg[45+j])^product(lead,gen[j+1]);
 }
 // 0 is free. Reserved modules use 2 for white and 3 for black.
 for(let i=0;i<29;i++)grid[6*29+i]=grid[i*29+6]=3-(i&1);
 for(let k=0;k<4;k++){
  let cx=k==3?22:k==1?25:3,cy=k==3?22:k==2?25:3;
  let radius=k==3?2:4;
  for(let y=-radius;y<=radius;y++)for(let x=-radius;x<=radius;x++){
   if(cx+x<0||cx+x>=29||cy+y<0||cy+y>=29)continue;
   let dist=Math.abs(x)>Math.abs(y)?Math.abs(x):Math.abs(y);
   grid[(cy+y)*29+cx+x]=(k==3?dist==1:dist==2||dist==4)?2:3;
  }
 }
 for(let i=0;i<15;i++){
  let value=2+((0x5412>>i)&1);
  let a=i<6?i:i<8?i+1:8,b=i<8?8:i==8?7:14-i;
  grid[a*29+b]=value;
  grid[i<8?8*29+28-i:(14+i)*29+8]=value;
 }
 grid[21*29+8]=3;
 let bit=0,up=1;
 for(let right=28;right>0;right-=2){
  if(right==6)right--;
  for(let row=0;row<29;row++)for(let j=0;j<2;j++){
   let x=right-j,y=up?28-row:row;
   if(grid[y*29+x])continue;
   let v=bit<560?(msg[bit>>3]>>(7-(bit&7)))&1:0;
   grid[y*29+x]=v^(1-((x+y)&1));bit++;
  }
  up=1-up;
 }
}

 const grid=new Uint8Array(841),payload='WIFI:T:WPA;S:AltirOS;P:'+pass062+';;';
 encode(payload,payload.length,grid);box(0,0,200,200,paper);
 for(let y=0;y<29;y++)for(let x=0;x<29;x++)if(grid[y*29+x]&1)box(27+5*x,20+5*y,5,5);
 center('Simulación · Atrás para volver',191,11)
}
function demoKey062(){
 let a=crypto.getRandomValues(new Uint8Array(12));
 return Array.from(a,b=>'ABCDEFGHJKLMNPQRSTUVWXYZ23456789'[b&31]).join('')
}
function beginSync062(){
 syncFrom062=page;syncIndex062=idx;
 setPage('Sincronizando');
 setTimeout(()=>{
  if(page!=='Sincronizando')return;
  if(!paused)tick(Date.now()+offset);
  weather06=new Date(now);last=now;setPage('Sincronizado');refresh('Sincronización simulada');diagnose()
 },1600)
}
function onlineView06(){
 if(page==='WiFi'){
  center(weather06?'Hora y clima · ejemplo':wifi06?'Red de ejemplo':'Sin configurar',43,13);
  ['Sincronizar','Configurar','Ver segundos'].forEach((item,i)=>{if(idx===i)box(8,52+i*37,184,34);center(item,69+i*37,17,idx===i)});
  center(idx===2?'Sin conexión · simulación':'Solo simulación',181,12)
 }else if(page==='Sincronizando'){
  for(let x of [78,100,122])circle(x,64,4);
  center('Sincronizando',99,19);center('Espera un momento',127,14);center('Simulación',177,12)
 }else if(page==='Sincronizado'||page==='Hora del reloj'){
  let seconds=page==='Hora del reloj',d=new Date(now);
  center(seconds?'Lectura actual':'Hora y clima · ejemplo',46,13);
  center(clock(d)+(seconds?':'+pad(d.getSeconds()):''),85,seconds?39:46);
  center(shortDate99(d)+'/'+d.getFullYear()+'   '+(pref.fmt?(d.getHours()<12?'AM':'PM'):'24 h'),118,12);
  box(8,138,184,32);center(seconds?'OK actualizar':'OK segundos',154,16,true);center('Atrás volver',187,12)
 }else if(page==='Red temporal'){
  if(showQR072){drawQR072();return}
  center('AltirOS',48,20);center('Clave de ejemplo',71,11);center(pass062,92,18);
  center('http://192.168.4.1/',118,14);center(saved061?'Guardado simulado':'Ciudad en Pruebas · OK',147,14);center('↑ Ver QR · Atrás cerrar',177,13)
 }else if(!weather06){
  center(place071?place071[0]:'Sin ciudad',61,21);center('Sin datos',97,13);center(wifi06?'OK actualizar':'OK abrir WiFi',147,16)
 }else{
  if(idx===2){
   box(0,0,200,200,paper);center('Pronóstico',14,17);box(6,25,188,2);
   center(place071?.[0]||'Ejemplo',36,12);
   [['Nublado','9/22','20'],['Lluvia','7/15','85'],['Despejado','6/24','5']].forEach(([sky,temp,rain],i)=>{
    let dt=new Date(weather06),y=55+40*i;dt.setDate(dt.getDate()+i+1);
    text(shortDate99(dt),8,y,17);text(temp+' °C',190,y,17,'right');
    text(sky,8,y+17,12);text('Lluvia '+rain+'%',190,y+17,12,'right');box(6,y+25,188,1)
   });
   center(new Date(now).toDateString()!==weather06.toDateString()?'Desactualizado · OK renovar':'Ejemplo · Mín/Máx · OK actualizar',183,11);return
  }
  center('26 °C',52,32);center('Nublado',86,17);
  if(!idx)center(new Date(now).toDateString()===weather06.toDateString()?'Máx 29 °C · Mín 14 °C':'Actualizar para ver hoy',104,12);center(idx?'Viento 8 km/h':'Sensación 25 °C · 47 %',124);
  center((place071?place071[0]:'Ejemplo')+' · '+stamp(weather06).slice(0,5),146,13);
  center('Ejemplo · ↑ ↓ · OK actualizar',182,12)
 }
}
