// Run the standalone simulator and Studio with a drawing stub and persistent storage.
const fs=require('node:fs'),assert=require('node:assert/strict');
const html=fs.readFileSync('AltirOS.html','utf8');
const source=html.split('<script>')[1].split('</script>')[0];
for(const part of fs.readFileSync('AltirOS/src/PortalEN99.h','utf8').split('<script>').slice(1))
 new Function(part.split('</script>')[0]);
const store=new Map();
const localStorage={getItem:k=>store.get(k),setItem:(k,v)=>store.set(k,v),removeItem:k=>store.delete(k)};
function boot(){
 const drawn=[],nodes={};
 const ctx=new Proxy({getImageData:()=>({data:new Uint8ClampedArray(160000)}),fillText:s=>drawn.push(s),measureText:s=>({width:String(s).length*6})},{get:(o,k)=>o[k]??(()=>{})});
 const stub=()=>({value:'',children:[],style:{},getContext:()=>ctx,add(){},append(){},replaceChildren(){},showModal(){},close(){},setAttribute(){},blur(){},addEventListener(){}});
 const label={nodeType:3,data:'Abrir Studio',parentElement:{closest:()=>false}};
 const document={documentElement:{nodeType:1,matches:()=>false,hasAttribute:()=>false,childNodes:[label]},
  getElementById:id=>nodes[id]??=stub(),createElement:stub,querySelectorAll:()=>[],addEventListener(){}};
 const instrumented=source.replace(' initial()\n}', ' initial();globalThis.__studio={encode,decode,restore,sample,snapshot};\n}')
  .replace(/\}\)\(\);\s*$/, `globalThis.__sim={rollDay103,program10,buildApp10,plugins94,launch,date,shortDate99,tr99,act,setPage,check091,unpack98,select091,draw091,alignedX99,start,end,revealEgg,
   state(){return [page,idx,confirmPower99,acceptPower99,pressed.size]},
   expire(){timer={start:now-1000,total:0};timerMax=1;signals04(now-1000,now);return [timer.start,remaining(),timerNotified]},
   repeat(){timerKey("ok");return [timer.start!==null,remaining()]},
   reset(){ringing=7;idx=5;repairStage=2;repairChoice=1;repair95("ok",0,false);return [ringing,alertStart04,timerNotified,timer.start,remaining()]}
  };})();`);
 new Function('document','window','localStorage','Option','setInterval',instrumented)(document,{},localStorage,class{},()=>{});
 return {sim:globalThis.__sim,editor:globalThis.__studio,nodes,label,drawn};
}
const d=new Date(2026,8,18,13,0);
let b=boot();
assert.equal(b.editor.sample[6],'99999');
assert.equal(b.editor.sample[5],'100%');
assert.equal(b.label.data,'Open Studio');
assert.equal(b.sim.date(d),'FRI SEP 18');
assert.equal(b.sim.shortDate99(d),'09/18');
assert.equal(b.sim.tr99('Ajustes'),'Settings');
const pack=Uint8Array.from(fs.readFileSync('SDK/brisa.altiro'));
assert.equal(b.sim.unpack98(pack).length,2);
b.editor.restore(b.editor.decode(pack));
let face=b.editor.encode();
assert(b.sim.check091(face));
const decoded=b.editor.decode(face);
const title=decoded.layers.find(l=>l.op===2);
assert.equal(title.text,'STEPS');assert.equal(title.es,'PASOS');
b.editor.restore(decoded);assert.deepEqual(b.editor.encode(),face);
b.nodes.language99.onclick();
assert.equal(b.label.data,'Abrir Studio');
assert.equal(b.sim.date(d),'VIE 18 SEP');
assert.equal(b.sim.shortDate99(d),'18/09');
b=boot();assert.equal(b.label.data,'Abrir Studio');
b.sim.setPage('Ajustes');b.sim.act('up');b.sim.act('ok');
assert.equal(b.label.data,'Open Studio');
assert.equal(boot().sim.date(d),'FRI SEP 18');
console.log('OK · locales, persistence and bilingual Studio round trip');

