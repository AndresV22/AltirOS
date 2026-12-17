#pragma once
// Una pulsación corta confirma. La opción inicial siempre es Cancelar.
enum Repair95 { Safe95, Disable95, Restore95, Clean95, Defaults95, Reset95, Total95 };
const char *repairNames95[]={"Modo seguro","Desactivar todo","Recuperar cinco","Limpiar restos","Ajustes iniciales","Restablecer de fábrica"};
bool restart95=false;
void enterRescue95(){
 ui.go(Rescue95);ui.field=0;ui.values[0]=0;
}
void repairKey95(Key k,int step){
 using namespace manager092;
 if(k==Back||ui.field>=3){
  if(k!=Accept&&k!=Back)return;
  if(!ui.field)ui.go(Info,4);
  ui.field=0;return;
 }
 if(!healthy())return;
 if(step){
  if(ui.field)ui.values[0]^=1;
  else ui.pos=cycle(ui.pos,step,Total95);
  return;
 }
 if(k!=Accept)return;
 if(!ui.field){
  if(ui.pos==Clean95){
   ui.values[1]=orphans95(false);
   if(ui.values[1]<0){ui.field=4;return;}
  }
  ui.field=1;ui.values[0]=0;return;
 }
 if(!ui.values[0]){ui.field=0;return;}
 if(ui.pos==Reset95&&ui.field==1){ui.field=2;ui.values[0]=0;return;}
 bool ok=healthy();
 if(ok)switch(ui.pos){
  case Safe95:safe95=!safe95;normalize94();break;
  case Disable95:
   ok=retire95(false);
   if(ok){if(owner94(dataOS.face)){dataOS.face=0;dirty=true;}normalize94();}
   break;
  case Restore95:provision(true);ok=factoryReady95();break;
  case Clean95:ok=orphans95(true)>=0;break;
  case Defaults95:{
   if(!disable()){ok=false;break;}
   cfg=Config03{false,0,2,{0,0,8}};style08.reset();
   dataOS.dark=false;dataOS.face=0;
   Daily05 d;d.init();daily.hidden=d.hidden;daily.stride=d.stride;daily.low=d.low;
   daily.goal=d.goal;daily.weight=d.weight;
   dirty=cfgDirty=save05=styleChanged=true;break;}
  case Reset95:ok=reset95();restart95=ok;break;
 }
 ui.field=ok?3:4;
}
