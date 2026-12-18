const factory94=[['mascota',1,14576],['astro',4,15376],['18-sep',5,1312],['tarot',16,62448]];
let safe95=false,repairStage=0,repairChoice=0;
const factoryApps95=()=>factory94.map(([id,module,length])=>{
 const p=new Uint8Array(length);p[4]=3;p[5]=3;p[11]=2;
 return {id,module,p,disabled:true}
});
const plugins94=factoryApps95();
const hashes94=["9963efca9330ba1ca9e5c0f59b219f0d18a6a2b9545a046eb218a45db66c61b7", "acf241ef7af4f9217b30664a2d4dabc56a91091eb64f19ef29175afa804bb002", "24f6f3e2b8d16f364c6bf5d8abd5bb26450b8f4108418eca5cd2b1e4d4b64066", "18782c81307bb0a75e24de21fca129fba96c9c52a6ba348b89fa8e1020eecc3a", "d7788cca66ed9ee96ad6996006f620779a34b4a711cbafefeadc3508be984f69", "3a22899eeb3d330c2d3bd2cee322a0d0c0f1d0953e21f28483e590aac0ddd617", "f8195516bbc8866afc5827045c8f15056209cbf362a06ec9d18ecdfe88feb5e8", "10ae7d8919865e5d1cf4dd48fdd2a243d46faab8c91d1fec6af02b679aa56c27"];
const enabled94=()=>safe95?[]:plugins94.filter(a=>a.module&&!a.disabled).map(a=>a.module);
const available94=id=>![3,5,9,20].includes(id)||enabled94().includes(shortcuts.indexOf(id));
const face94=i=>!external093[i-14]?.disabled&&(i<14||external093[i-14]?.[5]!==4||plugins94.some(a=>a.p===external093[i-14]&&!a.disabled))&&(!safe95||i<14)&&i!==10&&i!==13&&available94(({4:5,8:5,9:9,6:3,12:20})[i]);
const used94=()=>packages94().reduce((sum,a)=>sum+Math.ceil((a.p.packageBytes||a.p.length)/256)*256+256,1024);
const free94=()=>Math.max(0,816*768-used94()-8192-48*(packages94().length+1));
function capacity94(){
 const kb=Math.floor(free94()/1024);
 $('meter95').value=Math.ceil(used94()/1024);
 $('space94').textContent='Simulación · '+packages94().length+' instalados · '+(safe95?0:packages94().filter(p=>p.on).length)+' activos · '+kb+' KiB disponibles para instalar.'+(kb<64?' Poco espacio. Elimina paquetes si necesitas más.':'')
}
// V3 uses the same component and resource table as the watch.
const groups98=[];
