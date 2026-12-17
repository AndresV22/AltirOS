#include "StorageView09.h"
#pragma once
void auditView081(){
 if(ui.pos==5){filesView09();return;}
 if(ui.pos==4){
  title("Recuperación");
  mid(manager092::safe95?"Modo seguro":"Modo normal",55);
  mid(!manager092::healthy()?"Índice dañado":manager092::recovered95?"Catálogo recuperado":"Plugins y ajustes",98,1);
  mid("OK abrir",142);mid("5/6   ^ v páginas   Atrás",184,1);return;
 }
 if(ui.pos==1){
  title("RAM libre");
  mid("Mínimos desde el arranque",38,1);
  const char* rows[]={"Portal","HTTPS","Dibujo"};
  for(int i=0;i<3;i++){
   label(rows[i],9,60+i*30);
   uint32_t n=audit081.low[i];
   label(n?String(int(n/1024))+" KiB":String("--"),104,60+i*30);
  }
  mid("-- sin medición",155,1);mid("2/6   ^ v páginas   OK salir",184,1);
 }else if(ui.pos==2){
  title("Flash");
  int used=ESP.getSketchSize();
  mid("Programa / Huge APP",39,1);
  mid(String((used+1023)/1024)+" / 3072 KiB",58);
  mid("Margen para firmware",91,1);
  mid(String((3145728-used)/1024)+" KiB",109,3);
  mid("SPIFFS asignado: 896 KiB",153,1);
  mid("3/6   ^ v páginas   OK salir",184,1);
 }else{
  auto &r=audit081.run;
  title("Autonomía");
  if(!r.phase){
   mid("Prueba manual",47);
   mid("Desconecta el USB y usa",82,1);
   mid("el reloj sin cargarlo.",99,1);
  }else{
   mid(r.phase==1?"En curso":"Finalizada",34);
   mid(String(int(r.minutes/60))+" h "+two(r.minutes%60)+" min",58);
   mid(String(int(r.firstPct))+"% > "+String(int(r.lastPct))+"%",85);
   mid(String(int(r.initial))+" > "+String(int(r.last))+" mV",111,1);
   mid(r.rise?"Posible recarga":"Duración observada",130,1);
  }
  mid(mv05<=2500||mv05>=4600?"Sin lectura":r.phase==1?"OK terminar":r.phase?"OK nueva prueba":"OK iniciar",151);
  mid("4/6   ^ v páginas   Atrás",184,1);
 }
}
