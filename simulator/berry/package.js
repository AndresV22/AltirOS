const appBytes=s=>Array.from(s,c=>c.charCodeAt(0));
function appSource10(p){return String.fromCharCode(...p.slice(40,-5))}
function sign10(bytes){
 let crc=-1;
 for(const byte of bytes){
  crc^=byte;
  for(let j=0;j<8;j++)crc=(crc>>>1)^((crc&1)?0xedb88320:0)
 }
 return Uint8Array.from([...bytes,...[0,8,16,24].map(shift=>~crc>>>shift)])
}
function buildApp10(source,id,version,initial,parts=[],appId=id,icon=[],settings={}){
 const validId=s=>/^[a-z][a-z0-9-]{0,14}$/.test(s);
 if(!validId(id)||!validId(appId))throw Error(appLanguage('Enter a lowercase ID (1–15 characters).','Escribe un ID en minúsculas (1–15 caracteres).'));
 const v=version.split('.').map(Number);
 if(!/^\d+\.\d+\.\d+$/.test(version)||!v.some(Boolean)||v.some(x=>x>255))throw Error(appLanguage('Check version','Revisa la versión'));
 const {permissions}=program10(source,0,initial,new Date(now),15,settings);
 function header(format,kind,mask,count,mode,name){
  const h=new Uint8Array(32);h.set([65,76,84,82,format,kind,mask,15,0,9,10,...v,count,mode,...appBytes(name)]);return h
 }
 const app=sign10([...header(1,2,permissions,1,1,appId),37,1,settings.goal||0,Number(!!settings.daily),1,0,0,0,...appBytes(source),0]);
 const table=[],assets=[],start=39+parts.length*6;
 for(const item of [app,...parts]){
  const offset=start+assets.length;
  assets.push(...item);
  const pos=item===app&&icon.length?start+assets.length:0;
  if(pos)assets.push(...icon);
  table.push(offset&255,offset>>8,item.length&255,item.length>>8,pos&255,pos>>8)
 }
 const mask=parts.reduce((m,p)=>m|p[6],permissions);
 const bytes=sign10([...header(3,4,mask,1,parts.length,id),initial,...table,...assets]);
 if(!unpack98(bytes))throw Error(appLanguage('Check component IDs and package size','Revisa los ID y el tamaño del paquete'));
 return bytes
}
