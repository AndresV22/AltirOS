#pragma once
#include "Machine94.h"
// Share the verified read between input and rendering during the same wake cycle.
bool packet94(int module,int face,Key key){
 int i=slot94(module);
 if(i<0)return false;
 static uint8_t *code=nullptr;
 static int cached=-1;
 if(cached!=i||!code){free(code);code=manager092::read(i);cached=i;}
 if(!code)return false;
 auto vm=new(std::nothrow) vm94::Machine{};
 if(!vm){free(code);code=nullptr;return false;}
 auto &q=vm->io;
 q.view=ui;q.key=key;q.face=face;q.ink=fg==GxEPD_BLACK;
 if(module==1){q.data=dataOS;q.battery=batteryPercent();}
 if(module==16){q.card=style08.card;q.current=card08();}
 if(module==4){
  q.configured=net06.configured;q.saved=q.configured&&net06.place.valid();
  q.lat=net06.place.lat;q.lon=net06.place.lon;q.zone=zone07();
  memcpy(q.city,net06.place.city,16);
 }
 if(clockOK){
  q.hour=shownHour();q.minute=stamp.Minute;q.realHour=stamp.Hour;q.local=makeTime(stamp);
  if(module==5)q.remaining=septemberDays();
  snprintf(q.time,sizeof q.time,"%02d:%02d",q.hour,q.minute);
  snprintf(q.day,sizeof q.day,"%s %02d %s",days[stamp.Wday-1],stamp.Day,months[stamp.Month-1]);
  snprintf(q.date,sizeof q.date,"%s %d",q.day,tmYearToCalendar(stamp.Year));
  snprintf(q.shortDate,sizeof q.shortDate,"%02d/%02d",stamp.Day,stamp.Month);
 }
 bool ok=vm->run(code+40,manager092::catalog.slots[i].size-40);
 if(ok&&key!=None){
  if(module==1&&memcmp(&dataOS,&q.data,sizeof(dataOS))){dataOS=q.data;dirty=true;}
  if(q.view.page==Menu)goBack();
  else if(module==16&&q.view.page==Home){
   if(!manager092::disable())failed=true;
   else{style08.card=q.card;styleChanged=true;dataOS.face=12;dirty=true;ui.go(Home);}
  }else ui=q.view;
 }
 if(!key||!ok||pageOwner94(ui.page)!=module){free(code);code=nullptr;}
 delete vm;return ok;
}
void drawPacket94(int module,int face=0){
 if(!packet94(module,face,None)){
  if(face&&clockOK)mid(two(shownHour())+":"+two(stamp.Minute),53,5);
  mid("Error de plugin",116);
 }
}
