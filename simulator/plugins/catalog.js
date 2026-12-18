function unpack98(p){
 const n=p.length,parts=[],icons=new Set(),ids=new Set();
 const word=i=>p[i]+256*p[i+1];
 let cursor=33+6*(p[14]+p[15]),permissions=0,crc=-1;
 if(n<43||n>65535||p.slice(0,6).join()!=='65,76,84,82,3,4'||!['15,0,9,8','15,0,9,9','15,0,9,10'].includes(p.slice(7,11).join())||!(p[11]|p[12]|p[13])||p[14]>3||p[15]>3||cursor<=33||cursor>n-4||p[32]>63||!/^[a-z][a-z0-9-]*\x00+$/.test(String.fromCharCode(...p.slice(16,32))))return;
 for(let i=0;i<n-4;i++){crc^=p[i];for(let j=0;j<8;j++)crc=(crc>>>1)^((crc&1)?0xedb88320:0)}
 for(let i=0;i<4;i++)if(((~crc>>>(8*i))&255)!==p[n-4+i])return;
 for(let j=0;j<p[14]+p[15];j++){
  let q=33+6*j,off=word(q),len=word(q+2),icon=word(q+4);
  if(off!==cursor||off+len>n-4)return;
  const item=p.slice(off,off+len),id=String.fromCharCode(...item.slice(16,32)).split('\0')[0];
  if(!check091(item,p[14]===1&&j===0)||item[9]===9&&item[10]>p[10]||item[5]!== (j<p[14]?2:1)||ids.has(id))return;
  cursor+=len;ids.add(id);permissions|=item[6];
  if(icon&&!icons.has(icon)){if(icon!==cursor||cursor+128>n-4)return;icons.add(icon);cursor+=128}
  parts.push({id,p:item})
 }
 if(cursor===n-4&&permissions===p[6])return parts
}
async function verify94(p){
 if(p[4]===3&&p[5]===4)return !!unpack98(p);
 if(!([2,3].includes(p[4])&&p[5]===3))return check091(p);
 const hash=await crypto.subtle.digest('SHA-256',p);
 return Array.from(new Uint8Array(hash),n=>n.toString(16).padStart(2,'0')).join('')===hashes94[p[14]-1+(p[4]===3?4:0)]
}
let draft103;
let mode94='browse',choice94=0,integrated94=pref.face<14?pref.face:2;
function packages94(){
 return external093.map((p,i)=>({p,i,id:faces[14+i],on:!p.disabled})).filter(a=>a.p[5]!==4&&!a.p.owner98)
  .concat(plugins94.map((a,i)=>({p:a.p,i,id:a.id,on:!a.disabled,app:true})).filter(a=>!a.p.owner98))
  .concat(groups98.map(g=>({group:g,p:g.p,id:g.id,on:!g.disabled})))
}
function manage94(k,v,long){
 const list=packages94(),a=list[idx];
 if(long)return;
 if(mode94==='deleted'){if(!v)mode94='browse';return}
 if(k==='back'||!a){
  if(mode94==='browse'&&!v){setPage('Ajustes');idx=14}
  mode94='browse';return
 }
 if(mode94==='browse'){
  if(v)idx=wrap(idx+v,list.length);
  else{choice94=0;mode94='actions'}
  return
 }
 if(mode94==='goal'||mode94==='daily'){
  if(v){
   if(mode94==='goal')draft103.goal=wrap(draft103.goal-1-v,63)+1;
   else draft103.daily=!draft103.daily
  }else if(k==='ok'){
   if(mode94==='goal')mode94='daily';
   else{Object.assign(a.group,draft103,{day:dayNumber(now)});mode94='browse'}
  }
  return
 }
 if(v){choice94=wrap(choice94+v,mode94==='actions'&&a.group?.goal?3:2);return}
 if(choice94===2){
  rollDay103(a.group,new Date(now));
  draft103={goal:a.group.goal,daily:a.group.daily};mode94='goal';return
 }
 if(k!=='ok')return;
 if(mode94==='actions'&&choice94){mode94='confirm';choice94=0;return}
 const remove=mode94==='confirm',i=a.i,f=14+i;
 mode94='browse';
 if(remove&&!choice94)return;
 if(a.group){
  const g=a.group;g.disabled=a.on;
  for(let j=plugins94.length-1;j>=0;j--)if(plugins94[j].p.owner98===g){
   if(remove)plugins94.splice(j,1);else plugins94[j].disabled=a.on
  }
  for(let j=external093.length-1;j>=0;j--)if(external093[j].owner98===g){
   if(pref.face===14+j&&(remove||a.on))pref.face=integrated94;
   if(remove){external093.splice(j,1);faces.splice(14+j,1);$('face').options?.[14+j]?.remove();if(pref.face>14+j)pref.face--}
   else external093[j].disabled=a.on
  }
  if(remove)groups98.splice(groups98.indexOf(g),1);
  syncForm();save()
 }else if(a.app){
  if(remove&&a.p[5]===4){
   const n=external093.indexOf(a.p),f=14+n;
   if(n>=0){external093.splice(n,1);faces.splice(f,1);$('face').options?.[f]?.remove();
    if(pref.face===f)pref.face=2;else if(pref.face>f)pref.face--}
  }
  if(remove)plugins94.splice(i,1);
  else plugins94[i].disabled=a.on;
  syncForm();save()
 }else{
  if(remove){
   external093.splice(i,1);faces.splice(f,1);$('face').options?.[f]?.remove();
   if(pref.face===f)pref.face=integrated94;else if(pref.face>f)pref.face--
  }else{a.p.disabled=a.on;if(a.on&&pref.face===f)pref.face=integrated94}
  save();syncForm()
 }
 if(remove){mode94='deleted';idx=Math.min(idx,Math.max(0,list.length-2))}
}
function drawManager94(){
 const list=packages94(),a=list[idx];
 if(mode94==='deleted'||!a){
  center(mode94==='deleted'?'Eliminado':'Sin plugins',80,18);center('OK volver',178);return
 }
 center(a.id,50,17);center((a.p[5]===4?'App + esfera':a.app?'App':'Esfera')+(a.on?' activa':a.app?' desactivada':' inactiva'),73,13);
 if(mode94==='browse'){
  center('v'+a.p.slice(11,14).join('.')+'   '+a.p.length+' B',98,12);
  center((idx+1)+' / '+list.length,133,18);center('↑ ↓ elegir   OK opciones',180,13);return
 }
 if(mode94==='goal'||mode94==='daily'){
  const goal=mode94==='goal';
  center(goal?'Meta diaria':'Reinicio diario',99,16);
  center(goal?String(draft103.goal):draft103.daily?'Activado':'Desactivado',133,21);
  center(goal?'OK siguiente':'OK guardar',180,12);return
 }
 const confirm=mode94==='confirm';
 const extra=!confirm&&a.group?.goal;
 if(!extra)center(confirm?'Borrado permanente':a.on&&!a.app&&pref.face===a.i+14?'Volver a la esfera integrada':'',91,12);
 [confirm?'Cancelar':a.on?'Desactivar':'Activar','Eliminar',...(extra?['Ajustes']:[])].forEach((s,j)=>{
  if(j===choice94)box(5,(extra?83:102)+31*j,190,29);
  center(s,(extra?98:118)+31*j,16,j===choice94)
 });
 center('OK elegir   Atrás volver',183,12)
}
const visible05=()=>appOrder.filter(available94).filter(id=>id===15||!(pref.hidden&(1<<id))).concat(plugins94.flatMap((a,i)=>safe95||a.disabled||a.module?[]:[100+i]));
function status05(){
 return [alarms.some(a=>a[3])||snoozeAt.some(Boolean)?'ALM':'',timer.start!==null&&remaining()?'TMR':'',chrono.start!==null?'CRO':'',pref.low&&battery05()<=pref.low?'BAT!':''].filter(Boolean).join(' ')
}
