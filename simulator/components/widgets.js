const built091=Uint8Array.from(atob('QUxUUgEBBw8ACQEBAAAMAGN1bWJyZQAAAAAAAAAAAAAEDwkIAgAAAAUPkQgCAAAAAQ8JHLYBAAADDw0lBgAAAAgPq1MBAAAABw8AUchIAAABDwCZyC8AAAKPCqIBBQgHBo8KsgIAAAACj3WiAQQNBwmPdbICAAAACo8KrLQDAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAeFIAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAIesAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAEAAYAAAAAAAgAAAAAAAAAAAAAAAAAAAAAGAABwAAAAAH/wAAAAAAAAAAAAAAAAAAAAEAAACAAAAAD/+AAAAAAAAAAAAAAAAAAAAEgAAAAAAAAD//4AAAAAAAAAAAAAAAAAAACgAAOPAAAAB///AAAAAAAAAAAAAAAAAAABAAADjuAAAA///4AAAAAAAAAAAAAAAAAABAAAA44wAAAP//+AAAAAAAAAAAAAAAAAAAIAAAOONAAAH///wAAAAAAAAAAAAAAAAAA4AAADjjgAAD///+AAAAAAAAAAAAAAAAAAQAAAA447gAA////gAAAAAAAAAAAAAAAAAIAAAAOOOMAAP///4AAAAAAAAAAAAAAAAA0AAAADjjjQAD///+AAAAAAAAAAAAAAAAACAAAAA4447AA////gAAAAAAAAAAAAAAAAUAAAABOOOuEAf///8AAAAAAAAAAAAAAAACCQEAITjnrjgD///+AAAAAAAAAAAAAAAAOSkFACW85768AAAAAAAAAAAAAAAAAAAAAG2tDAG1vve+/gP///4AAAAAAAAAAAAAAAF9vh4B9/7//v8D///+AAAAAAAAAAAAAAAH//w8A///////wAAAAAAAAAAAAAAAAAAAB//4/AP//////+H///wAAAAAAEAAAAAAAB//4fgH///////8///4AAAAAACIAAAAAABf/8P4B////////gAAAAAAAAAAVAAAAAAB//+H8A////////9///AAAAAAAeqgAAAAA///D/AP///////////gAAAAAAJVQAAAAAv//h/gH/////////gAAAAAAAAV6u4gAAA///w/wD///////////wAAAACqqt1VUEAAP//4f8A//////////iAAAAgEFVX+7upAAP//8P+Af/////////+AAAAIiqqr//VVQAf//+H/gH//////////4AAACd1VV//u6uAH///H/wD///////////AAgAqqqr///3VVX///D/8A///////////+AIAd3f/////67v///h/+Af///////////4CCqq6///////X///w//gH///////////+IlV3f///////v///4f/wD////////////6Kq/////////9///8P/8A/////////////zd3////////////+n/+Af/////////////6r/////////////z//gH/////////////9//////////////7//wL///////////////////////////////5V///////////////////////////////+q////////////////////////////////Vf///////////////////////////////6r///////////////////////////////9V///////////////////////////////+v//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////gAAAAAAAAAAAAAAAP////////////////4AACMAiAgKAQqQAAH/////////////wAAAAUIFFCAACAiCUgAAAAAf/////////wAAAqAxqAheGABiyFAAAAAAB//////////8AABAf/oCAlY/+AJgAB8AAAH////////wAAAAFFoCAEoASQAUgAAAAAAAf///////wAAAAAgAIwoMcECgIgAAAAAAAB///////wAAAAABQAASKwGAqKAAAD/AAAAH//////wAfAAAAKSiAKBAKlMAAAAAAAAAAf/////wAAAAAAAeDMRQAYCAAAAAAAAAAAB/////wf4AAAAAAEhMRH/kAAAAAAAAA/+AH////wAAAAAAAAAHYJAAAgAAAAAAAAAAAAf///wAAAAAAAAAAQIAzQVgAAAAAAAAAP/h///wAAAD//gAABgEAISjj+AAAAAAOAAAAH//wAAAAAAAAAAEARmAAgAAAAAAAAAAAAAf/wAAAAAAAAAAABv/wAAAAAAAAAAAAB/wB/wAAAAAADwAAABqf/KAAAADwAAAAAAAAAHwAAAAAAABwAAAD6CIAAAAAAAAAAAAAAAAQAAAAAAAAAAAAA4AT/wAAAAAAAAAAAAAABQQVNPU01FVEEr5+5I'),c=>c.charCodeAt(0));
// Studio and the simulator validator share these dimensions.
const calendarFormats=['DD/MM/AAAA','MM/DD/AAAA','DD/MM','MM/DD','AAAA-MM-DD','Día de la semana','Día del mes','Mes abreviado','Año','DD MMM','DD/MM/AA','MM/DD/AA','Mes numérico'];
const symbolNames=['Batería con carga','Actividad · corredor','Árbol','Corazón','Calendario','Gota','Sol','Nube','WiFi','Rayo','Diana','Ubicación','Paraguas','Flecha'];
const progressNames=['Meta diaria de pasos','Batería restante','Día transcurrido','Semana desde el lunes','Mes transcurrido','Año transcurrido','Iluminación lunar','Hora transcurrida'];
const barOps=[10,28,29,30,31,32,33,34];
const clockModes=['24 h','12 h','12 h con AM/PM','LCD 24 h','LCD 12 h','Solo AM/PM'];
const symbols98=[[0,126,66,67,67,66,126,0],[12,12,48,90,24,36,68,8],[24,60,126,255,126,60,24,24],[0,102,255,255,126,60,24,0],[36,126,255,66,90,82,66,126],[24,24,60,60,126,126,60,0],[24,90,60,231,231,60,90,24],[0,56,68,198,129,129,126,0],[0,126,129,60,66,24,0,24],[16,48,96,254,12,24,48,32],[24,36,66,153,153,66,36,24],[16,40,68,146,146,68,40,16],[24,60,126,219,24,24,88,48],[16,56,124,254,16,16,56,0]];
function widgetSize(op,a,b){
 if(op===23||op===35)return [a,a];
 if(op===24)return [16*a,16*a];
 if(op===25)return [8*a,8*a];
 if(op===26)return [6*a*[10,10,5,5,10,3,2,3,4,6,8,8,2][b],8*a];
 if(op===27)return b===3||b===4?[174,49]:[6*a*(b===5?2:b===2?8:5),8*a];
 return [a,b]
}
function widgetPermission(op,b){
 if(op===23)return 0;
 if(op===25)return b===0?2:0;
 return op===28?2:1
}
function widgetDate(d,b){
 const dd=pad(d.getDate()),mm=pad(d.getMonth()+1),year=String(d.getFullYear()),yy=year.slice(-2);
 const month=months[d.getMonth()];
 return [dd+'/'+mm+'/'+year,mm+'/'+dd+'/'+year,dd+'/'+mm,mm+'/'+dd,year+'-'+mm+'-'+dd,
  (lang99==='en'?days:['DOM','LUN','MAR','MIE','JUE','VIE','SAB'])[d.getDay()],dd,month,year,dd+' '+month,dd+'/'+mm+'/'+yy,mm+'/'+dd+'/'+yy,mm][b]
}
function barFraction(op,d,battery){
 const year=d.getFullYear(),month=d.getMonth(),day=d.getDate();
 const elapsed=(d.getHours()*60+d.getMinutes())/1440;
 switch(op){
  case 28:return battery/100;
  case 29:return elapsed;
  case 30:return ((d.getDay()+6)%7+elapsed)/7;
  case 31:return (day-1+elapsed)/new Date(year,month+1,0).getDate();
  case 32:return ((Date.UTC(year,month,day)-Date.UTC(year,0,1))/86400000+elapsed)/(new Date(year,1,29).getMonth()===1?366:365);
  case 33:return lunar(d).percent/100;
  case 34:return d.getMinutes()/60
 }
}
// Project the lunar terminator row by row as in the firmware.
// Draw ticks and hands at integer pixel coordinates to match the display.
function analog98(x,y,diameter,style,date,fill){
 const r=Math.floor((diameter-1)/2),cx=x+Math.floor(diameter/2),cy=y+Math.floor(diameter/2);
 const marks=style&3,hands=(style>>2)&3,border=style&16;
 const reach=r-(border?2:0);
 function line(x0,y0,x1,y1){
  const dx=Math.abs(x1-x0),dy=-Math.abs(y1-y0);
  const sx=x0<x1?1:-1,sy=y0<y1?1:-1;
  let error=dx+dy;
  while(true){
   fill(x0,y0,1,1);
   if(x0===x1&&y0===y1)break;
   const twice=2*error;
   if(twice>=dy){error+=dy;x0+=sx}
   if(twice<=dx){error+=dx;y0+=sy}
  }
 }
 function stroke(turn,start,end,halfWidth){
  const sx=Math.sin(turn*2*Math.PI),sy=-Math.cos(turn*2*Math.PI);
  const horizontal=Math.abs(sx)>=Math.abs(sy);
  for(let k=-halfWidth;k<=halfWidth;k++){
   const ox=cx+(horizontal?0:k),oy=cy+(horizontal?k:0);
   line(ox+Math.round(start*sx),oy+Math.round(start*sy),
        ox+Math.round(end*sx),oy+Math.round(end*sy))
  }
 }
 if(border){
  for(let i=0;i<=r;i++){
   const j=Math.round(Math.sqrt(r*r-i*i));
   for(const u of [-1,1])for(const v of [-1,1]){
    fill(cx+u*i,cy+v*j,1,1);fill(cx+u*j,cy+v*i,1,1)
   }
  }
 }
 const ticks=[0,4,12,60][marks];
 for(let i=0;i<ticks;i++){
  const major=(4*i)%ticks===0,hour=(12*i)%ticks===0;
  const len=Math.max(1,Math.floor(reach/(major?7:hour?10:25)));
  stroke(i/ticks,reach-len,reach,major&&diameter>=104?1:0)
 }
 const minutes=date.getHours()*60+date.getMinutes(),tail=hands===2?-Math.floor(reach/6):0;
 const weight=hands===0?0:Math.floor(diameter/80);
 stroke(minutes%720/720,tail,Math.floor(reach*.54),weight);
 stroke(minutes%60/60,tail,Math.floor(reach*.81),Math.floor(weight/2));
 const pin=Math.max(1,Math.floor(diameter/48));
 for(let j=-pin;j<=pin;j++){
  const w=Math.round(Math.sqrt(pin*pin-j*j));fill(cx-w,cy+j,w*2+1,1)
 }
}
function widget98(op,x,y,a,b,d,battery,fill,write,lcd){
 if(op===35)return analog98(x,y,a,b,d,fill);
 if(op===26)return write(widgetDate(d,b));
 if(op===27){
  const hour=d.getHours(),period=hour<12?'AM':'PM';
  const value=pad(b===0||b===3?hour:hour%12||12)+':'+pad(d.getMinutes());
  if(b===3||b===4)return lcd(value);
  return write(b===5?period:value+(b===2?' '+period:''))
 }
 if(op>=28)return fill(x,y,Math.floor(a*barFraction(op,d,battery)),b);
 if(op===25){
  symbols98[b].forEach((bits,r)=>{for(let c=0;c<8;c++)if(bits&(128>>c))fill(x+c*a,y+r*a,a,a)});
  if(!b)fill(x+2*a,y+3*a,Math.round(4*a*battery/100),2*a);
  return
 }
 const moon=op===24?lunar(d):null,n=moon?a*16:a;
 const terrain=moon&&n>=48?lunarTerrain(48):null;
 for(let row=0;row<n;row++){
  const dy=2*row+1-n,edge=Math.floor(Math.sqrt(n*n-dy*dy)),start=Math.floor((n-edge)/2);
  for(let col=start;col<n-start;col++){
   const dx=2*col+1-n,rim=n<=2||dx*dx+dy*dy>=(n-2)**2;
   if(rim||(!moon&&b))fill(x+col,y+row,1,1);
   else if(moon){
    const i=Math.floor(row*96/n)*96+Math.floor(col*96/n);
    const light=(moon.waxing!==!!b?-dx:dx)>moon.value*edge;
    fill(x+col,y+row,1,1,light&&(!terrain||!!terrain[b?9215-i:i]))
   }
  }
 }
}
