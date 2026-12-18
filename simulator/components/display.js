const canvas=$('screen'),ctx=canvas.getContext('2d',{willReadFrequently:true}),ink='#000',paper='#fff';
function box(x,y,w,h,c=ink){ctx.fillStyle=c;ctx.fillRect(x,y,w,h)}
function frame(x,y,w,h,n=1){box(x,y,w,h);box(x+n,y+n,w-2*n,h-2*n,paper)}
function text(str,x,y,size=13,align='left',inverse=false,weight=700,max=185){
 ctx.font=weight+' '+size+'px Arial';ctx.fillStyle=inverse?paper:ink;ctx.textAlign=align;ctx.textBaseline='middle';ctx.fillText(tr99(str),x,y,max)}
const center=(s,y,z=14,b=false)=>text(s,100,y,z,'center',b);
function line(x,y,a,b,n=1){ctx.strokeStyle=ink;ctx.lineWidth=n;ctx.beginPath();ctx.moveTo(x,y);ctx.lineTo(a,b);ctx.stroke()}
function circle(x,y,r,c=ink){ctx.fillStyle=c;ctx.beginPath();ctx.arc(x,y,r,0,Math.PI*2);ctx.fill()}
function sun(x,y,r){circle(x,y,r);circle(x,y,r-2,paper);for(let i=0;i<8;i++){let a=i*Math.PI/4;line(x+(r+2)*Math.cos(a),y+(r+2)*Math.sin(a),x+(r+6)*Math.cos(a),y+(r+6)*Math.sin(a),2)}}
