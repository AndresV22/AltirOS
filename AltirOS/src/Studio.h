#pragma once
static const char studioHtml[] PROGMEM=R"studio(<!doctype html><html lang="es"><meta charset="UTF-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>AltirOS · Diseño</title><a href="/">← Volver a conexión</a><section id="studio">
<style>#studio{font:15px system-ui;color:#163a31;background:#f4f7f3;padding:16px;border-radius:15px;margin:16px auto;max-width:480px}#studio select,#studio button{font:inherit;padding:10px;border:1px solid #afc4bd;border-radius:8px;width:100%;margin:4px 0 12px}#studio select{background:white;color:#163a31}#studio button{background:#12604f;color:white}#studio .duo{display:flex;gap:6px}#studio h3{margin:8px 0}#studio small{display:block;margin:6px 0 14px}</style>
<h2>Personalización</h2><progress id="meter95" style="width:100%;accent-color:#126b58" aria-label="Espacio ocupado"></progress><small id="stats95"></small><p id="space94" role="status">Consultando memoria…</p><a href="/plugins">Gestionar plugins</a>
<label>Esfera disponible<select id="sf"></select></label>
<small>Elige una esfera para editar su diseño. Cada una conserva sus ajustes. Las esferas externas se gestionan en Plugins.</small>
<label>Contraste<select id="si"><option>Original</option><option>Invertido</option></select></label>
<label>Tipografía digital<select id="sb"><option>Normal</option><option>Negrita</option></select></label>
<label>Franja inferior<select id="sw"><option>Sin franja</option><option>Batería</option><option>Pasos</option><option>Clima guardado</option><option>Iluminación lunar</option></select></label>
<h3>Tarot</h3><select id="st"></select>
<h3>Atajos desde la esfera</h3>
<label>Arriba<select id="su"></select></label><label>Abajo<select id="sd"></select></label><label>Atrás<select id="sa"></select></label>
<h3>Orden del menú</h3><select id="so" size="4"></select>
<div class="duo"><button id="before08">↑ Subir</button><button id="after08">↓ Bajar</button></div>
<small>Los cambios de orden respetan las aplicaciones ocultas.</small>
<button id="store08">Guardar personalización</button>
<button id="reset08" style="background:white;color:#16483e">Restablecer diseño y atajos</button>
<div role="status" id="msg08"></div></section>
<script>function studio08(initial,saveStyle,enabled){
 const available=id=>![1,4,5,16].includes(id)||enabled.includes(id);
 const owner={3:1,4:5,9:1,10:4,12:16};
 const allowed=i=>i!==5&&i!==13&&available(owner[i]);
 function hide(id,i,off){let o=el(id).options?.[i];if(o)o.hidden=o.disabled=off}
 const el=id=>document.getElementById(id),val=id=>el(id).selectedIndex;
 const names=['Esferas','Mascota','Ajustes','Fecha','Astro','18 SEP','Batería','Pruebas','Sistema','Alarmas','Crono','Timer','Calendario','Actividad','Clima','WiFi','Tarot'];
 const defaults=[0,9,10,11,12,4,13,14,1,5,6,16,2,...Array(13).fill(0),0,22,0,1,8];
 const options=(id,labels)=>{el(id).innerHTML='';labels.forEach(a=>el(id).add(new Option(a)))};
 options('sf',['Minimal','Terminal','Analógica','Mascota','18 SEP','','Principal','Clásica','Resumen','Pixel','Lunar','Actividad','Tarot','Cumbre']);
 options('st',["El Loco", "El Mago", "La Papisa", "La Emperatriz", "El Emperador", "El Papa", "El Enamorado", "El Carro", "La Justicia", "El Ermitaño", "La Rueda", "La Fuerza", "El Colgado", "Arcano XIII", "La Templanza", "El Diablo", "La Torre", "La Estrella", "La Luna", "El Sol", "El Juicio", "El Mundo",'Carta diaria']);
 let a=initial||defaults.slice();
 const links=['su','sd','sa'];links.forEach(id=>options(id,names));
 const rows=()=>a.slice(0,13).map((id,i)=>available(id)?i:-1).filter(i=>i>=0);
 function order(i){options('so',rows().map((id,j)=>(j+1)+'. '+names[a[id]]));el('so').selectedIndex=i}
 for(let i=0;i<14;i++)hide('sf',i,!allowed(i));
 for(let id of links)names.forEach((_,i)=>hide(id,i,!available(i)));
 el('st').hidden=!available(16);if(el('st').previousElementSibling)el('st').previousElementSibling.hidden=!available(16);
 function face(){a[26]=val('sf');for(const id of ['si','sb','sw'])el(id).disabled=a[26]===13;let k=a[26]===13?0:a[13+a[26]];el('si').selectedIndex=k%2;el('sb').selectedIndex=(k>>1)%2;el('sw').selectedIndex=k>>2}
 function fill(){if(!allowed(a[26]))a[26]=0;for(let i=28;i<31;i++)if(!available(a[i]))a[i]=0;if(el('sf').options)el('sf').options[5].disabled=el('sf').options[5].hidden=true;el('sf').selectedIndex=a[26];face();el('st').selectedIndex=a[27];links.forEach((id,j)=>el(id).selectedIndex=a[j+28]);order(0)}
 fill();el('sf').onchange=face;
 for(const id of ['si','sb','sw'])el(id).onchange=()=>a[13+a[26]]=val('si')+2*val('sb')+4*val('sw');
 function move(d){let i=val('so'),j=i+d;let r=rows();if(i<0||j<0||j>=r.length)return;[a[r[i]],a[r[j]]]=[a[r[j]],a[r[i]]];order(j)}
 el('before08').onclick=()=>move(-1);el('after08').onclick=()=>move(1);
 el('reset08').onclick=()=>{a=defaults.slice();fill();el('msg08').textContent='Pulsa Guardar para confirmar.'};
 el('store08').onclick=()=>{a[27]=val('st');links.forEach((id,j)=>a[28+j]=val(id));saveStyle(a.slice())}
}

