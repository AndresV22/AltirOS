#pragma once
// Monochrome Watchy views. Coordinates in physical display pixels.
// UTF-8 Spanish labels use one cell per glyph in the built-in GFX font.
int glyphCount(const String &s){
 int n=0;
 for(unsigned i=0;i<s.length();i++)if((uint8_t(s[i])&0xc0)!=0x80)++n;
 return n;
}
bool bold08=false;
void rawLabel99(String s,int x,int y,int size=2,bool inv=false){
 auto &g=surface();
 const uint16_t color=inv?bg:fg;
 g.setTextSize(size);g.setTextColor(color);g.setCursor(x,y);
 if(!strchr(s.c_str(),0xc3)&&!strchr(s.c_str(),0xc2)){
  g.print(s);if(bold08&&size>=2){g.setCursor(x+1,y);g.print(s);}return;
 }
 for(unsigned i=0;i<s.length();i++,x+=6*size){
  uint8_t ch=s[i];
  if(ch==0xc2&&i+1<s.length()&&uint8_t(s[i+1])==0xbf){ch=168;i++;}
  if(ch==0xc3&&i+1<s.length()){
   switch(uint8_t(s[++i])){
    // CP437 codes below 176 are identical in both GFX font modes.
    case 0xa1:ch=160;break;case 0xa9:ch=130;break;case 0xad:ch=161;break;
    case 0xb3:ch=162;break;case 0xba:ch=163;break;case 0xbc:ch=129;break;
    case 0xb1:case 0x91:{
     const uint8_t rows[]={13,18,0,22,25,17,17};
     if(uint8_t(s[i])==0x91){g.print("N");}
     for(int r=0;r<7;r++)for(int c=0;c<5;c++)
      if((rows[r]&(16>>c))&&(uint8_t(s[i])==0xb1||r<2))
       g.fillRect(x+c*size,y+(r-(uint8_t(s[i])==0x91?3:0))*size,size,size,color);
     g.setCursor(x+6*size,y);continue;}
    default:{
     const char* vowels="AEIOU";
     const uint8_t codes[]={0x81,0x89,0x8d,0x93,0x9a};
     ch='?';
     for(int j=0;j<5;j++)if(uint8_t(s[i])==codes[j]){
      ch=vowels[j];
      g.fillRect(x+3*size,y-3*size,size,size,color);
      g.fillRect(x+2*size,y-2*size,size,size,color);
     }
    }
   }
  }
  g.print(String(char(ch)));
 }
}
void label(String s,int x,int y,int size=2,bool inv=false){
 rawLabel99(tr99(s),x,y,size,inv);
}
void mid(String s,int y,int size=2,bool inv=false){
 s=tr99(s);
 int cells=glyphCount(s);
 if(!language99&&cells*6*size>202&&size>1)size=max(1,200/(6*cells));
 rawLabel99(s,100-cells*3*size,y,size,inv);
}
String two(int n);
String shortDate99(int day,int month){
 return two(locale99().monthFirst?month:day)+"/"+two(locale99().monthFirst?day:month);
}
String monthDay99(){
 return !locale99().monthFirst?two(stamp.Day)+" "+months[stamp.Month-1]:String(months[stamp.Month-1])+" "+two(stamp.Day);
}
String two(int n){return (n<10?"0":"")+String(n);}
void title(String s){mid(s,6);surface().drawFastHLine(8,26,184,fg);}
int batteryPercent(){return pct05;}
#include "ExtraFaces.h"
#include "DailyViews.h"
void handAt(float units,int length,int width){
 float a=units*2*PI;
 float u=sin(a),v=-cos(a);
 for(int border=1;border>=0;--border){
  int w=width+border;
  for(int i=-6;i<=length+border;i++)
   surface().fillCircle(round(100+u*i),round(98+v*i),w,border?bg:fg);
 }
}
#include "Run94.h"
#include "PluginView091.h"
#include "Manager092.h"
void faceContent(){

 if(!clockOK){mid("Revisar RTC",65);mid("Ajustes > Fecha",116);return;}
 String time=two(shownHour())+":"+two(stamp.Minute);
 String dateText=String(days[stamp.Wday-1])+" "+monthDay99()+" "+String(tmYearToCalendar(stamp.Year));
 if(int id=owner94(dataOS.face)){drawPacket94(id,dataOS.face);return;}
 switch(dataOS.face){
 case 0:
  mid(time,70,6);mid(dateText,140);
  surface().drawFastHLine(78,126,44,fg);
  for(int i=0;i<12;i++)surface().fillCircle(45+10*i,37,i==stamp.Hour%12?3:1,fg);
  status05(178);break;
 case 11:activity05(true);break;
 case 1:
  surface().drawBitmap(10,9,commandLine,180,18,fg);
  mid(time,44,5);mid(dateText,99);
  for(int x=10;x<190;x+=8)surface().drawFastHLine(x,124,4,fg);
  {String b=String(batteryPercent())+"%";label("batería",10,139);label(b,190-b.length()*12,139);}
  surface().drawBitmap(10,171,promptLine,81,18,fg);surface().fillRect(100,173,9,14,fg);break;
 case 2:{
  surface().drawCircle(100,98,96,fg);
  surface().drawCircle(100,98,93,fg);
  for(int i=0;i<12;i++){
   float t=i*PI/6;
   for(int r=79;r<89;r++)surface().fillCircle(100+r*sin(t),98-r*cos(t),1,fg);
  }
  for(int x:{51,149})for(int i=0;i<24;i++)surface().drawPixel(x+22*sin(i*PI/12),98+22*cos(i*PI/12),fg);
  for(int i=0;i<60;i++){float a=i*PI/30;surface().fillCircle(100+89*sin(a),98-89*cos(a),i%5?1:3,fg);}
  mid("12",23);mid(monthDay99(),151);
  surface().drawCircle(51,98,26,fg);surface().drawCircle(149,98,26,fg);
  String bat=String(batteryPercent())+"%";int size=bat.length()==4?1:2;
  label(bat,51-3*size*bat.length(),size==1?95:91,size);label(days[stamp.Wday-1],131,91);
  handAt((stamp.Hour%12+stamp.Minute/60.0f)/12,52,2);handAt(stamp.Minute/60.0f,81,1);
  surface().fillCircle(100,98,5,fg);surface().fillCircle(100,98,2,bg);break;}
 default:extraView(time,dateText);break;
 }
}
void plain08(){
 faceContent();
 if(clockOK&&cfg.h12&&dataOS.face!=11){
  int x=174,y=3;
  if(int id=owner94(dataOS.face)){drawPacket94(id,dataOS.face);return;}
 switch(dataOS.face){
   case 12:y=10;x=166;break;case 0:y=48;break;case 1:y=44;x=181;break;
   case 2:x=94;y=54;break;case 3:y=34;break;case 4:y=21;break;
   case 6:y=40;break;case 7:y=53;x=159;break;
   case 8:y=73;break;case 9:y=90;x=178;break;case 10:y=128;break;
  }
  label(suffix12(),x,y,1);
 }
}
void homeView(GFXcanvas1 *reuse=nullptr){
 int look=style08.look[dataOS.face],slot=look/4;
 bold08=look&2;
 if(!slot||!clockOK){plain08();bold08=false;return;}
 if(!reuse){
  GFXcanvas1 page(200,200);
  if(page.getBuffer()){homeView(&page);return;}
  plain08();bold08=false;return;
 }
 auto &page=*reuse;
 auto old=target03;target03=&page;page.fillScreen(bg);page.setTextWrap(false);
 plain08();target03=old;bold08=false;
 for(int y=0;y<182;y++)for(int x=0;x<200;x++)
  surface().drawPixel(x,y,page.getPixel(x,y*200/182)?GxEPD_WHITE:GxEPD_BLACK);
 surface().fillRect(0,182,200,18,fg);
 String line;
 if(slot==1)line=String("Batería  ")+String(batteryPercent())+"%";
 if(slot==2){int n=daily.count(today05);line=n<0?String("Sin pasos"):String("Pasos  ")+String(n);}
 if(slot==3)line=net06.weather.updated?String(net06.place.city)+"  "+String(int(net06.weather.temp))+" C":String("Sin clima - sincroniza");
 if(slot==4)line=String("Luna  ")+String(int(round(50*(1-light07((double(makeTime(stamp))-zone07())/86400-10957.5)))))+"%";
 mid(line,187,1,true);
}

