function refresh(reason){
 advancePets(now);
 if(pending){pref=pending;pending=null;$('saved').textContent='Cambios aplicados en el simulador.'}
 minute=Math.floor(now/60000);count++;event091=/Cambio de minuto|Refresco completo/.test(reason)?2:/Inicio|Plugin local|2 min/.test(reason)?1:4;draw(new Date(now));log.unshift(stamp(new Date(now))+'  '+reason+' · '+page);log.length=Math.min(5,log.length);
 $('title').textContent=page==='Reloj'?'Reloj · '+faces[pref.face]:page;$('count').textContent=count+' refresco'+(count===1?'':'s');$('reason').textContent=reason;$('log').textContent=log.join('\n')
}