window.addEventListener('pageshow',()=>fetch('/datos',{cache:'no-store'}).then(async r=>{
 const s=await r.text();if(!r.ok||!(/^[A-W]{31}$/).test(s))throw Error();return s
}).then(async s=>{
 const c=await (await fetch('/catalogo',{cache:'no-store'})).json();
 const meter=document.getElementById('meter95'),stats=document.getElementById('stats95');
 meter.max=c.total||1;meter.value=c.used;meter.hidden=!c.ready;
 stats.textContent=c.ready?(c.safe?'Modo seguro · Plugins en pausa · ':'')+c.items.length+' instalados · '+(c.safe?0:c.items.filter(v=>v[4]).length)+' activos · '+Math.max(0,c.total-c.used-Math.floor(c.available/1024))+' KiB de reserva':'';
 let out=document.getElementById('space94'),kb=Math.floor(c.available/1024);
 out.textContent=!c.ready?'Comprueba Archivos en Ajustes → Sistema.':c.used+' / '+c.total+' KiB en uso · '+kb+' KiB para instalar.'+(kb<64?' Poco espacio. Elimina paquetes si el próximo archivo supera el espacio disponible.':'');
 if(kb<64||!c.ready)out.style.color='#9a350c';
 studio08([...s].map(c=>c.charCodeAt(0)-65),async a=>{
 let out=document.getElementById('msg08');out.textContent='Enviando…';
 try{let r=await fetch('/guardar',{method:'POST',body:'design='+String.fromCharCode(...a.map(x=>65+x))});out.textContent=await r.text()}catch{out.textContent='Revisa la conexión y vuelve a intentar.'}
},c.items.filter(v=>v[4]).map(v=>v[8]))}).catch(()=>document.getElementById('msg08').textContent='Vuelve a abrir el panel.'))</script></html>)studio";