#include "Interface.h"
#include "TimeViews.h"
#include "OnlineViews.h"

#include "RescueView95.h"
void paint(){
 Scope081 drawing(ui.page==PortalPage?-1:2);
 bool dark=!(ui.page==PortalPage&&ui.pos)&&(dataOS.dark^(ui.page==Home&&!manager092::catalog.active&&((dataOS.face==1)^bool(dataOS.face<13&&(style08.look[dataOS.face]&1)))));
 fg=dark?GxEPD_WHITE:GxEPD_BLACK;bg=dark?GxEPD_BLACK:GxEPD_WHITE;
 surface().setTextWrap(false);surface().fillScreen(bg);
 if(int owner=pageOwner94(ui.page))drawPacket94(owner);
 else if(const auto *mod=module09(ui.page))mod->draw();
 else switch(ui.page){
 case SyncWait:case SyncResult:case ClockSeconds:syncView062();break;
 case PortalPage:wifiView06();break;
 case NoticePage:notice04();break;

 case Rescue95:rescueView95();break;
 case Home:{
  if(manager092::safe95){
   mid("MODO SEGURO",27);
   mid(clockOK?two(shownHour())+":"+two(stamp.Minute):String("--:--"),74,5);
   mid("Plugins en pausa",137);
   mid("Ajustes > Sistema > Recuperar",173,1);break;
  }
  int id=int(manager092::catalog.active)-1;
  if(id<0||id>=manager092::catalog.length||!clockOK){homeView();break;}
  auto b=manager092::read(id);
  if(!b){homeView();break;}
  auto &slot=manager092::catalog.slots[id];
  if(slot.inverted()){uint16_t tmp=fg;fg=bg;bg=tmp;surface().fillScreen(bg);}
  auto face=package98::part(b,slot.size,false,slot.selected());
  Shared103 shared{};
  loadShared103(id,b,shared);
  plugin091::shared103=shared;
  if(!plugin091::checked98(id,face.data,face.size,plugin091::event,slot.options>>2)){
   fg=dataOS.dark?GxEPD_WHITE:GxEPD_BLACK;bg=dataOS.dark?GxEPD_BLACK:GxEPD_WHITE;
   surface().fillScreen(bg);homeView();
  }
  free(b);break;}

 case Plugins94:{
  title("Plugins");
  int i,n=installed94(ui.pos,i);
  if(ui.field>=Deleted94||!n){
   mid(ui.field==Deleted94?"Eliminado":ui.field==Partial94?"Retirado":ui.field==Error94?"Error":"Sin plugins",69);
   mid(ui.field==Partial94?"Archivo sin borrar":ui.field==Error94?"Revisa Sistema > Archivos":!n?"Instala desde el panel WiFi":"",105,1);
   mid("OK volver",177,1);break;
  }
  auto &s=manager092::catalog.slots[i];
  bool on=active94(i),confirm=ui.field==Confirm94;
  mid(s.id,43);
  mid(s.multi()?(on?"Paquete activo":"Paquete inactivo"):s.combined()?(on?"App + esfera ON":"App + esfera OFF"):s.app()?(on?"App activa":"App desactivada"):(manager092::catalog.active==i+1?"Esfera en uso":on?"Esfera activa":"Esfera inactiva"),69,1);
  if(ui.field==Goal103||ui.field==Daily103){
   bool goal=ui.field==Goal103;
   mid(goal?"Meta diaria":"Reinicio diario",91,2);
   mid(goal?String(ui.values[1]):String(ui.values[2]?"Activado":"Desactivado"),120,3);
   mid(goal?"OK siguiente":"OK guardar",175,1);break;
  }
  if(ui.field==Browse94){
   mid(String("v")+String(int(s.version[0]))+"."+String(int(s.version[1]))+"."+String(int(s.version[2]))+"   "+String(int(s.size))+" B",91,1);
   mid(String(int(ui.pos)+1)+" / "+String(n),123);
   mid("Arriba / Abajo   OK opciones",179,1);break;
  }
  if(confirm||!ui.values[1])mid(confirm?"Borrado permanente":manager092::catalog.active==i+1?"Volver a la esfera integrada":"",86,1);
  bool extra=!confirm&&ui.values[1];
  for(int j=0;j<(extra?3:2);j++){
   bool selected=ui.values[0]==j;
   if(selected)surface().fillRoundRect(5,(extra?83:102)+(extra?31:34)*j,190,extra?28:31,5,fg);
   mid(j==2?"Ajustes":j?"Eliminar":confirm?"Cancelar":on?"Desactivar":"Activar",(extra?89:110)+(extra?31:34)*j,2,selected);
  }
  mid("OK elegir   Atrás volver",180,1);break;
 }
 case External94:case Options94:{
  int i=ui.pos/3;if(i>=manager092::catalog.length)break;
  auto &s=manager092::catalog.slots[i];
  if(ui.page==Options94){
   title(s.id);
   for(int j=0;j<(s.counter()?3:1);j++){
    bool selected=ui.values[0]==j;
    if(selected)surface().fillRoundRect(4,41+40*j,192,34,5,fg);
    mid(j==0?(s.inverted()?"Tono invertido":"Tono normal"):j==1?(s.step()==5?"Paso 5":"Paso 1"):"Poner a cero",50+40*j,2,selected);
   }
   mid("OK cambiar   Atras volver",182,1);break;
  }
  auto raw=manager092::read(i);
  if(!raw||ui.pos%3>=s.apps()){free(raw);mid("Error al leer",80);mid("Atras para salir",124,1);break;}
  auto item=package98::part(raw,s.size,true,ui.pos%3);auto b=item.data;
  if(!b||!(b[15]&7)){free(raw);mid("Componente no válido",80,1);break;}
  Shared103 shared{};
  if(loadShared103(i,raw,shared))ui.values[4]=0;
  plugin091::shared103=shared;
  ui.values[3]=b[15]==129;
  ui.values[2]=b[32]==plugin091::BerryApp||b[32]==plugin091::ScriptApp;ui.values[1]=b[15]&7;ui.field%=ui.values[1];
  if(s.inverted()){uint16_t tmp=fg;fg=bg;bg=tmp;surface().fillScreen(bg);}
  if(!clockOK&&(b[6]&1))mid("Revisar RTC",82);
  else if(!plugin091::checked98(i,b,item.size,plugin091::Event(1<<ui.field),s.multi()?ui.values[4]:manager092::counts94[i],true)){
   ui.go(Home);surface().fillScreen(bg);mid("Error de plugin",80);mid("Volver al reloj",116,1);
  }
  free(raw);break;}
 case Menu:launcher();break;

 case PowerMenu99:{
  if(powerAction99==2){
   mid("Apagado",74);mid("OK para encender",112,1);break;
  }
  title("Energía");
  if(ui.field){
   mid(ui.pos?"¿Apagar?":"¿Reiniciar?",42);
   mid(ui.pos?"Sin alarmas hasta encender":"Se detienen los contadores",68,1);
  }
  for(int i=0;i<2;i++){
   bool on=i==(ui.field?ui.values[0]:int(ui.pos));
   int y=86+39*i;
   if(on)surface().fillRoundRect(8,y,184,33,4,fg);
   mid(ui.field?(i?"Confirmar":"Cancelar"):(i?"Apagar":"Reiniciar"),y+9,2,on);
  }
  mid("OK elegir   Atrás volver",178,1);break;
 }
 case KeysPage:testView();break;

 case Chime98:
  title("Señal horaria");
  mid(chime04[ui.values[0]],42);
  if(ui.values[0]==2){
   mid(two(ui.values[1])+":00 - "+two(ui.values[2])+":00",82);
   if(ui.field)surface().drawFastHLine(ui.field==1?22:118,101,60,fg);
   mid("Incluye ambas horas",117,1);
  }
  mid(!ui.field?"Modo":ui.field==1?"Inicio":"Fin",142);
  mid(ui.values[0]==2&&ui.field<2?"OK siguiente   Atrás salir":"OK guardar   Atrás salir",177,1);break;
 case WeightPage:
  title("Peso en kg");
  mid(ui.field?String(ui.field):"Sin definir",48,ui.field?5:2);
  mid("Arriba +    Abajo -",100,1);mid("Calorías al caminar",120,1);
  mid("OK guardar",149);mid("Atrás cancelar",179,1);break;
 case VisibilityPage:visibility05();break;

 case Credits:mid("AltiroOS 0.9.10-alpha.3",56,1);mid("Creado por Relojes Altiro",100,1);mid("Chatgpt Astra 6.3",134,1);break;
 default:homeView();break;
 }
 if(failed){surface().fillRect(0,180,200,20,bg);mid("Error al guardar",183);}
}

#include "Builtin09.h"
