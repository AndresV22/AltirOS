// Approximate geocentric elongation, truncated periodic terms, degrees since J2000.

const rad07=0.017453292519943295;
function norm07(x){return x-360*Math.floor(x/360);}
function sn07(x){return Math.sin(norm07(x)*rad07);}
function cs07(x){return sn07(90+x);}
function elong07(t){
 const D=297.8501921+12.19074912*t,M=357.5291092+.98560028*t,L=134.9633964+13.06499295*t,F=93.272095+13.22935024*t;
 return norm07(D+6.289*sn07(L)+1.274*sn07(2*D-L)+.658*sn07(2*D)+.214*sn07(2*L)-2.1*sn07(M)-.114*sn07(2*F)+.059*sn07(2*D-2*L)+.057*sn07(2*D-M-L)+.053*sn07(2*D+L)+.046*sn07(2*D-M)-.035*sn07(D)-.031*sn07(M+L)+.011*sn07(M-L)-.02*sn07(2*M));
}
function phase07(t,target){
 let u=t+norm07(target-elong07(t))/12.19075;
 for(let i=0;i<6;i++)u+=(norm07(target-elong07(u)+180)-180)/12.19075;
 return u;
}
function age07(t){
 let u=t-elong07(t)/12.19075;
 for(let i=0;i<6;i++)u+=(norm07(180-elong07(u))-180)/12.19075;
 return t-u;
}
function height07(t,lat,lon,moon){
 const m=357.5291092+.98560028*t;
 let lambda=280.46646+.98564736*t+1.9146*sn07(m)+.020*sn07(2*m);
 let b=0;
 if(moon){
  const f=93.272095+13.22935024*t,l=134.9633964+13.06499295*t,d=297.8501921+12.19074912*t;
  lambda+=elong07(t);
  b=5.128*sn07(f)+.280*sn07(l+f)+.277*sn07(l-f)+.173*sn07(2*d-f)+.055*sn07(2*d-l+f)+.046*sn07(2*d-l-f)+.033*sn07(2*d+f)+.017*sn07(2*l+f);
 }
 const e=23.43929-.000000356*t,h=280.460618+360.98564736629*t+lon;
 const x=cs07(b)*cs07(lambda),y=cs07(b)*sn07(lambda),z=sn07(b);
 return sn07(lat)*(y*sn07(e)+z*cs07(e))+cs07(lat)*(x*cs07(h)+(y*cs07(e)-z*sn07(e))*sn07(h));
}

function events07(day,lat,lon,moon,limit){
 const cut=sn07(limit);
 let prev=height07(day,lat,lon,moon)-cut;
 let rise=-1,set=-1,minutes=0;
 for(let i=15;i<=1440;i+=15){
  const val=height07(day+i/1440.0,lat,lon,moon)-cut;
  if((prev>=0)!=(val>=0)){
   let lo=i-15,hi=i;
   for(let j=0;j<7;j++){
    const pivot=(lo+hi)/2;
    if((height07(day+pivot/1440,lat,lon,moon)>=cut)==(prev>=0))lo=pivot;
    else hi=pivot;
   }
   const at=(lo+hi)/2;
   if(val>=0){rise=at;minutes+=i-at;}
   else{set=at;minutes+=at-i+15;}
  }else if(val>=0)minutes+=15;
  prev=val;
 }
 return {rise,set,minutes};
}

