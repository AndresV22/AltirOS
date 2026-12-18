// Studio uses display coordinates. Only the preview is scaled.
function setupStudio(){
 const el=id=>document.getElementById(id);
 const dialog=el('atelier'),canvas=el('art'),g=canvas.getContext('2d');
 const names=['','Rectángulo','Texto libre','Hora','Fecha','Batería (%)','Pasos de hoy','Imagen','AM / PM','Meta diaria de pasos','Barra de progreso','Hora LCD','','Minutos hasta medianoche','Día transcurrido (%)','Temperatura (°C)','Progreso Luna','Panel de estado','','Alarma activa','Cronómetro en marcha','Temporizador en marcha','Señal horaria activa','Círculo','Fase lunar','Icono','Fecha','Hora'];
 const chars=[0,0,0,5,9,4,5,0,2,5,0,0,0,4,4,6,4];
 const permissions=[0,0,0,1,1,2,4,0,1,4,4,1,0,1,1,8,1,15,0,1,1,1,1];
 const previewBattery=100;
 const sample=['','','','10:58','LUN 18/09',previewBattery+'%','99999','','AM','8000','','','','0782','45%','16 C','72%'];

 const history=[],toggles=[];
 let layers=[],selected=0,drag=null,output;
 names[35]='Reloj analógico';
 let linked=null;
 names[38]='Valor de la aplicación';names[39]='Meta de la aplicación';
 names[40]='Valor / meta';names[41]='Barra de la aplicación';
 names[43]='Texto dinámico';chars[43]=1;
 chars[38]=chars[39]=2;chars[40]=5;
 const isClock=l=>l.op===35||l.op===3||l.op===11||l.op===27&&l.b!==5;
 const isLCD=l=>l.op===11||l.op===27&&[3,4].includes(l.b);
 const isDate=l=>l.op===4||l.op===26;
 function layerName(l){
  if(l.op===25)return symbolNames[l.b];
  if(barOps.includes(l.op))return 'Barra · '+progressNames[barOps.indexOf(l.op)];
  if(l.op===26)return calendarFormats[l.b];
  if(l.op===27)return clockModes[l.b];
  return names[l.op]
 }
 function make(op,x=16,y=80,a=2,b=0,text=''){
  return {op,x,y,a,b,text,inv:false,mask:15};
 }
 function previewTime(){
  const d=new Date(el('dateTest').value+'T'+(el('timeTest').value||'10:58'));
  return Number.isFinite(d.getTime())?d:new Date()
 }
 function showDate(d){
  el('dateTest').value=d.getFullYear()+'-'+pad(d.getMonth()+1)+'-'+pad(d.getDate())
 }
 showDate(new Date());
 el('dateTest').oninput=el('timeTest').oninput=paint;
 for(const [id,step] of [['prevDate',-1],['nextDate',1]])el(id).onclick=()=>{
  const d=previewTime();d.setDate(d.getDate()+step);showDate(d);paint()
 };
 function initial(){
  layers=[make(1,0,0,200,36),{...make(4,10,10),inv:true},{...make(5,144,10),inv:true},
   make(3,13,59,6),make(10,12,129,176,5),make(6,12,157),make(19,104,157),make(20,126,157),make(21,148,157),make(22,170,157)];
  selected=3;el('fileName').value='';el('fileVersion').value='1.0.0';
 }
 function snapshot(){
  return {layers:structuredClone(layers),selected,id:el('fileName').value,version:el('fileVersion').value}
 }
 function remember(){
  history.push(snapshot());if(history.length>24)history.shift();
  el('undoEdit').disabled=false
 }
 function restore(state){
  layers=state.layers;selected=state.selected;el('fileName').value=state.id;el('fileVersion').value=state.version;
  refreshEditor()
 }
 function size(l){
  if(l.op===17)return [144,38];
  if(l.op===43)return [Math.max(1,templateCells103(template103(l.text)))*6*l.a,8*l.a];
  if(l.op>=38)return sharedSize103(l.op,l.a,l.b);
  if(l.op>=23)return widgetSize(l.op,l.a,l.b);
  if(l.op>=19)return [8*l.a,8*l.a];
  const cells=l.op===2?Math.max(1,l.text.length,l.es?.length||0):chars[l.op];
  return cells?[6*l.a*cells,8*l.a]:[l.a,l.b]
 }
 function canResize(l){return !isLCD(l)&&l.op!==17}
 function position(l,x,y){
  const [w,h]=size(l);
  l.x=clamp(Math.round(x),0,Math.max(0,200-w));l.y=clamp(Math.round(y),0,Math.max(0,200-h))
 }
 function report(message,error=false){
  el('feedback').textContent=message;el('feedback').className=error?'error':''
 }
 // Start each row on a byte boundary, even for odd widths.
 function packPixels(l){
  if(!l.gray)return l.bytes;
  // Rasterize the circular crop into the bitmap with transparent corners.
  if(l.cropShape==='circle'){
   const stride=Math.ceil(l.a/8),bytes=new Uint8Array(stride*l.b);
   const diameter=Math.min(l.ow,l.oh)*100/(l.cropZoom||100);
   const left=(l.ow-diameter)*(l.cropX??50)/100,top=(l.oh-diameter)*(l.cropY??50)/100;
   const matrix=[0,8,2,10,12,4,14,6,3,11,1,9,15,7,13,5];
   for(let y=0;y<l.b;y++)for(let x=0;x<l.a;x++){
    const u=(x+.5)/l.a,v=(y+.5)/l.b;
    if((2*u-1)**2+(2*v-1)**2>1)continue;
    const sx=Math.min(l.ow-1,Math.floor(left+u*diameter)),sy=Math.min(l.oh-1,Math.floor(top+v*diameter));
    const threshold=l.originalBitmap?128:clamp((l.tone??128)+(l.dither?(matrix[y%4*4+x%4]-7.5)*14:0),1,255);
    if(l.gray[sy*l.ow+sx]<threshold)bytes[y*stride+(x>>3)]|=128>>(x%8)
   }
   return bytes
  }
  // Resample imported images from the original monochrome bitmap.
  if(l.originalBitmap){
   const bytes=new Uint8Array(Math.ceil(l.a/8)*l.b);
   for(let y=0;y<l.b;y++)for(let x=0;x<l.a;x++){
    const sx=Math.floor(x*l.ow/l.a),sy=Math.floor(y*l.oh/l.b);
    if(l.gray[sy*l.ow+sx]===0)bytes[y*Math.ceil(l.a/8)+(x>>3)]|=128>>(x%8)
   }
   return bytes
  }
  const stride=Math.ceil(l.a/8),bytes=new Uint8Array(stride*l.b);
  const matrix=[0,8,2,10,12,4,14,6,3,11,1,9,15,7,13,5];
  for(let y=0;y<l.b;y++)for(let x=0;x<l.a;x++){
   const v=l.gray[Math.floor(y*l.oh/l.b)*l.ow+Math.floor(x*l.ow/l.a)];
   const adjust=l.dither?(matrix[y%4*4+x%4]-7.5)*14:0;
   if(v<clamp(l.tone+adjust,1,255))bytes[y*stride+(x>>3)]|=128>>(x%8)
  }
  return bytes
 }
 // A standalone V1 file avoids the overhead of an app container.
 function encode(){
  const id=el('fileName').value,version=el('fileVersion').value.split('.');
  if(!id)throw Error('Escribe un identificador para exportar o probar la esfera.');
  if(!/^[a-z][a-z0-9-]{0,14}$/.test(id))throw Error('El identificador debe comenzar con una letra minúscula y tener hasta 15 caracteres.');
  if(version.length!==3||version.some(v=>!/^\d{1,3}$/.test(v)||+v>255)||!version.some(Number))throw Error('Usa tres números de 0 a 255 para la versión, por ejemplo 1.0.0.');
  if(!layers.some(isClock))throw Error('Añade una hora para completar la esfera.');
  if(layers.length>96)throw Error('La esfera admite hasta 96 capas.');
  const events=layers.reduce((mask,l)=>isClock(l)?mask|l.mask:mask,0);
  if(events!==15)throw Error('La hora importada tiene eventos incompletos. Sustitúyela por una nueva capa Hora.');
  const records=[],assets=[],ascii=s=>Array.from(s,c=>c.charCodeAt(0));
  let perms=0,area=0;
  for(const l of layers){
   const [w,h]=size(l);area+=w*h;
   const title='Capa '+(layers.length-layers.indexOf(l))+' · '+names[l.op];
   if(!Number.isInteger(w)||!Number.isInteger(h)||w<1||h<1)throw Error(title+' tiene tamaño inválido. Ajusta sus dimensiones.');
   if(!l.mask)throw Error(title+' carece de eventos. Vuelve a añadirla.');
   if(l.op===7&&!l.gray&&l.bytes.length!==Math.ceil(w/8)*h)throw Error(title+' tiene datos incompletos. Vuelve a importar la imagen.');
   if(l.x+w>200||l.y+h>200)throw Error(title+' sale del lienzo. Reduce la escala o el contenido.');
   if(l.op===2&&!/^[ -~]{1,33}$/.test(l.text))throw Error('El texto debe tener entre 1 y 33 caracteres ASCII imprimibles.');
   if(l.op===2&&l.es&&!/^[ -~]{1,33}$/.test(l.es))throw Error('El texto debe tener entre 1 y 33 caracteres ASCII imprimibles.');
   if(l.op===43&&(!/^[ -~]+$/.test(l.text)||/[{}]/.test(template103(l.text))))throw Error(title+' · {count} / {goal}');
   const data=l.op===43?ascii(template103(l.text)):l.op===7?packPixels(l):ascii(l.op===2?l.text+(l.es?'\0'+l.es:''):l.op===13?'return 1440-minute':l.op===14?'return minute*100/1440':'');
   const offset=data.length?assets.length:0;
   records.push(l.op===7&&l.conditional?42:l.op===2&&l.es?36:l.op,l.mask|(l.inv?128:0),l.x,l.y,l.a,[2,13,14,43].includes(l.op)?data.length:l.b,offset&255,offset>>8);
   assets.push(...data);perms|=l.op>=38?0:l.op>=23?widgetPermission(l.op,l.b):permissions[l.op]
  }
  const p=new Uint8Array(36+records.length+assets.length);
  el('sizeReport').textContent=p.length+' / 8192 B';
  if(p.length>8192)throw Error('Superas 8 KiB. Reduce el tamaño de las imágenes.');
  if(area>240000)throw Error('Demasiada superficie de dibujo. Reduce las capas superpuestas.');
  p.set([65,76,84,82,1,1,perms,15,0,9,layers.some(l=>l.op>=38||l.conditional)?10:layers.some(l=>l.op===2&&l.es)?9:8,...version.map(Number),layers.length,0,...ascii(id)]);
  p.set(records,32);p.set(assets,32+records.length);
  let crc=-1;
  for(const byte of p.subarray(0,-4)){
   crc^=byte;
   for(let i=0;i<8;i++)crc=(crc>>>1)^((crc&1)?0xedb88320:0)
  }
  new DataView(p.buffer).setUint32(p.length-4,~crc,true);
  if(!check091(p))throw Error('El archivo no superó la validación. Revisa las dimensiones y los datos de las capas importadas.');
  return p
 }
 function decode(p){
  if(p[4]===3&&p[5]===4){
   const parts=unpack98(p)?.filter(item=>item.p[5]===1);
   if(!parts?.length)throw Error('El paquete carece de esferas válidas.');
   const chosen=parts.length===1?parts[0].id:prompt(tr99('Escribe el nombre de la esfera que quieres extraer. ')+parts.map(a=>a.id).join(', '),parts[0].id);
   const choice=parts.find(a=>a.id===chosen);
   if(!choice)throw Error('Elige una esfera del paquete.');
   p=choice.p
  }
  if(!check091(p)||p[5]!==1)throw Error('Importa una esfera independiente V1 o un paquete V3 con esferas.');
  const result=[],base=32+p[14]*8;
  for(let i=32;i<base;i+=8){
   const [op,event,x,y,a,b,lo,hi]=p.slice(i,i+8),start=base+lo+256*hi;
   const l=make(op===42?7:op===36?2:op,x,y,a,b);
   if(op===43)l.text=String.fromCharCode(...p.slice(start,start+b)).replaceAll('\x01','{count}').replaceAll('\x02','{goal}');
   if(op===42)l.conditional=true;
   if(op===36)[l.text,l.es]=String.fromCharCode(...p.slice(start,start+b)).split("\0");
   l.mask=event&15;l.inv=!!(event&128);
   if(op===2)l.text=String.fromCharCode(...p.slice(start,start+b));
   if(op===7||op===42){
    l.bytes=p.slice(start,start+Math.ceil(a/8)*b);
   }
   result.push(l)
  }
  return {layers:result,selected:result.length-1,id:String.fromCharCode(...p.slice(16,32)).split('\0')[0],version:p.slice(11,14).join('.')}
 }
 function lettering(value,x,y,scale){pixelText(g,value,x,y,scale)}
function drawLCD(x,y,value='10:58'){
 const color=g.fillStyle;
 function box(x,y,w,h){g.fillRect(x,y,w,h)}
 function circle(x,y,r){
  for(let i=-r;i<=r;i++)for(let j=-r;j<=r;j++)if(i*i+j*j<=r*r)g.fillRect(x+i,y+j,1,1)
 }

 [...value.replace(':','')].forEach((digit,i)=>{
  const m=[63,6,91,79,102,109,125,7,127,111][digit];
  for(let r=0;r<49;r++){
   let u=x+10+i*36+(i>=2?14:0)+Math.floor((48-r)/10);
   for(let k=0;k<3;k++){
    let t=Math.abs(r-2-22*k);
    if(t<=2&&(m&[1,64,8][k]))box(u+4+t,y+r,20-2*t,1,color)
   }
   let v=r>24?r-22:r;if(v<3||v>23)continue;
   let cut=Math.max(0,5-Math.min(v,26-v));
   if(m&(r>24?16:32))box(u+cut,y+r,5-2*cut,1,color);
   if(m&(r>24?4:2))box(u+23+cut,y+r,5-2*cut,1,color)
  }
 });
 circle(x+88,y+15,3,color);circle(x+86,y+33,3,color)
}
 function render(l){
  const {op,x,y,a,b}=l;
  g.fillStyle=l.inv?'white':'black';
  if(op===43)drawTemplate103(g,template103(l.text),x,y,a,linked||{count:5,goal:8});
  else if(op>=38||l.conditional){
   sharedLayer103(g,l.conditional?42:op,x,y,a,b,linked||{count:5,goal:8},g.fillStyle,l.conditional?packPixels(l):null)
  }else if(op>=23){
   const d=previewTime();
   widget98(op,x,y,a,b,d,previewBattery,(u,v,w,h,alt)=>{
    g.fillStyle=l.inv!==!!alt?'white':'black';g.fillRect(u,v,w,h)
   },value=>lettering(value,x,y,a),value=>drawLCD(x,y,value));
  }else if(op===1||op===10)g.fillRect(x,y,op===10?Math.floor(a*6230/8000):a,b);
  else if(op===7){
   const pixels=packPixels(l);
   for(let j=0;j<b;j++)for(let i=0;i<a;i++)if(pixels[j*Math.ceil(a/8)+(i>>3)]&(128>>(i%8)))g.fillRect(x+i,y+j,1,1)
  }else if(op===11)drawLCD(x,y,clock(previewTime()));
  else if(op>=19){
   if(toggles[op-19].checked)paintStatus98(op,x,y,a,(...args)=>g.fillRect(...args))
  }else if(op===17){
   lettering(toggles.map((t,i)=>t.checked?'ACTS'[i]:'-').join(' '),x,y,2);
   lettering('16 C',x,y+22,2)
  }else{
   const d=previewTime(),minute=d.getHours()*60+d.getMinutes();
   const dynamic={3:clock(d),4:widgetDate(d,5)+' '+shortDate99(d),8:pref.fmt?(d.getHours()<12?'AM':'PM'):'',13:String(1440-minute).padStart(4,'0'),14:Math.floor(minute*100/1440)+'%',16:lunar(d).percent+'%'};
   const value=op===2?(lang99==='es'&&l.es?l.es:l.text):dynamic[op]??sample[op];
   const cells=op===2?Math.max(l.text.length,l.es?.length||0):variableCells99[op];
   lettering(value,alignedX99(x,a,value,op,cells),y,a)
  }
 }
 function paint(){
  g.fillStyle='white';g.fillRect(0,0,200,200);
  for(const l of layers)if(l.mask&8)render(l);
  const l=layers[selected],bounds=el('bounds');
  bounds.hidden=!l;
  bounds.className=l&&canResize(l)?'':'fixed';
  if(l){
   const [w,h]=size(l);
   Object.assign(bounds.style,{left:l.x/2+'%',top:l.y/2+'%',width:w/2+'%',height:h/2+'%'});
   el('posX').max=Math.max(0,200-w);el('posY').max=Math.max(0,200-h)
  }
  el('sizeReport').textContent=layers.length+' capas';
  try{
   output=encode();
   report(l&&canResize(l)?'Arrastra las esquinas para cambiar el tamaño o el centro para mover la capa.':'Arrastra la capa para moverla. Los elementos LCD y el panel de estado tienen tamaño fijo.')
  }catch(error){output=null;report(error.message,true)}
  el('downloadFace').disabled=el('tryFace').disabled=!output
 }
 function coords(){
  const l=layers[selected];if(!l)return;
  el('posX').value=l.x;el('posY').value=l.y
 }
 function refreshEditor(){
  const l=layers[selected];
  el('stack').replaceChildren();
  for(let i=layers.length-1;i>=0;i--){
   const item=layers[i],button=document.createElement('button'),symbol=document.createElement('b');
   symbol.textContent=item.op===2?'T':item.op===1?'■':item.op===7?'▧':item.op>=19?'◇':'◷';
   if(item.op===2)button.setAttribute('translate','no');
   button.append(symbol,item.op===2?(lang99==='es'&&item.es?item.es:item.text).slice(0,14):layerName(item));
   button.className=i===selected?'chosen':'';
   button.onclick=()=>{selected=i;refreshEditor();canvas.focus({preventScroll:true})};
   el('stack').append(button)
  }
  el('props').hidden=!l;el('propTitle').textContent=l?layerName(l):'Añade una capa';
  el('raise').disabled=!l||selected===layers.length-1;el('lower').disabled=selected<=0;
  el('undoEdit').disabled=!history.length;
  if(l){
   coords();el('copyRow').hidden=l.op!==2&&l.op!==43;el('copyText').maxLength=l.op===43?180:33;el('copyText').value=l.text;el('copyESRow').hidden=l.op!==2;el('copyES').value=l.es||'';
   formatControls(l);
   el('conditionalRow').hidden=!linked||l.op!==7;
   el('whenGoal').checked=!!l.conditional;
   el('cropRow').hidden=l.op!==7;
   el('cropShape').value=l.cropShape||'rect';
   el('cropControls').hidden=l.cropShape!=='circle';
   el('cropZoom').value=l.cropZoom??100;el('cropX').value=l.cropX??50;el('cropY').value=l.cropY??50;
   el('dimensions').hidden=l.op!==1&&l.op!==41&&!barOps.includes(l.op)&&l.op!==7;
   el('heightLayer').disabled=l.op===7&&l.cropShape==='circle';
   el('widthLayer').value=l.a;el('heightLayer').value=l.b;
   el('toneRow').hidden=!l.gray||!!l.originalBitmap;el('tone').value=l.tone??128;el('dither').checked=!!l.dither;
   el('zoomRow').hidden=isLCD(l)||!(chars[l.op]||l.op===2||l.op>=19&&l.op<=27&&l.op!==23);
   el('zoomLayer').replaceChildren();
   const [baseW,baseH]=size({...l,a:1});
   const maxScale=Math.min(12,Math.floor(200/Math.max(baseW,baseH)));
   for(let i=1;i<=Math.max(maxScale,l.a);i++)el('zoomLayer').add(new Option(i+'×',i));
   el('zoomLayer').value=l.a;el('reverse').checked=l.inv
  }
  paint()
 }

 function add(l){
  remember();layers.push(l);selected=layers.length-1;refreshEditor()
 }
 const palette=[2,3,35,4,5,6,9,10,25,24,16,15,1,23,19,20,21,22,13,14,17,8];
 for(const op of palette)el('kind').add(new Option(names[op],op));
 const hints={35:'Ajusta el diámetro, los índices y las manecillas. Puedes ocultar el borde para superponerlas a una foto.',3:'Elige 12 o 24 horas y el estilo de los dígitos.',4:'Elige el orden de día, mes y año.',9:'Número de pasos fijado como objetivo diario.',10:'Elige qué dato determina la longitud de la barra.',25:'Elige un símbolo. El icono de batería refleja la carga.',24:'La iluminación cambia con la fecha de prueba.',16:'Porcentaje iluminado del disco lunar.',8:'Muestra AM o PM según la hora.'};
 el('kind').onchange=()=>{el('layerHelp').textContent=hints[el('kind').value]||''};
 for(let i=0;i<4;i++){
  const label=document.createElement('label'),input=document.createElement('input');
  input.type='checkbox';input.checked=true;input.onchange=paint;toggles.push(input);
  label.append(input,' '+names[19+i]);el('switches').append(label)
 }
 el('insert').onclick=()=>{

  const op=Number(el('kind').value),l=make(op,16,80,2,0,op===2?'ALTIRO':'');
  if(op===43)l.text='{count} / {goal}';
  if([1,10,41].includes(op)){l.a=120;l.b=12}
  if(op===23){l.a=56;l.b=0}
  if(op===35){l.a=160;l.b=22}
  if(op===24)l.a=4;
  if(op===25)l.a=3;
  if(op===8){l.op=27;l.b=5}
  const [w,h]=size(l);position(l,(200-w)/2,(200-h)/2);add(l)
 };
 // Keep the original pixels so resizing is reversible.
 function prepareBitmap(l){
  if(l.op!==7||l.gray)return;
  l.ow=l.a;l.oh=l.b;l.gray=new Uint8Array(l.a*l.b);l.originalBitmap=true;
  for(let y=0;y<l.b;y++)for(let x=0;x<l.a;x++){
   l.gray[y*l.a+x]=l.bytes[y*Math.ceil(l.a/8)+(x>>3)]&(128>>(x%8))?0:255
  }
 }
 function change(fn){
  const l=layers[selected];if(!l)return;
  remember();prepareBitmap(l);fn(l);position(l,l.x,l.y);refreshEditor()
 }
 el('centerLayer').onclick=()=>change(l=>{l.x=(200-size(l)[0])/2});
 el('trash').onclick=()=>{
  remember();layers.splice(selected,1);selected=Math.min(selected,layers.length-1);refreshEditor()
 };
 function reorder(delta){
  remember();const [l]=layers.splice(selected,1);selected+=delta;layers.splice(selected,0,l);refreshEditor()
 }
 el('raise').onclick=()=>reorder(1);el('lower').onclick=()=>reorder(-1);
 el('undoEdit').onclick=()=>{if(history.length)restore(history.pop())};
 for(const [id,key] of [['posX','x'],['posY','y'],['widthLayer','a'],['heightLayer','b'],['zoomLayer','a']]){
  el(id).onchange=e=>change(l=>{
   l[key]=clamp(Math.round(Number(e.target.value)),Number(e.target.min)||(key==='a'||key==='b'?1:0),Number(e.target.max)||200);
   if(l.op===7&&l.cropShape==='circle'&&(key==='a'||key==='b'))l.a=l.b=l[key]
  })
 }
 function formatControls(l){
  let options=[],title='Formato',index=l.b;
  if(l.op===35){
   options=['Sin marcas','4 marcas','12 horas','60 minutos'];title='Marcas';index=l.b&3;
   el('hands98').value=(l.b>>2)&3;el('rim98').checked=!!(l.b&16)
  }else if(isClock(l)){
   options=['Pixel · como el reloj','LCD · como el reloj',...clockModes.slice(0,5)];
   index=l.op===3?0:l.op===11?1:l.b+2
  }else if(isDate(l)){
   options=['Día semanal + DD/MM',...calendarFormats];index=l.op===4?0:l.b+1
  }else if(barOps.includes(l.op)){
   title='Progreso de';options=progressNames;index=barOps.indexOf(l.op)
  }else if(l.op===25){options=symbolNames;title='Símbolo'}
  else if(l.op===24){options=['Sur','Norte'];title='Hemisferio'}
  else if(l.op===23){options=['Contorno','Relleno'];title='Estilo'}
  el('formatRow').hidden=!options.length;el('formatName').textContent=title;
  const select=el('formatLayer');select.replaceChildren();
  options.forEach((label,i)=>select.add(new Option(label,i)));select.value=index;
  el('handControls').hidden=l.op!==35;
  el('diameterRow').hidden=l.op!==23&&l.op!==35;
  el('diameter').min=l.op===35?32:1;el('diameter').value=l.a
 }
 el('diameter').onchange=e=>change(l=>{
  const diameter=clamp(Math.round(+e.target.value),l.op===35?32:1,200);
  const shift=(l.a-diameter)/2;
  l.x+=shift;l.y+=shift;l.a=diameter
 });
 el('hands98').onchange=e=>change(l=>{l.b=(l.b&19)|(Number(e.target.value)<<2)});
 el('rim98').onchange=e=>change(l=>{l.b=(l.b&15)|(e.target.checked?16:0)});
 el('formatLayer').onchange=e=>change(l=>{
  const i=Number(e.target.value);
  if(l.op===35)l.b=(l.b&28)|i;
  else if(isClock(l)){
   const scale=isLCD(l)?6:l.a;
   l.op=i===0?3:i===1?11:27;l.b=i===1?49:Math.max(0,i-2);
   l.a=isLCD(l)?174:Math.min(scale,l.b===2?4:6)
  }else if(isDate(l)){
   l.op=i?26:4;l.b=Math.max(0,i-1);l.a=Math.min(l.a,Math.floor(200*l.a/size(l)[0]))
  }else if(barOps.includes(l.op))l.op=barOps[i];
  else l.b=i
 });
 el('cropShape').onchange=e=>change(l=>{
  const next=e.target.value;
  if(next==='circle'&&l.cropShape!=='circle'){
   l.rectWidth=l.a;l.rectHeight=l.b;
   const d=Math.min(l.a,l.b);
   l.x+=(l.a-d)/2;l.y+=(l.b-d)/2;l.a=l.b=d
  }else if(next==='rect'&&l.cropShape==='circle'){
   const ratio=(l.rectWidth||l.ow)/(l.rectHeight||l.oh);
   const d=l.a;
   l.a=Math.min(200,Math.round(d*Math.max(1,ratio)));l.b=Math.min(200,Math.round(d*Math.max(1,1/ratio)));
   l.x+=(d-l.a)/2;l.y+=(d-l.b)/2
  }
  l.cropShape=next
 });
 for(const [id,key] of [['cropZoom','cropZoom'],['cropX','cropX'],['cropY','cropY']]){
  el(id).onpointerdown=remember;
  el(id).oninput=e=>{layers[selected][key]=Number(e.target.value);paint()};
 }
 el('resetCrop').onclick=()=>change(l=>{l.cropZoom=100;l.cropX=l.cropY=50});
 el('reverse').onchange=e=>change(l=>{l.inv=e.target.checked});
 el('dither').onchange=e=>change(l=>{l.dither=e.target.checked});
 el('tone').onpointerdown=remember;
 el('tone').oninput=e=>{layers[selected].tone=Number(e.target.value);paint()};
 el('copyES').onfocus=remember;
 el('copyES').oninput=e=>{
  const l=layers[selected];l.es=e.target.value;position(l,l.x,l.y);coords();paint()
 };
 el('copyText').onfocus=remember;
 el('copyText').oninput=e=>{
  const l=layers[selected];l.text=e.target.value;position(l,l.x,l.y);coords();paint();
  el('stack').querySelector('.chosen').lastChild.textContent=l.text.slice(0,14)
 };
 el('fileName').oninput=el('fileVersion').oninput=paint;
 function point(e){
  const r=canvas.getBoundingClientRect();return [(e.clientX-r.left)*200/r.width,(e.clientY-r.top)*200/r.height]
 }
 // Snap edges and centers on each axis. Hold Alt to bypass snapping.
 function alignAxis(layer,axis,raw){
  const length=size(layer)[axis],key=axis?'y':'x';
  const origin=clamp(Math.round(raw),0,200-length);
  const anchors=[0,length/2,length];
  const targets=[{at:100,center:true},{at:0},{at:200}];
  for(const other of layers){
   if(other===layer||!(other.mask&8))continue;
   const extent=size(other)[axis];
   for(const delta of [0,extent/2,extent])targets.push({at:other[key]+delta})
  }
  let best=origin,distance=2.1;
  for(const {at} of targets)for(const offset of anchors){
   const candidate=Math.round(at-offset);
   const gap=Math.abs(candidate-origin);
   if(candidate>=0&&candidate+length<=200&&gap<distance){best=candidate;distance=gap}
  }
  const shown=new Set();
  for(const {at,center} of targets){
   if(shown.has(at)||!anchors.some(offset=>Math.abs(best+offset-at)<=0.5))continue;
   const line=document.createElement('i');
   line.className=center?'middle':'';
   line.style.cssText=axis?'height:1px;width:100%;left:0;top:'+at/2+'%':'width:1px;height:100%;top:0;left:'+at/2+'%';
   el('guides').append(line);shown.add(at)
  }
  return best
 }
 // Anchor the opposite corner and snap to sizes supported by the watch.
 function resizeFromCorner(l,drag,x,y){
  const maxW=drag.west?drag.ax:200-drag.ax,maxH=drag.north?drag.ay:200-drag.ay;
  const w=clamp((x-drag.px)*drag.sx+drag.w,1,maxW);
  const h=clamp((y-drag.py)*drag.sy+drag.h,1,maxH);
  if(l.op===7&&l.cropShape==='circle'){
   l.a=l.b=clamp(Math.round((w+h)/2),1,Math.min(maxW,maxH))
  }else if(l.op===7){
   const scale=(w*drag.w+h*drag.h)/(drag.w*drag.w+drag.h*drag.h);
   const bounded=clamp(scale,1/Math.max(drag.w,drag.h),Math.min(maxW/drag.w,maxH/drag.h));
   l.a=Math.max(1,Math.round(drag.w*bounded));l.b=Math.max(1,Math.round(drag.h*bounded))
  }else if(l.op===1||l.op===41||barOps.includes(l.op)){
   l.a=Math.round(w);l.b=Math.round(h)
  }else if(l.op===23||l.op===35){
   l.a=clamp(Math.round((w+h)/2),l.op===35?32:1,Math.min(maxW,maxH))
  }else{
   const [baseW,baseH]=size({...l,a:1});
   const scale=(w*baseW+h*baseH)/(baseW*baseW+baseH*baseH);
   l.a=clamp(Math.round(scale),1,Math.min(12,Math.floor(maxW/baseW),Math.floor(maxH/baseH)))
  }
  const [newW,newH]=size(l);
  position(l,drag.ax-(drag.west?newW:0),drag.ay-(drag.north?newH:0));
 }
 el('bounds').onpointerdown=e=>{
  const corner=e.target.dataset?.corner,l=layers[selected];
  if(!corner||!l||!canResize(l)||e.button!==0)return;
  e.preventDefault();e.stopPropagation();
  const [px,py]=point(e),[w,h]=size(l);
  const west=corner.includes('w'),north=corner.includes('n');
  drag={resize:true,started:false,west,north,w,h,px,py,sx:west?-1:1,sy:north?-1:1,
        ax:l.x+(west?w:0),ay:l.y+(north?h:0)};
  canvas.setPointerCapture(e.pointerId)
 };
 canvas.onpointerdown=e=>{
  const [x,y]=point(e);
  for(let i=layers.length-1;i>=0;i--){
   const l=layers[i],[w,h]=size(l);
   if(x>=l.x&&x<l.x+w&&y>=l.y&&y<l.y+h){
    selected=i;drag={dx:x-l.x,dy:y-l.y,started:false};canvas.setPointerCapture(e.pointerId);refreshEditor();break
   }
  }
 };
 canvas.onpointermove=e=>{
  if(!drag)return;
  if(!drag.started){remember();drag.started=true;if(drag.resize)prepareBitmap(layers[selected])}
  const [x,y]=point(e),l=layers[selected];
  el('guides').replaceChildren();
  if(drag.resize){
   resizeFromCorner(l,drag,x,y);
   el('widthLayer').value=l.a;el('heightLayer').value=l.b;
   el('diameter').value=l.a;el('zoomLayer').value=l.a;
   coords();paint();return
  }
  if(el('snap').checked&&!e.altKey)position(l,alignAxis(l,0,x-drag.dx),alignAxis(l,1,y-drag.dy));
  else position(l,x-drag.dx,y-drag.dy);
  coords();paint()
 };
 canvas.onlostpointercapture=canvas.onpointerup=canvas.onpointercancel=()=>{const wasResize=drag?.resize;drag=null;el('guides').replaceChildren();if(wasResize)refreshEditor()};
 dialog.onkeydown=e=>{
  e.stopPropagation();
  if(e.target.matches('input,select,textarea'))return;
  const delta={ArrowLeft:[-1,0],ArrowRight:[1,0],ArrowUp:[0,-1],ArrowDown:[0,1]}[e.key];
  if(delta){e.preventDefault();change(l=>{l.x+=delta[0];l.y+=delta[1]})}
  if((e.metaKey||e.ctrlKey)&&e.key==='z'){e.preventDefault();el('undoEdit').click()}
 };
 dialog.onkeyup=e=>e.stopPropagation();
 el('freshAnalog').onclick=()=>{
  remember();layers=[make(35,4,4,192,23)];selected=0;
  el('fileName').value='';el('fileVersion').value='1.0.0';refreshEditor()
 };
 el('fresh').onclick=()=>{
  remember();layers=[make(3,10,76,6)];selected=0;el('fileName').value='';el('fileVersion').value='1.0.0';refreshEditor()
 };
 el('addPhoto').onclick=()=>el('photoFile').click();
 el('photoFile').onchange=async function(){
  const file=this.files[0];this.value='';if(!file)return;
  try{
   const img=await createImageBitmap(file);
   const scale=200/Math.max(img.width,img.height);
   const w=Math.max(1,Math.round(img.width*scale)),h=Math.max(1,Math.round(img.height*scale));
   const tmp=document.createElement('canvas');tmp.width=w;tmp.height=h;
   const ctx=tmp.getContext('2d');ctx.fillStyle='white';ctx.fillRect(0,0,w,h);
   ctx.drawImage(img,0,0,w,h);img.close();
   const rgba=ctx.getImageData(0,0,w,h).data,gray=new Uint8Array(w*h);
   for(let i=0;i<gray.length;i++)gray[i]=Math.round(.299*rgba[4*i]+.587*rgba[4*i+1]+.114*rgba[4*i+2]);
   const l=make(7,Math.floor((200-w)/2),Math.floor((200-h)/2),w,h);
   Object.assign(l,{gray,ow:w,oh:h,tone:128,dither:true});
   remember();layers.unshift(l);selected=0;refreshEditor()
  }catch{report('No se pudo leer la foto. Prueba con un archivo PNG o JPEG.',true)}
 };
 el('downloadFace').onclick=()=>{
  if(!output)return;
  const link=document.createElement('a');
  link.href=URL.createObjectURL(new Blob([output],{type:'application/octet-stream'}));
  link.download=el('fileName').value+'.altiro';link.click();setTimeout(()=>URL.revokeObjectURL(link.href),30000)
 };
 el('tryFace').onclick=()=>{
  if(!output)return;
  const id=el('fileName').value,idx=faces.indexOf(id,14);
  if(idx>=0&&!external093[idx-14]?.studio98){report('Ese nombre ya está instalado. Cambia el identificador para probar tu diseño.',true);return}
  try{
   output.studio98=true;select091(output);output.disabled=false;
   pref.face=faces.indexOf(id,14);pending=null;syncForm();setPage('Reloj');refresh('Studio');dialog.close()
  }catch{report('Comprueba el espacio o usa otro identificador.',true)}
 };
 el('importFace').onclick=()=>el('binaryFile').click();
 el('binaryFile').onchange=async function(){
  const file=this.files[0];this.value='';if(!file)return;
  try{
   if(file.size>65535)throw Error('Archivo demasiado grande.');
   const bytes=new Uint8Array(await file.arrayBuffer()),state=decode(bytes);
   remember();restore(state);
   if(bytes[4]===3)report('Esfera extraída de V3. Se exportará por separado. Usa un identificador libre.')
  }catch(error){report(error.message,true)}
 };
 el('studioLang99').onclick=()=>{toggleLocale99();refreshEditor()};
 el('whenGoal').onchange=e=>change(l=>{l.conditional=e.target.checked});
 editLinkedFace103=(bytes,settings,save)=>{
  const prior=snapshot(),undo=history.splice(0);
  linked=settings;
  const picker=el('kind');
  for(const op of [38,39,40,41,43])picker.add(new Option(names[op],op));
  el('saveLinked').hidden=false;
  el('tryFace').hidden=true;
  el('saveLinked').onclick=()=>{
   try{save(encode());dialog.close()}catch(error){report(error.message,true)}
  };
  dialog.onclose=()=>{
   dialog.onclose=null;linked=null;
   picker.value='2';
   for(let i=0;i<5;i++)picker.remove(picker.options.length-1);
   el('saveLinked').hidden=true;el('tryFace').hidden=false;
   history.splice(0,history.length,...undo);restore(prior)
  };
  if(bytes)restore(decode(bytes));
  else{
   layers=[make(3,10,32,6),make(40,40,108,4),make(41,10,161,180,10)];
   selected=1;el('fileName').value='';el('fileVersion').value='1.0.0';refreshEditor()
  }
  dialog.showModal()
 };
 el('exitEditor').onclick=()=>dialog.close();
 el('openStudio').onclick=()=>{dialog.showModal();refreshEditor()};


 initial()
}
