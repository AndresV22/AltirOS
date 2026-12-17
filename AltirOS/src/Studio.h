#pragma once
static const char studioHtml[] PROGMEM=R"studio(<!doctype html><html lang="es"><meta charset="UTF-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>AltirOS · Diseño</title><a href="/">← Volver a conexión</a><section id="studio">
<style>#studio{font:15px system-ui;color:#163a31;background:#f4f7f3;padding:16px;border-radius:15px;margin:16px auto;max-width:480px}#studio select,#studio button{font:inherit;padding:10px;border:1px solid #afc4bd;border-radius:8px;width:100%;margin:4px 0 12px}#studio select{background:white;color:#163a31}#studio button{background:#12604f;color:white}#studio .duo{display:flex;gap:6px}#studio h3{margin:8px 0}#studio small{display:block;margin:6px 0 14px}</style>
<h2>Personalización</h2>
<label>Esfera integrada<select id="sf"></select></label>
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
<script>function studio08(initial,saveStyle){
 const el=id=>document.getElementById(id),val=id=>el(id).selectedIndex;
 const names=['Esferas','Mascota','Ajustes','Fecha','Astro','18 SEP','Batería','Pruebas','Sistema','Alarmas','Crono','Timer','Calendario','Actividad','Clima','WiFi','Tarot'];
 const defaults=[0,9,10,11,12,4,13,14,1,5,6,16,2,...Array(13).fill(0),0,22,0,1,8];
 const options=(id,labels)=>{el(id).innerHTML='';labels.forEach(a=>el(id).add(new Option(a)))};
 options('sf',['Minimal','Terminal','Analógica','Compañero','Cuenta regresiva','','Principal','Clásica','Resumen','Pixel','Lunar','Actividad','Tarot','Cumbre']);
 options('st',[..."El Loco", "El Mago", "La Papisa", "La Emperatriz", "El Emperador", "El Papa", "El Enamorado", "El Carro", "La Justicia", "El Ermitaño", "La Rueda", "La Fuerza", "El Colgado", "Arcano XIII", "La Templanza", "El Diablo", "La Torre", "La Estrella", "La Luna", "El Sol", "El Juicio", "El Mundo",'Carta diaria']);
 let a=initial||defaults.slice();
 const links=['su','sd','sa'];links.forEach(id=>options(id,names));
 function order(i){options('so',a.slice(0,13).map((id,j)=>(j+1)+'. '+names[id]));el('so').selectedIndex=i}
 function face(){a[26]=val('sf');for(const id of ['si','sb','sw'])el(id).disabled=a[26]===13;let k=a[26]===13?0:a[13+a[26]];el('si').selectedIndex=k%2;el('sb').selectedIndex=(k>>1)%2;el('sw').selectedIndex=k>>2}
 function fill(){if(a[26]===5)a[26]=0;if(el('sf').options)el('sf').options[5].disabled=el('sf').options[5].hidden=true;el('sf').selectedIndex=a[26];face();el('st').selectedIndex=a[27];links.forEach((id,j)=>el(id).selectedIndex=a[j+28]);order(0)}
 fill();el('sf').onchange=face;
 for(const id of ['si','sb','sw'])el(id).onchange=()=>a[13+a[26]]=val('si')+2*val('sb')+4*val('sw');
 function move(d){let i=val('so'),j=i+d;if(i<0||j<0||j>12)return;[a[i],a[j]]=[a[j],a[i]];order(j)}
 el('before08').onclick=()=>move(-1);el('after08').onclick=()=>move(1);
 el('reset08').onclick=()=>{a=defaults.slice();fill();el('msg08').textContent='Pulsa Guardar para confirmar.'};
 el('store08').onclick=()=>{a[27]=val('st');links.forEach((id,j)=>a[28+j]=val(id));saveStyle(a.slice())}
}

window.addEventListener('pageshow',()=>fetch('/datos',{cache:'no-store'}).then(async r=>{
 const s=await r.text();if(!r.ok||!(/^[A-W]{31}$/).test(s))throw Error();return s
}).then(s=>studio08([...s].map(c=>c.charCodeAt(0)-65),async a=>{
 let out=document.getElementById('msg08');out.textContent='Enviando…';
 try{let r=await fetch('/guardar',{method:'POST',body:'design='+String.fromCharCode(...a.map(x=>65+x))});out.textContent=await r.text()}catch{out.textContent='Revisa la conexión y vuelve a intentar.'}
})).catch(()=>document.getElementById('msg08').textContent='Vuelve a abrir el panel.'))</script></html>)studio";
