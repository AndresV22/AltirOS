function paintApp10(context,items,color){
  context.fillStyle=context.strokeStyle=color;context.lineWidth=1;
  for(const {type,x,y,a,b,n,label,font} of items){
   if(type==='text'){
    pixelText(context,label,x,y,a,font);
   }else if(type==='pixel')context.fillRect(x,y,1,1);
   else if(type==='fill_rect'||type==='progress')context.fillRect(x,y,type==='progress'?Math.floor(a*n/100):a,b);
   else if(type==='rect')context.strokeRect(x+.5,y+.5,a-1,b-1);
   else if(type==='icon'){
    [24,60,126,219,24,24,60,126].forEach((bits,r)=>{for(let i=0;i<8;i++)if(bits&(128>>i))context.fillRect(x+i,y+r,1,1)})
   }else{
    context.beginPath();
    if(type==='line'){context.moveTo(x+.5,y+.5);context.lineTo(a+.5,b+.5)}
    else context.arc(x+.5,y+.5,a,0,Math.PI*2);
    if(type==='disc')context.fill();else context.stroke()
   }
  }
 };