// Check the actual package strings rather than translated examples.
const en=boot(), es=boot();
es.nodes.language99.onclick();
const catalog=JSON.parse(fs.readFileSync('i18n/watch.en.json','utf8'));
for(const module of ['Astro','Mascota','18SEP','Tarot']){
 const code=fs.readFileSync('Plugins/modulos/'+module+'.cpp','utf8');
 for(const [,literal] of code.matchAll(/"([^"\n]+)"/g)){
  const key=literal.trim();
  if(key.endsWith('.h')||['Civil','UTC','/5   ^ v   OK'].includes(key)||!/[A-Za-z]/.test(key))continue;
  assert.ok(catalog[key],module+' missing '+key);
  assert.equal(en.sim.tr99(key),catalog[key]);
  assert.equal(es.sim.tr99(key),key);
 }
}
const cards=fs.readFileSync('Plugins/modulos/packed.h','utf8').split('\n');
const strings=line=>Array.from(line.matchAll(/"([^"]+)"/g),m=>m[1]);
const names=strings(cards[1]);
assert.equal(names.length,22);
for(const [i,name] of names.entries()){
 const lines=strings(cards[4+i]);
 assert(lines.length && lines.length<=6);
 for(const text of [name,strings(cards[2])[i],...lines]){
  assert.ok(catalog[text],text);
  assert.equal(en.sim.tr99(text),catalog[text]);
  assert.equal(es.sim.tr99(text),text);
  assert.ok(catalog[text].length*6*(text===name?2:1)<=200,text);
 }
}
assert.equal(strings(cards[8]).map(en.sim.tr99).join(' '),catalog['Pon un límite claro. ¿Qué orden te daría más libertad?']);
for(const [key,value] of Object.entries({'Hambre 2/4   Suciedad 1/4':'Hunger 2/4   Waste 1/4','Edad 12 días':'Age 12 days','Hoy es 18 SEP':'Today is SEP 18','PASOS':'STEPS','META':'GOAL'})){
 assert.equal(en.sim.tr99(key),value);
 assert.equal(es.sim.tr99(key),key);
}
for(const file of ['Plugins/Cumbre','Plugins/Contador','Plugins/Panel','Plugins/Principal','Plugins/Clasica','Plugins/Orbita','Plugins/Selene','SDK/brisa']){
 const bundle=Uint8Array.from(fs.readFileSync(file+'.altiro'));
 for(const {p} of en.sim.unpack98(bundle)||[{p:bundle}]){
  assert(en.sim.check091(p),file);
  const base=32+8*p[14]+(p[5]===4?8:0);
  for(let i=32;i<32+8*p[14];i+=8){
   const [op,,x,y,scale,n,l,h]=p.slice(i,i+8);
   if(op!==36&&op!==2)continue;
   const start=base+l+256*h;
   const labels=String.fromCharCode(...p.slice(start,start+n)).split('\0');
   if(op===2)labels.push(en.sim.tr99(labels[0]));
   assert.equal(labels.length,2);
   for(const label of labels)assert(label.length&&x+6*scale*label.length<=200&&y+8*scale<=200,file+' '+label);
  }
 }
}
console.log('OK · plugin labels, display bounds and 22 Tarot readings');

const checkTimer=boot().sim;
assert.deepEqual(checkTimer.expire(),[null,0,true]);
assert.deepEqual(checkTimer.repeat(),[true,1]);
assert.deepEqual(checkTimer.reset(),[0,null,false,null,300]);

