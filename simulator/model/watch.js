const faces=['Principal','Clásica','Minimal','Resumen','Pixel','Terminal','Lunar','Analógica','Mascota','18 SEP','','Actividad','Tarot','Cumbre'];
const apps=['Esferas','Calendario','Clima','Astronomía','Actividad','Mascota','Alarmas','Cronómetro','Temporizador','Cuenta regresiva','Hora mundial','Notificaciones','WiFi','Bluetooth','Panel web','Ajustes','Batería','Fecha y hora','Pruebas','Sistema','Tarot'];
const defaults={face:0,fmt:0,theme:0,up:0,down:0,back:19,vibe:0,rate:2,goal:8000,weight:0,stride:75,low:0,hidden:0,battery:true};
let pref={...defaults},pending=null;
try{Object.assign(pref,JSON.parse(localStorage.getItem('AltirOS01')||'{}'))}catch{}
if(pref.face===10||pref.face>=14)pref.face=2;
const pad=n=>String(n).padStart(2,'0');
let days=locales99[lang99].days.split(' '),months=locales99[lang99].months.split(' ');
const monthDay99=d=>locales99[lang99].monthFirst?months[d.getMonth()]+' '+pad(d.getDate()):pad(d.getDate())+' '+months[d.getMonth()];
const shortDate99=d=>widgetDate(d,locales99[lang99].monthFirst?3:2);
const wrap=(n,l)=>(n%l+l)%l, clamp=(n,a,b)=>Math.max(a,Math.min(b,n));
let now=Date.now(),offset=0,paused=false,last=now,minute=Math.floor(now/60000),page='Reloj',selected=0,idx=0,month=0,count=0,log=[];
let chrono={total:0,start:null},timer={total:0,start:null},timerMax=300;
const elapsed=t=>t.total+(t.start===null?0:now-t.start),seconds=t=>Math.floor(elapsed(t)/1000);
const clock=d=>pad(pref.fmt?d.getHours()%12||12:d.getHours())+':'+pad(d.getMinutes());
const date=d=>days[d.getDay()]+' '+monthDay99(d);
const stamp=d=>pad(d.getHours())+':'+pad(d.getMinutes())+':'+pad(d.getSeconds());
function until(d){let y=d.getFullYear(),a=Date.UTC(y,d.getMonth(),d.getDate()),b=Date.UTC(y,8,18);return ((a>b?Date.UTC(y+1,8,18):b)-a)/86400000}
function setPage(p){skyDay=0;alarmDraft=null;petMode='main';petMessage='';editTime=null;page=p;idx=p==='Esferas'?pref.face:0;month=0;if(apps.includes(p))selected=apps.indexOf(p)}
function save(){try{localStorage.setItem('AltirOS01',JSON.stringify(pending||pref));return true}catch{return false}}
const breeds=['Gato','Conejo','Dragón'];
const dayNumber=t=>{const d=new Date(t);return Math.floor(Date.UTC(d.getFullYear(),d.getMonth(),d.getDate())/86400000)};
