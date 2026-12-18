// Shared counter and settings for a V3 app and its faces.
function rollDay103(group,date){
 if(!group?.goal)return false;
 const day=dayNumber(date.getTime());
 if(group.daily&&day>group.day){
  group.day=day;
  group.count=0;
  return true
 }
 return false
}
function sharedSize103(op,a,b){
 if(op===41||op===42)return [a,b];
 return [(op===40?5:2)*6*a,8*a]
}
function sharedLayer103(context,op,x,y,a,b,state,color,bytes){
 const {count=0,goal=0}=state||{};
 context.fillStyle=color;
 if(op===41){
  if(goal)context.fillRect(x,y,Math.floor(a*Math.min(count,goal)/goal),b);
 }else if(op===42){
  if(!goal||count<goal)return;
  const stride=Math.ceil(a/8);
  for(let j=0;j<b;j++)for(let i=0;i<a;i++)
   if(bytes[j*stride+(i>>3)]&(128>>(i%8)))context.fillRect(x+i,y+j,1,1)
 }else{
  const value=op===40?count+'/'+goal:String(op===38?count:goal);
  pixelText(context,value,alignedX99(x,a,value,op,op===40?5:2),y,a)
 }
}
let editLinkedFace103;

// Tokens reserve two digits per value in the fixed-width display font.
function template103(text){
 return text.replace(/\{(valor|vasos|count)\}/g,'\x01').replace(/\{(meta|meta_diaria|goal)\}/g,'\x02')
}
function templateCells103(text){
 return text.replace(/[\x01\x02]/g,'00').length
}
function drawTemplate103(context,text,x,y,scale,state){
 const label=text.replaceAll('\x01',String(state?.count??0)).replaceAll('\x02',String(state?.goal??0));
 pixelText(context,label,alignedX99(x,scale,label,43,templateCells103(text)),y,scale)
}
