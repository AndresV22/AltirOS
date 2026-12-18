#pragma once
#include "Manager092.h"
#include "Storage09.h"
static const char page092[]=R"web(<!doctype html><html lang=es><meta charset=utf-8><meta name=viewport content="width=device-width, initial-scale=1"><title>AltirOS · Plugins</title>
<style>body{background:#eef3ef;color:#12352e;font:16px system-ui;margin:24px auto;max-width:480px;padding:0 16px}section,article{padding:16px;margin:12px 0;background:white;border-radius:16px}button,input{font:inherit;max-width:100%;margin:6px 4px 0 0}button{padding:10px;border:0;border-radius:9px;color:#075748;background:#deeee8}button:first-of-type{background:#116451;color:white}a{color:#116451}small{display:block;margin:6px 0}#msg{font-weight:bold}</style>
<a href="/">‹ Conexión</a><h1>Plugins</h1><progress id="meter95" style="width:100%;accent-color:#126b58" aria-label="Espacio ocupado"></progress><small id="stats95"></small><p id="space"></p>
<section><b>Instalar o actualizar</b><p>Elige un archivo .altiro de hasta 8 KiB o un paquete V3 o módulo oficial de hasta 65.535 bytes. Para actualizar, usa el mismo identificador y una versión superior.</p><input type=file id=file accept=".altiro"><button id=send>Revisar paquete</button></section>
<p role=status id=msg></p><div id=list></div><p>Espera la confirmación y cierra la red con Atrás. Puedes activar varias esferas y elegir una en Menú → Esferas.</p>
<script>
const el=id=>document.getElementById(id);let busy=false,room=null,installed=new Map();
// Check locally before transfer. The firmware validates the package again.
function preview98(b,id){
 const v=b[4],kind=b[5],official=kind===3&&(v===2||v===3);
 if(b.slice(0,4).join()!=='65,76,84,82'||!(official||v===1&&[1,2,4].includes(kind)||v===3&&kind===4))
  return 'Formato desconocido. Selecciona un archivo .altiro compatible.';
 if(b[8]||b[9]>9||b[9]===9&&b[10]>10)return 'Este paquete requiere una versión posterior de AltirOS.';
 if(!official){
  let sum=-1;
  for(let i=0;i<b.length-4;i++){
   sum^=b[i];
   for(let j=0;j<8;j++)sum=(sum>>>1)^((sum&1)?0xedb88320:0)
  }
  if(new DataView(b.buffer,b.byteOffset).getUint32(b.length-4,true)!==(~sum>>>0))
   return 'Archivo dañado. Vuelve a descargarlo o expórtalo de nuevo.';
 }
 const old=installed.get(id);
 if(old){
  const parts=old.split('.').map(Number);
  const diff=[0,1,2].map(k=>b[11+k]-parts[k]).find(n=>n);
  if(!diff||diff<0)return id+' '+old+' ya está instalado. Usa una versión superior o cambia el identificador para guardar otra copia.'
 }
 return ''
}
async function run(body){
 if(busy)return;busy=true;el('msg').textContent=body?.length>=44?'Enviando y verificando el paquete…':'Espera un momento…';
 try{
 if(body){let res=await fetch('/plugins',{method:'POST',headers:{'Content-Type':'application/octet-stream'},body});let t=await res.text();if(t!=='OK')throw Error(t)}
 let r=await fetch('/catalogo');let c=await r.json();
 const meter=document.getElementById('meter95'),stats=document.getElementById('stats95');
 meter.max=c.total||1;meter.value=c.used;meter.hidden=!c.ready;
 stats.textContent=c.ready?(c.safe?'Modo seguro · Plugins en pausa · ':'')+c.items.length+' instalados · '+(c.safe?0:c.items.filter(v=>v[4]).length)+' activos · '+Math.max(0,c.total-c.used-Math.floor(c.available/1024))+' KiB de reserva':'';
 room=c.ready?c.available:0;el('space').textContent=c.ready?'En uso '+c.used+' / '+c.total+' KiB · Disponible para instalar '+Math.floor(room/1024)+' KiB'+(room<65536?' · Poco espacio. Elimina paquetes antes de instalar uno que supere el margen.':''):'Antes de instalar, verifica Ajustes → Sistema → Archivos en el reloj.';
 installed=new Map(c.items.map(row=>[row[1],row[2]]));
 el('list').replaceChildren();
 for(let [i,id,v,n,on,inv,app,step,module,combined,apps,faces98,val,current] of c.items){
 let card=document.createElement('article');card.textContent=(module?'App con esferas · ':apps===0&&faces98===1?'Esfera · ':apps>=0?apps+' apps · '+faces98+' esferas · ':combined?'App + esfera · ':app?'App · ':'Esfera · ')+id+' · '+v+(on?(c.safe?' · Pausada':' · Activa'):' · Inactiva');
 let info=document.createElement('small');info.textContent=n+' bytes · '+(inv?'Invertida':'Normal')+(current?' · En uso':'');card.append(info);
 if(val>=0&&apps>0){
  let input=document.createElement('input'),save=document.createElement('button');
  input.type='number';input.min=0;input.max=63;input.required=true;input.value=val;
  save.textContent='Guardar valor';save.onclick=()=>{if(input.reportValidity())run(new TextEncoder().encode('P'+i+':'+id+'@'+v+'='+String(input.valueAsNumber).padStart(2,'0')))};
  card.append('Contador compartido (0–63) ',input,save)
 }
 for(let [op,name] of [[on?'D':'A',on?'Desactivar':'Activar'],...(module?[]:[['I','Invertir tono']]),...(step?[['S','Paso '+step+' · cambiar']]:[]),['X','Eliminar']]){
 let b=document.createElement('button');b.textContent=name;b.onclick=()=>{if(op!=='X'||confirm('¿Eliminar '+id+' del reloj?'))run(new TextEncoder().encode(op+i+':'+id+'@'+v))};card.append(b)}
 el('list').append(card)}
 el('msg').textContent=body?'Cambios guardados.':c.items.length?'':'Aún no hay extensiones.';
 }catch(e){el('msg').textContent=e instanceof TypeError?'Se perdió la conexión. Vuelve a abrir Plugins y verifica el catálogo.':e.message}finally{busy=false}
}
el('send').onclick=async()=>{
 let f=el('file').files[0];if(!f||f.size<44||f.size>65535){el('msg').textContent='Selecciona un paquete de 44 a 65535 bytes.';return}
 if(busy||room===null)return;
 if(f.size>room){el('msg').textContent='Espacio insuficiente. Faltan '+Math.ceil((f.size-room)/1024)+' KiB. Elimina un paquete y vuelve a intentar.';return}
 let b;
 try{b=new Uint8Array(await f.arrayBuffer())}catch{el('msg').textContent='No se pudo leer el archivo. Selecciónalo otra vez.';return}
 if(f!==el('file').files[0]||busy)return;
 let id=String.fromCharCode(...b.slice(16,32)).split('\0')[0];
 if(b[4]===1&&f.size>8192){el('msg').textContent='El formato 1 admite hasta 8 KiB.';return}
 const warning=preview98(b,id);
 if(warning){el('msg').textContent=warning;return}
 let perms=['reloj','batería','actividad',b[5]===4||b[4]===1?'clima guardado':'ubicación'].filter((x,i)=>b[6]&(1<<i));
 const faces=['Minimal','Terminal','Analógica','Mascota','18 SEP','','Principal','Clásica','Resumen','Pixel','Lunar','Actividad','Tarot','Cumbre'];
 const exports=b[5]===3?'\nEsferas: '+[...b.slice(34,34+Math.min(b[33],2))].map(i=>faces[i]).join(', '):'';
 if(confirm((installed.has(id)?'¿Actualizar desde '+installed.get(id)+' a ':'¿Instalar ')+(b[4]===3&&b[5]===4?b[14]+' apps y '+b[15]+' esferas de ':b[5]===4?'app + esfera ':b[5]===3?'app con esferas ':b[5]===2?'app ':'esfera ')+id+' '+b.slice(11,14).join('.')+'?\n'+f.size+' bytes · AltirOS mínimo '+b.slice(8,11).join('.')+'\nDatos solicitados: '+perms.join(', ')+exports))run(b)
};run()
</script></html>)web";
// Stream the catalog in chunks to bound temporary memory use.
static esp_err_t catalog092(httpd_req_t*r){
 fs09::inspect(false);auto f=fs09::report;
 String s="{\"safe\":"+String(int(manager092::safe95))+",\"ready\":"+String(int(f.status==fs09::Verified&&manager092::healthy()))+",\"used\":"+String((f.used+1023)/1024)+",\"total\":"+String(f.total/1024)+",\"free\":"+String(f.budget/1024)+",\"available\":"+String(manager092::available(f.budget))+",\"items\":[";
 httpd_resp_set_type(r,"application/json");
 httpd_resp_set_hdr(r,"Cache-Control","no-store");
 auto &c=manager092::catalog;bool first=true;
 for(int i=0;i<c.length;i++){
  if(s.length()>1024){
   if(httpd_resp_send_chunk(r,s.c_str(),s.length())!=ESP_OK)return ESP_FAIL;
   s="";
  }
  auto &v=c.slots[i];if(!v.size)continue;
  if(!first)s+=",";first=false;
  s+="["+String(i)+",\""+v.id+"\",\""+String(int(v.version[0]))+"."+String(int(v.version[1]))+"."+String(int(v.version[2]))+"\","+String(v.size)+","+String(int(v.enabled()))+","+String(int(v.inverted()))+","+String(int(v.app()))+","+String(v.counter()?v.step():0)+","+String(v.module())+","+String(int(v.combined()))+","+String(v.multi()?v.apps():-1)+","+String(v.faces())+","+String(v.multi()?v.options>>2:-1)+","+String(int(c.active==i+1))+"]";
 }
 s+="]}";
 if(httpd_resp_send_chunk(r,s.c_str(),s.length())!=ESP_OK)return ESP_FAIL;
 return httpd_resp_send_chunk(r,nullptr,0);
}
// Forward only complete packages and commands to the manager.
static esp_err_t upload092(httpd_req_t*r){
 char type[48]={};
 if(!localWrite98(r)||
 httpd_req_get_hdr_value_str(r,"Content-Type",type,sizeof(type))!=ESP_OK||strcmp(type,"application/octet-stream"))
 return reply06(r,"403 Forbidden",plain06,"Usa http://192.168.4.1/plugins");
 size_t n=r->content_len;
 if(!n||n>65535)return reply06(r,"400 Bad Request",plain06,"Tamaño inválido.");
 auto b=(uint8_t*)malloc(n);if(!b)return reply06(r,"503 Unavailable",plain06,"Sin RAM.");
 size_t pos=0;uint32_t start=millis();
 while(pos<n&&millis()-start<30000){
  int got=httpd_req_recv(r,(char*)b+pos,n-pos);
  if(got<=0)break;pos+=got;
 }
 auto msg=pos==n?manager092::webCommand95(b,n):"Carga incompleta.";
 free(b);return reply06(r,strcmp(msg,"OK")?"400 Bad Request":"200 OK",plain06,msg);
}
