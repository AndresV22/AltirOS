#pragma once
#include "Factory94.h"
void rescueView95(){
 using namespace manager092;
 title("Recuperación");
 if(!healthy()){mid("Índice dañado",55);mid("Escritura bloqueada",98,1);mid("Atrás para volver",155,1);return;}
 if(ui.field>=3){
  mid(ui.field==3?"Listo":"No completado",70);
  mid(ui.field==4?"Revisa Sistema > Archivos":safe95?"Modo seguro activo":"",107,1);
  mid("OK volver",165);return;
 }
 const char *name=ui.pos==Safe95?(safe95?"Salir del modo seguro":"Modo seguro"):repairNames95[ui.pos];
 if(ui.pos==Reset95){
  mid("Restablecer",37);mid("de fábrica",56);
  mid(ui.field==2?"Se perderán tus datos":ui.field?"Borra datos, WiFi y plugins":ALTIR_PREINSTALL?"Vuelven los 5 plugins de fábrica":"Sin plugins de fábrica",83,1);
 }else mid(name,42,glyphCount(name)>16?1:2);
 if(!ui.field){
  const char *detail[]={"Pausa temporal de plugins","Conserva los archivos","Instala solo los ausentes","Archivos sin referencia","Conserva WiFi y mascotas","Borra datos, WiFi y plugins"};
  if(ui.pos!=Reset95)mid(detail[ui.pos],78,1);
  mid(mirrorFailed95?"Sin copia del índice":safe95?"Modo seguro activo":recovered95?"Catálogo recuperado":"Modo normal",109,1);
  mid(String(int(ui.pos)+1)+" / 6",137);
  mid("^ v elegir   OK continuar",179,1);return;
 }
 if(ui.pos==Clean95)mid(String(ui.values[1])+" archivos sin referencia",77,1);
 else if(ui.pos!=Reset95)mid("Confirmar cambio",77,1);
 for(int j=0;j<2;j++){
  bool selected=ui.values[0]==j;
  if(selected)surface().fillRoundRect(5,99+34*j,190,31,5,fg);
  mid(!j?"Cancelar":ui.field==2?"Borrar mis datos":"Continuar",107+34*j,2,selected);
 }
 mid("OK elegir   Atrás cancelar",180,1);
}
