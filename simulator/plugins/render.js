function lcd093(d,x,y,color,value=clock(d)){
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
function paintStatus98(op,x,y,scale,fill){
 const rows=[[24,60,66,66,66,126,0,24],[60,24,126,153,153,129,66,60],
 [126,66,36,24,24,36,90,126],[0,36,90,90,90,90,36,0]][op-19];
 rows.forEach((bits,r)=>{for(let c=0;c<8;c++)if(bits&(128>>c))fill(x+c*scale,y+r*scale,scale,scale)})
}
// Hold the right edge fixed when a number or translated label changes length.
const variableCells99={5:4,6:5,9:5,14:4,15:6,16:4};
function alignedX99(x,scale,value,op,cells=variableCells99[op]||0){
 return x+Math.max(0,cells-String(value).length)*6*scale
}
function draw091(d,app){
 const p=app?app.p:external093[pref.face-14]||built091,mix=p[5]===4,end=32+8*p[14],base=end+(mix?8:0),event=app?1<<app.index:page==='Esferas'?8:event091;
 const inverted=app?.inv??(mix&&plugins94.find(a=>a.p===p)?.inv);
 if(inverted)box(0,0,200,200);
 if(rollDay103(p.owner98,d)&&app)app.count=0;
 if(app&&p[32]===37){
  const key=app.key10||0;app.key10=0;
  try{
   const frame=program10(appSource10(p),key,app.count,d,p[6],p.owner98);
   if(!frame.shapes.length)throw Error();
   paintApp10(ctx,frame.shapes,inverted?paper:ink);
   app.count=frame.state;if(key===3)p.owner98.count=app.count
  }catch{center(appLanguage('App error','Error de app'),100)}
  return
 }
 for(let i=32;i<end;i+=8){
  const [op,e,x,y,a,b,l,h]=p.slice(i,i+8),off=base+l+h*256;
  const target=e&112;
  if(mix&&(app?target===16:!target))continue;
  if((app||target!==32)&&!(event&e))continue;
  const inv=!!(e&128)!==!!inverted,color=inv?paper:ink;
  if(op===43){
   ctx.fillStyle=color;
   drawTemplate103(ctx,String.fromCharCode(...p.slice(off,off+b)),x,y,a,p.owner98);continue
  }
  if(op>=38){
   sharedLayer103(ctx,op,x,y,a,b,p.owner98,color,p.subarray(off));continue
  }
  if(op===36){
   const value=String.fromCharCode(...p.slice(off,off+b)).split('\0')[lang99==='es'?1:0];
   ctx.font='bold '+(a*9)+'px monospace';ctx.textBaseline='middle';ctx.textAlign='left';ctx.fillStyle=color;
   ctx.fillText(value,alignedX99(x,a,value,op,b-1-value.length),y+4*a,6*a*value.length+.01);continue
  }
  if(op>=23){
   widget98(op,x,y,a,b,d,battery05(),
    (u,v,w,h,alt)=>box(u,v,w,h,alt?(inv?ink:paper):color),
    value=>{ctx.font='bold '+(a*9)+'px monospace';ctx.textBaseline='middle';ctx.textAlign='left';ctx.fillStyle=color;ctx.fillText(value,x,y+4*a,6*a*value.length)},
    value=>lcd093(d,x,y,color,value));
   continue
  }
  if(op>=19&&op<=22){
   const enabled=[alarms.some(item=>item[3]),chrono.start!==null,timer.start!==null,!!chime];
   if(enabled[op-19])paintStatus98(op,x,y,a,(u,v,w,h)=>box(u,v,w,h,color));
   continue
  }
  if(op===17){
   const flags=[alarms.some(a=>a[3]),chrono.start!==null,timer.start!==null,!!chime];
   text(flags.map((v,j)=>v?'ACTS'[j]:'-').join(' '),x,y+8,16,'left',inv);
   text(weather06?'26 C':'Luna '+lunar(d).percent+'%',x,y+30,16,'left',inv);
   continue
  }
  if(op===18){
   const value=app.index?lunar(d).percent:battery05(),back=inv?ink:paper;
   text('PULSO',30,18,17,'left',inv);box(12,36,176,1,color);
   text(app.index?'LUNA':'BATERIA',12,60,16,'left',inv);
   text(value+'%',12,96,32,'left',inv);
   if(app.index){circle(161,92,21,color);circle(161,92,20,back);circle(161,92,10,color)}
   else{box(12,128,176,16,color);box(13,129,174,14,back);box(15,131,Math.floor(170*value/100),10,color)}
   text('ARRIBA / ABAJO     OK PULSO',12,175,9,'left',inv);continue
  }
  if(op===1){box(x,y,a,b,color);continue}
  if(op===11){lcd093(d,x,y,color);continue}
  if(op===10){box(x,y,Math.floor(a*Math.min(1,steps05()/pref.goal)),b,color);continue}
  if(op===7){
   for(let j=0;j<b;j++)for(let k=0;k<a;k++)if(p[off+j*Math.ceil(a/8)+(k>>3)]&(128>>(k%8)))box(x+k,y+j,1,1,color);
   continue
  }
  let val=op===16?lunar(d).percent+'%':op===15?(weather06?'26 C':'-- C'):op===14?Math.floor((d.getHours()*60+d.getMinutes())*100/1440)+'%':op===13?String(1440-d.getHours()*60-d.getMinutes()).padStart(4,'0'):op===12?String(app.count).padStart(4,'0'):op===2?String.fromCharCode(...p.slice(off,off+b)):op===3?clock(d):op===4?days[d.getDay()]+' '+shortDate99(d):op===5?battery05()+'%':op===6?Math.min(99999,steps05()):op===8?(pref.fmt?(d.getHours()<12?'AM':'PM'):''):pref.goal;
  ctx.font='bold '+(a*9)+'px monospace';ctx.textBaseline='middle';ctx.textAlign='left';ctx.fillStyle=color;
  if(op===2&&String.fromCharCode(...p.slice(16,22))==="cumbre")val=tr99(val);
  ctx.fillText(String(val),alignedX99(x,a,val,op),y+4*a,6*a*String(val).length+0.01)
 }
}