const power=boot().sim;
for(const value of ['9%','82%','100%']){
 assert.equal(power.alignedX99(152,2,value,5)+value.length*12,200);
}
power.setPage('Ajustes');
for(let n=0;n<6;n++)power.act('up');
assert.equal(power.state()[1],19);
power.act('ok');
assert.equal(power.state()[0],'Energía');
power.act('down');power.act('ok');power.act('ok');
assert.deepEqual(power.state().slice(0,3),['Energía',1,false]);
power.act('ok');power.act('down');power.act('ok');
assert.equal(power.state()[0],'Apagado');
power.act('up');assert.equal(power.state()[0],'Apagado');
power.act('ok');assert.equal(power.state()[0],'Reloj');
for(const k of ['back','down','up'])power.start(k);
power.revealEgg();
for(const k of ['up','back','down'])power.end(k);
assert.equal(power.state()[0],'Energía');
power.act('ok');power.act('down');power.act('ok');
assert.equal(power.state()[0],'Reloj');
power.setPage('Botones');
for(const k of ['up','down','ok','back']){
 power.start(k);assert.equal(power.state()[4],1);
 power.end(k);assert.equal(power.state()[4],0);
}
assert.equal(power.state()[0],'Botones');

for(const [op,cells,short] of [[6,5,'6230'],[9,5,'8000'],[14,4,'3%'],[15,6,'9 C'],[16,4,'52%']]){
 for(const scale of [1,2,3]){
  const x=200-6*scale*cells;
  assert.equal(power.alignedX99(x,scale,short,op)+short.length*6*scale,200);
 }
}
assert.equal(power.alignedX99(10,2,'DAY',36,5),34);
assert.equal(power.alignedX99(10,2,'10:58',3),10);

// Compare the browser export with the SDK and exercise the installed app.
const demo=boot();
const ui=demo.nodes;
ui.appOpen.onclick();
ui.appExample.onclick();
ui.appUp.onclick();
ui.appOK.onclick();
ui.appDown.onclick();
ui.appBack.onclick();
assert.match(ui.appStatus.textContent,/1.*1/);
const fixture=Uint8Array.from(fs.readFileSync('SDK/vasos.altiro'));
const face103=demo.sim.unpack98(fixture)[1].p;
demo.editor.restore(demo.editor.decode(face103));
assert.deepEqual(demo.editor.encode(),face103);
const appBytes=demo.sim.buildApp10(ui.appCode.value,'vasos-berry','1.1.0',0,[face103],'vasos',[],{goal:8,daily:true});
const state103={count:3,day:0,goal:8,daily:true};
assert(demo.sim.rollDay103(state103,new Date()));
assert.equal(state103.count,0);
assert.equal(demo.sim.program10(ui.appCode.value,1,4,new Date(),0,{goal:10}).shapes[2].n,50);
assert(demo.sim.unpack98(Uint8Array.from(fs.readFileSync('tests/fixtures/Vasos-alpha1.altiro'))));
assert.deepEqual(Buffer.from(appBytes),fs.readFileSync('SDK/vasos.altiro'));
const classic=Uint8Array.from(fs.readFileSync('Plugins/Clasica.altiro'));
const mix10=demo.sim.buildApp10(ui.appCode.value,'testmix','1.0.0',0,[classic]);
assert.equal(demo.sim.unpack98(mix10).length,2);
demo.sim.select091(mix10);
const index10=demo.sim.plugins94.findIndex(a=>a.id==='testmix');
assert(index10>=0);
demo.sim.launch(100+index10);
demo.sim.act('up');demo.sim.act('ok');
assert.equal(demo.sim.plugins94[index10].p.owner98.count,1);
assert.throws(()=>demo.sim.program10('import os',0,0,new Date()));
console.log('OK Berry app editor, export, buttons and combined package');
// The watch face editor can add a bound layer to a project without an intermediate file.
ui.appDesign.onclick();
ui.fileName.value='daily';
ui.kind.value='43';
ui.insert.onclick();
const linked=demo.editor.snapshot();
assert.equal(linked.layers.at(-1).op,43);
linked.layers.at(-1).text='{vasos} / {meta_diaria} vasos';
linked.layers.at(-1).x=0;
demo.editor.restore(linked);
const linkedBytes=demo.editor.encode();
assert.equal(demo.editor.decode(linkedBytes).layers.at(-1).text,'{count} / {goal} vasos');
assert.equal(demo.sim.unpack98(demo.sim.buildApp10(ui.appCode.value,'water','1.0.0',0,[linkedBytes],'drink',[],{goal:12,daily:true})).length,2);
