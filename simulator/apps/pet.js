function newborn(name){return {name,age:0,hunger:0,dirt:0,fed:false,clean:false}}
function family(){return {day:dayNumber(Date.now()),active:0,pets:breeds.map(()=>newborn(''))}}
let homePets=family(),previewPets=null,petMode='main',breedChoice=0,petMessage='',petStorage=true;
let hadFamily=false;
try{
 const data=JSON.parse(localStorage.getItem('altir-pets-v1'));hadFamily=!!data;
 if(data&&data.pets?.length===3&&data.pets[data.active]&&Number.isInteger(data.day))homePets=data
}catch{petStorage=false}
const suggestions=['MILO','NUBE','BRASA'];
const cleanName=v=>String(v||'').trim();
const legacyName=cleanName(pref.pet);
homePets.pets.forEach((p,i)=>{p.name=cleanName(p.name)||(i===homePets.active&&legacyName)||suggestions[i]});
delete pref.pet;
const group=()=>previewPets||homePets;
const animal=()=>group().pets[group().active];
const sad=p=>Math.max(p.hunger,p.dirt);
const stageName=p=>p.age>=7?'Adulto':p.age>=3?'Joven':'Cría';
const dead=p=>sad(p)>=4;
function storePets(){
 if(previewPets)return;
 try{localStorage.setItem('altir-pets-v1',JSON.stringify(homePets))}catch{petStorage=false}
}
storePets();
const alphabet='ABCDEFGHIJKLMNÑOPQRSTUVWXYZ';
let entered='',letter=0,adopting=false;
function beginName(adopt){
 petMode='name';adopting=adopt;entered='';letter=0;petMessage=''
}
function nameKey(k){
 if(k==='back'){
  if(entered.length){entered=entered.slice(0,-1);letter=0}
  else petMode='main';
  return
 }
 if(k==='up'||k==='down'){
  if(entered.length<5)letter=wrap(letter+(k==='up'?1:-1),alphabet.length+1);
  return
 }
 if(letter){entered+=alphabet[letter-1];letter=0;return}
 if(!entered)return;
 const i=group().active;
 if(adopting)group().pets[i]={...newborn(entered),namedOnce:true};
 else animal().name=entered;
 storePets();petMode='main';idx=0;petMessage=adopting?'¡Hola, '+entered+'!':'Nombre guardado'
}
function nameDial(){
 const len=entered.length;
 center((adopting?'Adoptar':'Nombre')+' · '+breeds[group().active],45,14);
 for(let i=0;i<5;i++){
  const x=32+i*34;
  if(i===len){if(letter)box(x-14,61,28,37);else frame(x-14,61,28,40,2)}
  if(i<len)text(entered[i],x,80,24,'center');
  else if(i===len&&letter)text(alphabet[letter-1],x,80,24,'center',true);
  box(x-11,94,22,2,i===len&&letter?paper:ink)
 }
 center(len===5?'FIN':letter?'↑   '+alphabet[letter-1]+'   ↓':len?'FIN   ·   ↑ ↓ Otra letra':'↑ ↓ Elegir letra',120,16);
 box(10,139,180,1);
 center(letter?'OK para ingresar':len?'OK para guardar':'↑ A     ↓ Z',156,14);
 center(len?'Atrás para borrar':'Atrás para cancelar',181,12)
}
function advancePets(t){
 if(!available94(5)){group().day=dayNumber(t);return}
 const g=group(),p=animal(),target=dayNumber(t);
 if(target<=g.day)return;
 if(page==='Mascota'&&petMode!=='name'){idx=0;petMode='main'}
 for(let n=g.day;n<target&&!dead(p);n++){
  p.age++;
  p.hunger=p.fed?0:p.hunger+1;
  p.dirt=p.clean?0:p.dirt+1;
  p.fed=p.clean=false
 }
 g.day=target;petMessage='';storePets()
}
function startPreview(){
 if(previewPets)return;
 advancePets(Date.now());
 previewPets=JSON.parse(JSON.stringify(homePets));previewPets.day=dayNumber(now);
}
function previewDate(t){
 startPreview();
 if(dayNumber(t)<previewPets.day){
  // Rebuild the trial from the saved pets, never altering the real calendar.
  previewPets=JSON.parse(JSON.stringify(homePets));previewPets.day=Math.min(homePets.day,dayNumber(t));
  petMode='main';petMessage='';if(page==='Mascota')idx=0;$('breed').selectedIndex=group().active;
 }
 advancePets(t)
}
function chooseBreed(i){
 group().active=i;petMode='main';idx=0;petMessage='';storePets();$('breed').selectedIndex=i
}
function petKey(k,v){
 if(petMode==='name'){nameKey(k);return}
 const p=animal();
 if(petMode==='breed'){
  if(v)breedChoice=wrap(breedChoice+v,3);
  else if(k==='back')petMode='main';
  else chooseBreed(breedChoice);
  return
 }

 if(k==='back'){leave();return}
 if(v){idx=wrap(idx+v,dead(p)?2:4);petMessage='';return}
 if(idx===(dead(p)?1:3)){petMode='breed';breedChoice=group().active;return}
 if(dead(p)||idx===2){beginName(dead(p));return}
 if(idx===0){
  petMessage=p.fed?'Ya comió hoy':'¡Comió!';
  p.fed=true;p.hunger=0
 }else{
  petMessage=p.clean?'Ya está limpio':'¡Todo limpio!';
  p.clean=true;p.dirt=0
 }
 storePets()
}
function litter(p){
 for(let j=0;j<p.dirt;j++){
  const x=6+j*14;box(x,106,11,3);box(x+2,103,7,3);box(x+4,100,3,3)
 }
}
function drawPet(){
 if(petMode==='name'){nameDial();return}
 const g=group(),i=petMode==='breed'?breedChoice:g.active,p=g.pets[i],gone=dead(p);

 if(petMode==='breed'){
  creature(100,103,2,i,p.age,sad(p));center('‹ '+breeds[i]+' · '+p.name+' ›',119,15);
  center((gone?'Murió':stageName(p))+' · '+p.age+' días',142,13);
  center('↑ ↓ Elegir   OK Cambiar',178,13);return
 }
 text(breeds[i],8,43,13);text(gone?'Murió':stageName(p),8,60,12);
 text('Día '+p.age,191,43,13,'right');text(previewPets?'Prueba':'',191,60,11,'right');
 creature(100,109,2,i,p.age,sad(p));litter(p);
 const summary=gone?(p.hunger>=4&&p.dirt>=4?'Sin cuidados':p.hunger>=4?'Sin comer':'Sin limpieza'):
  petMessage||['Feliz','Triste','Muy triste','Crítico'][sad(p)];
 center(summary,122,14);
 if(!gone){
  text(p.fed?'Comió hoy':'Hambre '+p.hunger+'/4',7,143,12);
  text(p.clean?'Limpio hoy':'Desechos '+p.dirt+'/4',193,143,12,'right')
 }else center('4 días sin cuidados',143,12);
 const choices=gone?['Adoptar','Cambiar raza']:['Alimentar','Limpiar','Nombre','Cambiar raza'];
 box(7,158,186,25);center('‹    '+choices[idx%choices.length]+'    ›',171,14,true);
 center('↑ ↓ Elegir    OK Confirmar',192,11)
}
