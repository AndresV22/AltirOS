// Interpret only the instructions accepted by Script10.h. Never evaluate source as JavaScript.
const appLanguage=(en,es)=>lang99==='es'?es:en;

function program10(source,key,state,date,allowed=15,settings={}){
 const values=new Map(), shapes=[];
 let inside=false,active=true,font=0,permissions=0,lines=0,draws=0,row=0;
 function check(ok){
  if(!ok)throw Error(appLanguage('Check line ','Revisa la línea ')+(row+1))
 }
 const reads={
  event_key:[0,key],event_kind:[0,key?4:1],clock_hour:[1,date.getHours()],clock_minute:[1,date.getMinutes()],
  clock_day:[1,date.getDate()],clock_month:[1,date.getMonth()+1],astro_moon:[1,lunar(date).percent],
  battery_percent:[2,battery05()],activity_steps:[4,steps05()],activity_goal:[4,pref.goal],
  weather_temperature:[8,weather06?26:null]
 };
 function atom(s){
  s=s.trim();
  if(/^(0|[1-9]\d{0,3})$/.test(s))return Number(s);
  if(values.has(s))return values.get(s);
  if(s==='state_get()')return state;
  if(s==='state_goal()')return settings.goal||0;
  if(s==='state_daily()')return Number(!!settings.daily);
  if(s==='state_progress()')return settings.goal?Math.min(100,Math.floor(100*state/settings.goal)):0;
  const name=s.slice(0,-2);
  check(s.endsWith('()')&&Object.hasOwn(reads,name));
  const [bit,value]=reads[name];permissions|=bit;check(!(bit&~allowed));return value
 }
 function compare(a,op,b){
  if(op==='==')return a===b;
  if(op==='!=')return a!==b;
  check(a!==null&&b!==null);
  return op==='<'?a<b:op==='>'?a>b:op==='>='?a>=b:a<=b
 }
 check(source.length<=768&&!/[^\n -~]/.test(source));
 for(const [index,line] of source.split('\n').entries()){
  row=index;
  const s=line.trim();if(!s)continue;
  check(!s.startsWith('var ')||!inside);
  check(++lines<=32);
  if(s==='end'){check(inside);inside=false;active=true;continue}
  if(s.startsWith('if ')){
   check(!inside);inside=true;
   const match=s.match(/^if +(.+?) *(==|!=|>=|<=|>|<) *(.+)$/);check(match);
   const [,left,op,right]=match;
   if(left==='system_language()'){
    check(op==='=='&&/^'(en|es)'$/.test(right));active=lang99===right.slice(1,-1)
   }else active=compare(atom(left),op,right==='nil'?null:atom(right));
   continue
  }
  const assignment=s.match(/^(var +)?([a-h]) *= *([^+-]+?)(?: *([+-]) *(0|[1-9]\d{0,3}))?$/);
  if(assignment){
   const [,decl,name,expr,sign,n]=assignment;
   check(decl?!inside&&!values.has(name):values.has(name));
   const value=atom(expr);
   if(active){check(!sign||value!==null);values.set(name,sign?value+(sign==='+'?1:-1)*Number(n):value)}
   continue
  }
  const call=s.match(/^([a-z_]+)\((.*)\)$/);check(call);
  const fn=call[1],args=call[2].split(/,(?=(?:[^']*'[^']*')*[^']*$)/).map(x=>x.trim());
  if(fn==='state_set'){
   const n=atom(call[2]);if(active){check(Number.isInteger(n)&&n>=0&&n<=63);state=n}
   continue
  }
  check(fn.startsWith('display_'));
  const type=fn.slice(8);
  const arity={font:1,text:4,pixel:2,line:4,rect:4,fill_rect:4,circle:3,disc:3,progress:5,icon:2};
  check(args.length===arity[type]);
  let label='';
  if(type==='text'){
   const arg=args.pop(),match=arg.match(/^str\((.*)\)$/);
   check(args.every(v=>/^\d+$/.test(v)));
   if(match)label=String(atom(match[1])??'nil');
   else{check(/^'[^'\\]{0,33}'$/.test(arg));label=arg.slice(1,-1)}
  }
  const numbers=args.map(atom);
  if(type==='font'){if(active){check([0,1].includes(numbers[0]));font=numbers[0]}continue}
  check(++draws<=8);if(!active)continue;
  check(numbers.every(v=>Number.isInteger(v)&&v>=0&&v<=200));
  const [x,y,a=1,b=1,n]=numbers;
  let left=x,top=y,w=a,h=b;
  if(type==='text'){check(a>=1&&a<=6);w=label.length*6*a+font;h=8*a}
  if(type==='icon')w=h=8;
  if(type==='line'){left=Math.min(x,a);top=Math.min(y,b);w=Math.abs(a-x)+1;h=Math.abs(b-y)+1}
  if(type==='circle'||type==='disc'){left-=a;top-=a;w=h=a*2+1}
  if(type==='progress')check(n<=100);
  check(left>=0&&top>=0&&w>0&&h>0&&left+w<=200&&top+h<=200);
  shapes.push({type,x,y,a,b,n,label,font,left,top,w,h,row,args})
 }
 check(!inside&&draws);
 return {state,shapes,permissions}
}
