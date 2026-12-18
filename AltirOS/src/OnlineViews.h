#pragma once
#include "PortalQR.h"
const char* result06(){
 switch(net06.result){
  case CityUnknown071:return "Revisa ciudad o coordenadas";
  case CityOffline071:return "Fallo al buscar ciudad";
  case CitySave071:return "No se guardó la ubicación";
  case Ready06:return "Red guardada";
  case Joined06:return "Hora y clima OK";
  case TimeOnly06:return "Solo hora (UTC de respaldo)";
  case TimeFailed06:return "Sin respuesta NTP";
  case JoinFailed06:return "Revisa la red y la clave";
  case PortalFailed06:return "Error de red temporal";
  case StorageFailed06:return "Error al guardar";
  case ClockFailed06:return "Revisa el reloj interno";
  case Busy06:return "Hay un aviso cercano";
  default:return "Sin configurar";
 }
}
void wifiView06(){
 if(ui.page==PortalPage&&ui.pos){portal072::draw();return;}
 title("WiFi");
 if(ui.page==PortalPage){
  mid("Red temporal",34,1);mid("AltirOS",48);
  mid("Clave",73,1);rawLabel99(pass06,100-6*strlen(pass06),86);
  mid("Abre en el celular",113,1);mid("http://192.168.4.1/",132,1);
  mid("Arriba: ver QR WiFi",156,1);
  mid("Atrás para cerrar la red",181,1);
  return;
 }
 mid(result06(),35,1);
 const char *actions06[]={"Sincronizar","Configurar","Ver segundos"};
 for(int i=0;i<3;i++){
  int y=52+37*i;
  if(i==ui.pos)surface().fillRect(8,y,184,34,fg);
  mid(actions06[i],y+10,2,i==ui.pos);
 }
 mid(ui.pos==2?"Consultar sin WiFi":ui.pos?"Red temporal para el celular":"Hora y clima por WiFi",177,1);
}
void syncView062(){
 if(ui.page==SyncWait){
  title("WiFi");
  for(int i=0;i<3;i++)surface().fillCircle(78+22*i,61,4,fg);
  mid("Sincronizando",87);
  mid("Espera un momento",121,1);
  mid("Hora y clima",169,1);
  return;
 }
 bool seconds=ui.page==ClockSeconds;
 bool ok=net06.result==Joined06||net06.result==TimeOnly06||net06.result==StorageFailed06;
 if(!seconds&&!ok){
  title("Sin sincronizar");
  mid(result06(),76,1);
  mid("OK reintentar",137);mid("Atrás volver",176,1);return;
 }
 title(seconds?"Hora del reloj":"Sincronizado");
 if(!clockOK){mid("Revisar RTC",84);mid("Atrás volver",173,1);return;}
 mid(seconds?"Lectura actual":net06.result==Joined06?"Hora y clima actualizados":
     net06.result==TimeOnly06?"Solo hora (UTC de respaldo)":"Hora OK, fallo al guardar",43,1);
 String t=two(shownHour())+":"+two(stamp.Minute);
 if(seconds)t+=":"+two(stamp.Second);
 mid(t,seconds?72:65,seconds?4:5);
 mid(shortDate99(stamp.Day,stamp.Month)+"/"+String(tmYearToCalendar(stamp.Year))+"  "+(cfg.h12?suffix12():String("24 h")),112,1);
 surface().fillRect(8,138,184,32,fg);
 mid(seconds?"OK actualizar":"OK segundos",147,2,true);
 mid("Atrás volver",184,1);
}
const char* sky06(int code){
 if(!code)return "Despejado";
 if(code<=2)return "Nubes y claros";
 if(code==3)return "Nublado";
 if(code==45||code==48)return "Niebla";
 if(code<60)return "Llovizna";
 if(code<70)return "Lluvia";
 if(code<80||code==85||code==86)return "Nieve";
 if(code<90)return "Chubascos";
 return "Tormenta";
}
void weatherView06(){
 auto &f=net06.weather;
 if(!f.updated){
  title("Clima");mid(net06.configured?net06.place.city:"Sin ciudad",44);mid(net06.place.pending()?"Ubicación pendiente":"Sin datos",72,1);
  mid(result06(),99,1);
  mid(net06.configured?"OK actualizar":"OK abrir WiFi",150);
  return;
 }
 if(ui.pos==2){
  title("Pronóstico");
  rawLabel99(net06.place.city,100-3*glyphCount(net06.place.city),32,1);
  if(!f.hasDays){mid("Sin pronóstico",85);mid("OK actualizar",167);return;}
  for(int i=0;i<3;i++){
   tmElements_t d;breakTime(f.updated+(i+1)*86400UL,d);
   auto &a=f.days[i];int y=47+i*40;
   label(shortDate99(d.Day,d.Month),6,y);
   label(String(int(a.lo))+"/"+String(int(a.hi))+" C",82,y);
   label(sky06(a.code),7,y+20,1);
   label(String("Lluvia ")+String(int(a.rain))+"%",118,y+20,1);
   surface().drawFastHLine(6,y+33,188,fg);
  }
  mid(clockOK&&makeTime(stamp)/86400!=f.updated/86400?"Desactualizado - OK renovar":"Mín/Máx   OK actualizar",179,1);return;
 }
 int cells=glyphCount(net06.place.city),size=cells>15?1:2;
 rawLabel99(net06.place.city,100-3*size*cells,6,size);
 surface().drawFastHLine(8,26,184,fg);
 mid(String(int(f.temp))+" C",35,4);
 mid(sky06(f.code),74);
 if(!ui.pos){
  bool today=clockOK&&makeTime(stamp)/86400==f.updated/86400;
  mid(!today?"Actualizar para ver hoy":f.range?String("Máx ")+String(int(f.high))+" C    Mín "+String(int(f.low))+" C":String("Sin extremos de hoy"),96,1);
  label("Sensación",9,110,1);label(String(int(f.feels))+" C",9,121);
  label("Humedad",119,110,1);label(String(int(f.humidity))+"%",119,121);
 }else{
  mid(String("Viento ")+String(int(f.wind))+" km/h",102);
  mid("Abajo: pronóstico 3 días",126,1);
 }
 tmElements_t dt={};breakTime(f.updated,dt);
 surface().drawFastHLine(8,139,184,fg);
 mid(String("Datos ")+shortDate99(dt.Day,dt.Month)+" "+two(dt.Hour)+":"+two(dt.Minute),150,1);
 mid(net06.result==Joined06||net06.result==Ready06?"Open-Meteo  ^ v   OK actualizar":result06(),177,1);
}
