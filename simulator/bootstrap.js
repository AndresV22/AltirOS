if(document.getElementById("atelier")?.showModal){
 setupStudio();
 setupApps10();
}
applyLocale99();
if(document.documentElement&&typeof MutationObserver!=='undefined'){
 new MutationObserver(records=>{
  for(const record of records){
   if(record.type==='characterData')translate99(record.target);
   else for(const node of record.addedNodes)translate99(node)
  }
 }).observe(document.documentElement,{childList:true,characterData:true,subtree:true})
}
