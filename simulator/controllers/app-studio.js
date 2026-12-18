function setupApps10(){
 const dialog=$('appStudio'),art=$('appArt'),code=$('appCode'),status=$('appStatus'),input=$('appInput');
 const name=$('appName'),version=$('appVersion'),lang=appLanguage;
 const draw=art.getContext('2d');
 let initial=0,saved=0,current=0,selectedRow=-1,scene=[],drag=null,faces=[],icon=[],original='',component='',adding=false;
 function settings(){
  const goal=Number($('appGoal').value);
  if(!Number.isInteger(goal)||goal<0||goal>63||!Number.isInteger(initial)||initial<0||initial>63)
   throw Error(lang('Use whole numbers from 0 to 63','Usa enteros de 0 a 63'));
  return {goal,daily:goal>0&&$('appDaily').checked,count:saved}
 }
 function faceList(){
  const list=$('attachedFaces');list.replaceChildren();
  faces.forEach((face,i)=>{
   const button=document.createElement('button');
   button.textContent=String.fromCharCode(...face.slice(16,32)).split('\0')[0];
   button.onclick=()=>design(i);list.append(button)
  });
  $('appDesign').disabled=faces.length>=3
 }
 function design(index){
  try{
   editLinkedFace103(faces[index],settings(),bytes=>{
    if(faces.some((face,i)=>i!==index&&face.slice(16,32).join()===bytes.slice(16,32).join()))
     throw Error(lang('Duplicate face ID','ID de esfera repetido'));
    faces[index]=bytes;faceList();preview()
   })
  }catch(error){fail(error)}
 }
 $('appDesign').onclick=()=>design(faces.length);
 $('appStart').onchange=()=>{initial=saved=current=Number($('appStart').value);preview()};
 $('appGoal').onchange=$('appDaily').onchange=()=>preview();
 function preview(key=0){
  try{
   const frame=program10(code.value,key,current,new Date(now),15,settings());
   if(!frame.shapes.length)throw Error(lang('Empty screen','Pantalla vacía'));
   current=frame.state;if(key===3)saved=current;
   scene=frame.shapes;
   draw.fillStyle='white';draw.fillRect(0,0,200,200);
   paintApp10(draw,scene,'black');
   const item=scene.find(s=>s.row===selectedRow);
   if(item){draw.strokeStyle='#048c70';draw.strokeRect(item.left-.5,item.top-.5,item.w+1,item.h+1)}
   status.style.color='#086555';
   status.textContent=lang('State ','Valor ')+current+lang(' · Saved ',' · Guardado ')+saved+' · '+code.value.length+'/768 B';
   const grants=lang(['Clock','Battery','Activity','Weather'],['Reloj','Batería','Actividad','Clima']).filter((_,i)=>frame.permissions&(1<<i));
   $('appInfo').textContent=lang('Watch faces · ','Esferas · ')+faces.length+'  /  '+lang('Permissions · ','Permisos · ')+(grants.join(', ')||'—');
   return true
  }catch(error){scene=[];fail(error);return false}
 }
 function fail(error){status.style.color='#aa3121';status.textContent=error.message}
 function load(source,id='',v='1.0.0',start=0,parts=[],appId=id,image=[],goal=8,daily=false){
  code.value=source;name.value=original=id;component=appId;version.value=v;faces=parts;icon=image;
  $('appStart').value=start;$('appGoal').value=goal;$('appDaily').checked=daily;
  faceList();
  initial=saved=current=start;selectedRow=-1;preview()
 }
 function fresh(){load("var a = state_get()\nif event_key() == 1\n  a = a + 1\nend\nif event_key() == 2\n  a = a - 1\nend\nif a > 63\n  a = 0\nend\nif a < 0\n  a = 63\nend\nstate_set(a)\ndisplay_text(16,22,3,'ALTIRO')\ndisplay_text(16,82,6,str(a))")}
 $('appNew').onclick=fresh;
 $('appExample').onclick=()=>openPackage(Uint8Array.from(atob(sample10),c=>c.charCodeAt(0)),false);
 $('appOpen').onclick=()=>{dialog.showModal();if(!code.value)fresh();else preview()};
 $('appClose').onclick=()=>dialog.close();
 $('appBack').onclick=()=>{current=saved;preview()};
 ['appUp','appDown','appOK'].forEach((id,i)=>$(id).onclick=()=>preview(i+1));
 dialog.onkeydown=dialog.onkeyup=e=>e.stopPropagation();
 code.oninput=()=>{selectedRow=-1;preview()};
 const presets={text:"text(15,150,2,'ABC')",count:'text(15,150,3,str(state_get()))',line:'line(15,60,185,60)',rect:'rect(10,10,180,45)',circle:'circle(148,100,30)',progress:'progress(15,181,170,6,battery_percent())',steps:'text(15,150,2,str(activity_steps()))'};
 $('appAdd').onclick=()=>{
  const old=code.value;
  code.value=old.trimEnd()+'\ndisplay_'+presets[$('appType').value];
  selectedRow=code.value.split('\n').length-1;
  if(!preview()){const msg=status.textContent;code.value=old;selectedRow=-1;preview();fail(Error(msg))}
 };
 $('appRemove').onclick=()=>{
  if(selectedRow<0)return;
  code.value=code.value.split('\n').filter((_,i)=>i!==selectedRow).join('\n');code.oninput()
 };
 function point(e){
  const rect=art.getBoundingClientRect();
  return [Math.floor((e.clientX-rect.left-art.clientLeft)*200/art.clientWidth),Math.floor((e.clientY-rect.top-art.clientTop)*200/art.clientHeight)]
 }
 art.onpointerdown=e=>{
  const [x,y]=point(e);
  const item=[...scene].reverse().find(s=>x>=s.left-1&&x<=s.left+s.w&&y>=s.top-1&&y<=s.top+s.h);
  selectedRow=item?.row??-1;preview();
  if(!item)return;
  if(item.type==='line'&&!item.args.every(v=>/^\d+$/.test(v)))return;
  const line=code.value.split('\n')[item.row];
  if(!/^\s*display_\w+\( *\d+ *, *\d+/.test(line))return;
  art.setPointerCapture(e.pointerId);drag={x,y,item,line}
 };
 art.onpointermove=e=>{
  if(!drag)return;
  const [x,y]=point(e),s=drag.item;
  const dx=clamp(x-drag.x,-s.left,200-s.left-s.w),dy=clamp(y-drag.y,-s.top,200-s.top-s.h);
  const lines=code.value.split('\n');
  lines[s.row]=s.type==='line'?'display_line('+(s.x+dx)+','+(s.y+dy)+','+(s.a+dx)+','+(s.b+dy)+')':
   drag.line.replace(/\( *\d+ *, *\d+/,'('+(s.x+dx)+','+(s.y+dy));
  code.value=lines.join('\n');preview()
 };
 art.onlostpointercapture=()=>drag=null;
 $('appImport').onclick=()=>{adding=false;input.click()};
 $('appFace').onclick=()=>{adding=true;input.click()};
 $('appClear').onclick=()=>{faces=[];faceList();preview()};
 input.onchange=async()=>{
  try{
   const file=input.files[0];input.value='';if(!file)return;
   const invalid=Error(lang('Check file type or component limit','Revisa el tipo de archivo o límite de componentes'));
   if(file.size>65535)throw invalid;
   const p=new Uint8Array(await file.arrayBuffer());
   openPackage(p,adding)
  }catch(error){fail(error)}
 };
 function openPackage(p,adding){
   const invalid=Error(lang('Check file type or component limit','Revisa el tipo de archivo o límite de componentes'));
   const parts=p[4]===1&&p[5]===1&&check091(p)?[{p}]:unpack98(p);
   if(!parts)throw invalid;
   const attached=parts.filter(t=>t.p[5]===1).map(t=>t.p);
   if(adding){
    if(!attached.length||faces.length+attached.length>3)throw invalid;
    const ids=[...faces,...attached].map(face=>face.slice(16,32).join());
    if(new Set(ids).size!==ids.length)throw invalid;
    faces.push(...attached);faceList();preview();return
   }
   if(parts[0].p[32]!==37)throw invalid;
   const pos=p[37]+256*p[38];
   load(appSource10(parts[0].p),String.fromCharCode(...p.slice(16,32)).split('\0')[0],p.slice(11,14).join('.'),p[32],attached,parts[0].id,pos?p.slice(pos,pos+128):[],parts[0].p[34],!!parts[0].p[35])
 };
 $('appExport').onclick=()=>{
  try{
   if(!preview())return;
   const id=name.value.trim();
   const bytes=buildApp10(code.value,id,version.value,initial,faces,id===original?component:id,icon,settings());
   const link=document.createElement('a');
   link.href=URL.createObjectURL(new Blob([bytes]));link.download=id+'.altiro';link.click();
   setTimeout(()=>URL.revokeObjectURL(link.href),1000)
  }catch(error){fail(error)}
 }
}
