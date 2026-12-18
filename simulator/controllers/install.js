function select091(p){
 let id=String.fromCharCode(...p.slice(16,32)).split('\0')[0];
 const existing=plugins94.findIndex(a=>a.id===id);
 if(p!==built091&&p.length+512>free94())throw Error();
 if(groups98.some(g=>g.id===id))throw Error();
 if(p[4]===3&&p[5]===4){
  const parts=unpack98(p);
  // Keep the single Cumbre component in its current face selector slot.
  if(id==='cumbre'&&parts?.length===1&&parts[0].id==='cumbre'&&parts[0].p[5]===1){
   let i=faces.indexOf(id,14);
   const old=external093[i-14],version=Array.from(p.slice(11,14)).join('.');
   if(existing>=0||old?.owner98||old?.[5]===4)throw Error();
   if(old){
    const prev=old.packageVersion?old.packageVersion.split('.').map(Number):old.slice(11,14);
    const delta=[0,1,2].map(k=>p[11+k]-prev[k]).find(v=>v);
    if(delta<0||(!old.packageVersion&&(!delta||old.length!==parts[0].p.length||old.some((v,k)=>v!==parts[0].p[k]))))throw Error()
   }
   if(i<0){i=faces.length;faces.push(id);$('face').add(new Option(id))}
   if(old?.packageVersion===version){$('result091').textContent='Cumbre ya está instalada';return}
   const face=parts[0].p;face.disabled=old?.disabled??false;face.packageVersion=version;face.packageBytes=p.length;
   external093[i-14]=face;syncForm();setPage('Reloj');refresh('Cumbre migrada');return
  }
  if(!parts||existing>=0||faces.includes(id)||parts.some(a=>faces.includes(a.id)||plugins94.some(t=>t.id===a.id)))throw Error();
  const script=parts[0].p;
  const group={id,p,count:p[32],goal:script[32]===37?script[34]:0,daily:!!script[35],day:dayNumber(now)};groups98.push(group);
  for(const item of parts){
   item.p.owner98=group;
   if(item.p[5]===2)plugins94.push({...item,index:0,step:1,count:group.count});
   else{external093.push(item.p);faces.push(item.id);$('face').add(new Option(item.id))}
  }
  setPage('Reloj');syncForm();refresh('Paquete local');$('result091').textContent=id+' · '+p[14]+' apps y '+p[15]+' esferas';return
 }
 if(plugins94[existing]?.p.owner98||external093[faces.indexOf(id,14)-14]?.owner98)throw Error();
 if([2,3,4].includes(p[5])){
  if(faces.indexOf(id,14)>=0&&(p[5]!==4||existing<0)||existing>=0&&plugins94[existing].p[5]!==p[5])throw Error();
  if(p[5]===3){
   if(existing>=0){
    const old=plugins94[existing];
    if(p[11]>old.p[11]){old.p=p;syncForm();$('result091').textContent=id+' actualizado';return}
    $('result091').textContent=id+' ya está instalado. Abre Ajustes → Plugins para activarlo.';return
   }
   if(p[32]===1)group().day=dayNumber(now);
   plugins94.push({id,p,module:p[32]});syncForm();setPage('Reloj');refresh('Paquete instalado');
   $('result091').textContent=id+' · '+[...p.slice(34,34+p[33])].map(i=>faces[faceIDs[i]]).join(' + ');return
  }
  let i=existing<0?plugins94.length:existing;
  plugins94[i]={count:0,step:1,inv:false,...plugins94[i],id,p,index:0};
  if(p[5]===4){
   let f=faces.indexOf(id,14);
   if(f<0){f=faces.length;faces.push(id);$('face').add(new Option(id))}
   external093[f-14]=p;syncForm();
   $('result091').textContent=id+' · App + esfera';setPage('Reloj');refresh('Paquete local');return
  }
  launch(100+i,false);last=now;refresh('App local');$('result091').textContent=id+' · Añadida al menú';return
 }
 if(existing>=0)throw Error();
 {
  let i=faces.indexOf(id,14);
  if(i<0){

   i=faces.length;faces.push(id);$('face').add(new Option(id))
  }
  if(external093[i-14]?.packageVersion){
   if(p===built091){$('result091').textContent='Cumbre ya está instalada';return}
   throw Error()
  }
  p.disabled=external093[i-14]?.disabled??false;external093[i-14]=p
 }
 pending=null;setPage('Reloj');syncForm();refresh('Plugin local');
 $('result091').textContent=String.fromCharCode(...p.slice(16,32)).split('\0')[0]+' · '+p.length+' bytes · Solo en este navegador'
}
$('try091').onclick=()=>select091(built091);
$('load091').onchange=async function(){
 const f=this.files[0];if(!f)return;
 try{
  if(f.size>65535)throw Error();
  const p=new Uint8Array(await f.arrayBuffer());if(!await verify94(p))throw Error();
  select091(p)
 }catch{$('result091').textContent='Paquete dañado o incompatible. Se mantiene la esfera anterior.'}
 this.value=''
};

function home(d){
 if(pref.face>=13){draw091(d);return}
 const look=style[13+faceIDs.indexOf(pref.face)]||0,slot=look>>2;
 nativeHome(d);
 const a=ctx.getImageData(0,0,200,200),orig=a.data.slice();
 for(let y=0;y<(slot?182:200);y++)for(let x=0;x<200;x++){
  let j=((slot?Math.floor(y*200/182):y)*200+x)*4,n=(y*200+x)*4;
  let col=orig[j];if((look&2)&&x&&y<32)col=Math.min(col,orig[j-4]);
  a.data[n]=a.data[n+1]=a.data[n+2]=col
 }
 ctx.putImageData(a,0,0);
 if(slot){box(0,182,200,18);center(['','Batería '+battery05()+'%',steps05()+' pasos',weather06?'Clima · 26 °C':'Sin clima','Luna '+lunar(d).percent+'%'][slot],191,12,true)}
 if(look&1){let img=ctx.getImageData(0,0,200,200);for(let i=0;i<img.data.length;i+=4)img.data[i]=img.data[i+1]=img.data[i+2]=255-img.data[i];ctx.putImageData(img,0,0)}
}