let skyDay=0;
function drawSky07(d){
 const z=-d.getTimezoneOffset(),base=Date.UTC(d.getFullYear(),d.getMonth(),d.getDate()+skyDay)-z*60000;
 const day=base/86400000-10957.5,t=d.getTime()/86400000-10957.5+skyDay;
 const local=u=>new Date(Math.round((u+10957.5)*1440+z)*60000);
 const dm=q=>locales99[lang99].monthFirst?pad(q.getUTCMonth()+1)+'/'+pad(q.getUTCDate()):pad(q.getUTCDate())+'/'+pad(q.getUTCMonth()+1);
 const hh=n=>n<0?'--:--':pad(Math.floor(Math.round(n)/60))+':'+pad(Math.round(n)%60);
 const event=(moon,angle)=>events07(day,place071[1],place071[2],moon,angle);
 text(['Luna','Sol','Crepúsculos','Luna local','Fases'][idx],7,13,17);
 text(dm(local(day)),193,13,16,'right');box(5,25,190,2);
 if(idx===0){
  const m=lunar(new Date(d.getTime()+skyDay*86400000));
  moon(100,72,39,m);center(m.name,128,17);center(m.percent+'% iluminada',148,15);
  const age=Math.floor(age07(t));center('Edad '+age+(age===1?' día':' días'),166,11);
 }else if(idx===4){
  let first=Math.floor(elong07(t)/90)+1;
  for(let i=0;i<4;i++){
   let k=(first+i)%4,q=local(phase07(t,90*k)),y=45+i*30;
   text(['Nueva','Crec.','Llena','Meng.'][k],7,y,16);center(dm(q),y,16);
   text(pad(q.getUTCHours())+':'+pad(q.getUTCMinutes()),193,y,14,'right')
  }
  center('Próximas fases · hora local',166,11);
 }else if(!place071){
  center('Sin ciudad',70,21);center('Pruebas → Ciudad',117,15)
 }else{
  if(idx===2){
   text('ALBA',35,38,11,'center');text('FIN',165,38,11,'center');
   for(let i=0;i<3;i++){
    let q=event(false,-6*(i+1)),y=62+i*34;
    text(hh(q.rise),35,y,18,'center');center(['Civil','Náut.','Astr.'][i],y,12);text(hh(q.set),165,y,18,'center')
   }
  }else{
   let m=idx===3,q=event(m,m?.125:-.833);
   text('SALIDA',50,43,11,'center');text('PUESTA',150,43,11,'center');
   text(hh(q.rise),50,69,27,'center');text(hh(q.set),150,69,27,'center');
   box(10,95,180,1);box(10,91,2,9);box(188,91,2,9);
   let a=q.rise<0?0:q.rise/8,b=q.set<0?180:q.set/8;
   if(q.minutes>0){if(b>a)box(10+a,92,b-a,7);else{box(10,92,b,7);box(10+a,92,180-a,7)}}
   center(m?'SOBRE EL HORIZONTE':'LUZ DEL DÍA',117,11);center(hh(q.minutes),141,25);
  }
  center(place071[0]+' UTC'+(z>=0?'+':'')+z/60,166,11)
 }
 box(5,177,190,1);center((idx+1)+'/5   ↑ ↓   OK '+(skyDay===7?'hoy':'+1 día'),189,12)
}
function lunar(d){
 const t=d.getTime()/86400000-10957.5,rad=Math.PI/180,s=a=>Math.sin(a*rad);
 const D=297.8501921+12.19074912*t,M=357.5291092+.98560028*t,L=134.9633964+13.06499295*t,F=93.272095+13.22935024*t;
 const a=wrap(D+6.289*s(L)+1.274*s(2*D-L)+.658*s(2*D)+.214*s(2*L)-2.1*s(M)-.114*s(2*F)+.059*s(2*D-2*L)+.057*s(2*D-M-L)+.053*s(2*D+L)+.046*s(2*D-M)-.035*s(D)-.031*s(M+L)+.011*s(M-L)-.02*s(2*M),360);
 const value=Math.cos(a*rad)*Math.cos(5.128*s(F)*rad);
 const name=a<7||a>=353?'Luna nueva':a<83?'Creciente':a<97?'Cuarto creciente':a<173?'Gibosa creciente':a<187?'Luna llena':a<263?'Gibosa menguante':a<277?'Cuarto menguante':'Menguante';
 return {name,percent:Math.round(50*(1-value)),value,waxing:a<180}
}
// Near side, south up. LPI, Planetary Science: A Lunar Perspective, appendix III.
// Name, latitude north, longitude east, diameter km. Small rims enhanced at watch scale.
const craters=[
 ['Tycho',-43.3,-11.2,85],['Copernicus',9.7,-20,93],['Plato',51.6,-9.3,101],
 ['Clavius',-58.4,-14.4,225],['Kepler',8.1,-38,32],['Aristarchus',23.7,-47.4,40],
 ['Gassendi',-17.5,-39.9,110],['Langrenus',-8.9,60.9,132],['Petavius',-25.3,60.4,177],
 ['Ptolemaeus',-9.2,-1.8,153],['Theophilus',-11.4,26.4,100],['Schickard',-44.4,-54.6,227],
 ['Archimedes',29.7,-4,83],['Piccolomini',-29.7,32.2,88],['Albategnius',-11.2,4.1,136],
 ['Arzachel',-18.2,-1.9,97]
];
const terrainCache=new Map();
function lunarTerrain(r){
 if(terrainCache.has(r))return terrainCache.get(r);
 const rad=Math.PI/180, map=new Uint8Array(4*r*r);
 // Approximate basalt plains. Latitude, longitude, half-width and half-height in degrees.
 const plains=[[33,-16,22,18],[27,17,12,11],[8,31,16,12],
 [17,59,11,8],[-7,52,12,15],[-15,35,8,8],[-21,-17,11,10],
 [-24,-39,9,9],[16,-52,20,22],[2,-38,19,10],[-7,-52,16,12],
 [57,-7,38,5],[3,5,12,4],[-5,-69,5,5],[13,-6,8,5]];
 const sites=craters.map(([name,a,b,km])=>{
  let u=-Math.cos(a*rad)*Math.sin(b*rad),v=Math.sin(a*rad),z=Math.cos(a*rad)*Math.cos(b*rad),h=Math.hypot(u,v);
  return {name,u,v,z,h,size:Math.max(1.35,r*km/3474+.55)}
 });
 const bayer=[0,8,2,10,12,4,14,6,3,11,1,9,15,7,13,5];
 for(let j=0;j<2*r;j++)for(let i=0;i<2*r;i++){
  const x=(i+.5)/r-1,y=(j+.5)/r-1,z2=1-x*x-y*y;
  if(z2<=0)continue;
  const z=Math.sqrt(z2),lat=Math.asin(y)/rad,lon=Math.atan2(-x,z)/rad;
  const noise=wrap(Math.sin(i*127.1+j*311.7)*43758.545,1);
  let coast=.12*Math.sin(lon*.53+lat*.21)+.1*Math.cos(lat*.72)+.26*(noise-.5);
  let dist=Infinity;
  for(const [a,b,w,h] of plains)dist=Math.min(dist,((lat-a)/h)**2+((lon-b)/w)**2);
  let shade=dist+coast<1 ? .40+.15*dist : .935;
  shade+=.14*(noise-.5)-.1*(1-z);
  for(const c of sites){
   const dx=(x-c.u)*r,dy=(y-c.v)*r,d=Math.hypot(dx,dy);
   if((c.name==='Tycho'||c.name==='Copernicus')&&d<r*.74){
    let th=Math.atan2(dy,dx);
    if(Math.abs(Math.sin(th*6+Math.sin(th*4)))<.11&&noise>d/r)shade=1;
   }
   if(d>c.size+1.1)continue;
   let along=(dx*c.u+dy*c.v)/c.h,across=(dx*c.v-dy*c.u)/c.h;
   let rho=Math.hypot(along/Math.max(.58,c.z),across);
   if(rho<c.size+1)shade=1;
   if(rho<c.size)shade=rho>c.size-.88||c.name==='Plato'?0:(dx+dy<-.1?.34:.89);
  }
  map[j*2*r+i]=shade>(bayer[(j%4)*4+i%4]+.5)/16?1:0;
 }
 terrainCache.set(r,map);return map
}
function moon(x,y,r,m){
 const shadow=pref.theme?paper:ink,light=pref.theme?ink:paper,map=lunarTerrain(r);
 circle(x,y,r+2,ink);circle(x,y,r+1,paper);circle(x,y,r,shadow);
 for(let j=0;j<2*r;j++){
  const half=Math.sqrt(r*r-(j+.5-r)**2);
  const width=Math.round(half*(1-m.value));
  const start=m.waxing?r-Math.round(half):r+Math.round(half)-width;
  let run=-1;
  for(let i=start;i<=start+width;i++){
   if(i<start+width&&map[j*2*r+i]){if(run<0)run=i}
   else if(run>=0){box(x-r+run,y-r+j,i-run,1,light);run=-1}
  }
 }
}
function digits(s,x,y,w,h,t){
 for(let ch of s){if(ch===':'){box(x,y+h*.29,t,t);box(x,y+h*.65,t,t);x+=t+6;continue}
 let l=h/2-t/2;
 let segments=[[0,0,w,t],[w-t,0,t,l],[w-t,l+t,t,l],[0,h-t,w,t],[0,l+t,t,l],[0,0,t,l],[0,l,w,t]];
 for(let b of ['012345','12','01643','01623','5612','05623','056432','012','0123456','012356'][Number(ch)]){let [a,c,p,q]=segments[b];box(x+a,y+c,p,q)}x+=w+5}
}
function drawHeader(d){text(date(d),10,16,13);if(pref.battery){text(battery05()+'%',158,16,12,'right');frame(164,10,23,12,2);box(187,13,3,6);box(167,13,Math.floor(battery05()*.17),6)}box(9,30,182,2)}
function bar(y){frame(10,y,180,11,2);box(13,y+3,Math.round(174*Math.min(1,steps05()/pref.goal)),5)}
function terminal(d,s,mer){
 box(0,0,200,200);
 function mono(str,y,size=15,right=false){
  ctx.font='bold '+size+'px Menlo,monospace';
  ctx.textAlign=right?'right':'left';ctx.textBaseline='middle';
  ctx.fillStyle=paper;ctx.fillText(tr99(str),right?187:13,y,175)
 }
 mono('watch ~ % ./showTime',19,14);
 mono(s,59,mer?44:50);
 if(mer)mono(mer,69,15,true);
 mono(date(d)+' '+d.getFullYear(),99,16);
 for(let i=13;i<187;i+=8)box(i,115,4,1,paper);
 mono('pasos',134);mono('6.842',134,15,true);
 mono('batería',155);mono(battery05()+'%',155,15,true);
 mono('watch ~ %',182,14);box(98,174,9,15,paper)
}
