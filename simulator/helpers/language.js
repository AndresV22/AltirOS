// Keep Spanish navigation keys separate from translated display labels.
const locales99={
 en:{labels:catalog99,days:'SUN MON TUE WED THU FRI SAT',months:'JAN FEB MAR APR MAY JUN JUL AUG SEP OCT NOV DEC',name:'English',monthFirst:true,region:'en-US'},
 es:{labels:{},days:'DOM LUN MAR MIÉ JUE VIE SÁB',months:'ENE FEB MAR ABR MAY JUN JUL AGO SEP OCT NOV DIC',name:'Español',monthFirst:false,region:'es-CL'}
};
let lang99='en';
const codes99=Object.keys(locales99);
const next99=()=>codes99[(codes99.indexOf(lang99)+1)%codes99.length];
try{const saved=localStorage.getItem('altir.language');if(codes99.includes(saved))lang99=saved}catch{}
const original99=new WeakMap(),attrs99=new WeakMap();
const words99=new Map();
for(const k of [...new Set(Object.values(locales99).flatMap(locale=>Object.keys(locale.labels)))].sort((a,b)=>b.length-a.length)){
 if(!words99.has(k[0]))words99.set(k[0],[]);
 words99.get(k[0]).push(k)
}
function tr99(value){
 if(lang99==='es'||typeof value!=='string')return value;
 const labels=locales99[lang99].labels;
 if(Object.hasOwn(labels,value))return labels[value];
 const letter=c=>!!c&&/[a-zA-ZÀ-ÿ_]/.test(c);
 let result='';
 for(let i=0;i<value.length;){
  const candidates=words99.get(value[i]);
  const match=candidates&&!letter(value[i-1])&&candidates.find(k=>value.startsWith(k,i)&&!letter(value[i+k.length]));
  if(match){result+=labels[match]??match;i+=match.length}else result+=value[i++]
 }
 return result
}
// Translate text nodes without replacing controls or modifying the user's inputs.
function translate99(node){
 if(node.nodeType===3){
  const parent=node.parentElement;
  if(!parent||!node.data.trim()||parent.closest('script,style,textarea,[translate=no]'))return;
  if(parent.tagName==='OPTION'&&!parent.hasAttribute('value'))parent.value=parent.text;
  const prev=original99.get(node),source=prev&&prev.last===node.data?prev.source:node.data;
  const last=tr99(source);original99.set(node,{source,last});
  if(last!==node.data)node.data=last;
  return
 }
 if(node.nodeType!==1||node.matches('script,style,textarea,[translate=no]'))return;
 if(!attrs99.has(node))attrs99.set(node,['aria-label','placeholder','title','alt'].filter(k=>node.hasAttribute(k)).map(k=>[k,node.getAttribute(k)]));
 for(const [key,val] of attrs99.get(node))node.setAttribute(key,tr99(val));
 for(const child of node.childNodes)translate99(child)
}
function applyLocale99(){
 if(!document.documentElement)return;
 document.documentElement.lang=lang99;
 $('language99').textContent=$('studioLang99').textContent=locales99[next99()].name;
 translate99(document.documentElement)
}
function toggleLocale99(){
 lang99=next99();
 try{localStorage.setItem('altir.language',lang99)}catch{}
 days=locales99[lang99].days.split(' ');months=locales99[lang99].months.split(' ');
 applyLocale99();draw(new Date(now));diagnose()
}
$('language99').onclick=toggleLocale99;
