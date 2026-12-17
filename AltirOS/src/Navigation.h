#pragma once
#include "Storage09.h"
#include "Modules09.h"
#include "Manager092.h"
// Built-in IDs stay stable. External IDs point to occupied catalog slots.
int currentFace093(){
 int i=int(manager092::catalog.active)-1;
 return i>=0&&i<8&&manager092::catalog.slots[i].size?faceCount+i:dataOS.face;
}
bool listed093(int id){
 return id<faceCount?id!=5:id<faceCount+8&&manager092::catalog.slots[id-faceCount].size;
}
const char* vibeNames[]={"Apagada","Corta","Doble","Larga"};
const uint8_t rates[]={5,15,30,60};
const char* settingNames[]={"Formato","Tema","Vibración","Refresco","Arriba","Abajo","Atrás","Fecha y hora","Señal horaria","Meta de pasos","Paso en cm","Batería baja","Menú visible","Peso en kg","WiFi","Pruebas","Sistema"};
void buzz(uint8_t pattern){
 if(!pattern)return;
 pinMode(VIB_MOTOR_PIN,OUTPUT);
 for(int i=0;i<(pattern==2?2:1);i++){
  if(i)delay(80);
  digitalWrite(VIB_MOTOR_PIN,HIGH);delay(pattern==3?220:65);digitalWrite(VIB_MOTOR_PIN,LOW);
 }
}
int card08(){
 if(style08.card<22)return style08.card;
 return clockOK?int(((makeTime(stamp)/86400)*7UL+3)%22):0;
}
void openApp(uint8_t i,bool quick){
 if(i>=appCount05){ui.go(Home);return;}
 tools04.editing=false;origin=i;direct=quick;fromSettings=false;
 ui.go(modules09[i].page,i==0?currentFace093():0);
 if(modules09[i].enter)modules09[i].enter();
}
void goBack(){
 if(fromSettings&&ui.page!=Settings){
  int row=ui.page==NetworkPage?14:ui.page==Tests?15:ui.page==Info?16:7;
  fromSettings=false;origin=2;ui.go(Settings,row);return;
 }
 if(direct)ui.go(Home);else ui.go(Menu,origin);}
#include "TimeActions.h"
void changeSetting(){
 switch(ui.pos){
 case 0:cfg.h12=!cfg.h12;break;
 case 1:dataOS.dark=!dataOS.dark;dirty=true;return;
 case 2:cfg.vibe=(cfg.vibe+1)%4;buzz(cfg.vibe);break;
 case 3:cfg.rate=(cfg.rate+1)%4;break;
 case 4:case 5:case 6:cfg.links[ui.pos-4]=(cfg.links[ui.pos-4]+1)%appCount05;break;
 case 8:schedule04.chime=(schedule04.chime+1)%3;save04=true;return;
 case 9:daily.goal=daily.goal>=30000?1000:daily.goal+1000;save05=true;return;
 case 10:daily.stride=daily.stride>=120?40:daily.stride+5;save05=true;return;
 case 11:daily.low=(daily.low+5)%35;sensor05.notified=false;save05=true;return;
 case 13:ui.field=daily.weight;ui.go(WeightPage);return;
 case 12:ui.go(VisibilityPage);return;
 case 14:case 15:case 16:case 7:{int id=ui.pos==14?15:ui.pos==15?7:ui.pos==16?8:3;openApp(id,direct);origin=2;fromSettings=true;return;}
 }
 cfgDirty=true;
}
void input(Key k){
 Pet &p=dataOS.pet();int step=k==Up?-1:k==Down?1:0;
 if(tools04.ring&&ui.page!=PortalPage){
  if(ui.page!=NoticePage){ui.go(NoticePage);return;}
  if(k==Accept){for(int i=0;i<8;i++)if(tools04.ring&(1<<i))tools04.snooze[i]=now04+300000;}
  else if(k!=Back&&k!=HoldBack)return;
  tools04.ring=0;ui.go(Home);return;
 }
 if(ui.page==PortalPage){
  if(k==Up)ui.pos=1;
  if(k==Back||k==HoldBack){
   if(ui.pos)ui.pos=0;
   else ui.go(NetworkPage,net06.configured?0:1);
  }
  return;
 }
 if(k==Both){ui.go(Credits);return;}
 if(k==HoldBack){ui.go(Home);return;}
 if(k==HoldOK){openApp(2,true);return;}
 if(ui.page==SyncResult||ui.page==ClockSeconds){
  if(k==Back)ui.go(Page(ui.field),ui.values[0]);
  else if(ui.page==SyncResult&&k==Accept){
   if(net06.result==Joined06||net06.result==TimeOnly06||net06.result==StorageFailed06)
    ui.go(ClockSeconds);
   else{
    ui.go(Page(ui.field),ui.values[0]);
    if(net06.configured)request06=2;
   }
  }
  // A press in ClockSeconds samples the RTC again without a network request.
  return;
 }
 if(const auto *mod=module09(ui.page)){
  mod->key(k,step);return;
 }
 if(ui.page==Naming){
  int result=ui.dial.press(k,p);
  if(result){dirty|=result>0;ui.go(PetView);}
  return;
 }
 if(ui.page==KeysPage){
  keyMask |= 1u<<(k-1);
  if(keyMask==15)ui.go(Tests,0);
  return;
 }
 if(ui.page==Home){
  if(k==Accept)ui.go(Menu,daily.next(menu08[menuSize08-1],1));
  else openApp(cfg.links[k==Up?0:k==Down?1:2],true);
  return;
 }
 if(ui.page==WeightPage){
  if(k==Back)ui.go(Settings,13);
  else if(step){
   ui.field=!ui.field?70:ui.field-step;
   if(ui.field<20||ui.field>250)ui.field=0;
  }else{daily.weight=ui.field;save05=true;ui.go(Settings,13);}
  return;
 }
 if(ui.page==VisibilityPage){
  if(k==Back)ui.go(Settings,12);
  else if(step)ui.pos=cycle(ui.pos,step,menuSize08);
  else if(menu08[ui.pos]!=2){daily.hidden^=1u<<(menu08[ui.pos]==16?15:menu08[ui.pos]);save05=true;}
  return;
 }
 if(k==Back){
  if(ui.page==Breed)ui.go(PetView);
  else if(ui.page==Menu||ui.page==Credits)ui.go(Home);
  else goBack();
  return;
 }
 switch(ui.page){
 case Menu:
  if(step)ui.pos=daily.next(ui.pos,step);
  else openApp(ui.pos,false);
  break;
 case Breed:
  if(step)ui.pos=cycle(ui.pos,step,3);
  else{dataOS.active=ui.pos;dirty=true;ui.go(PetView);if(!dataOS.pet().named&&!dataOS.pet().dead())ui.edit(false);}break;
 default:ui.go(Home);
 }
}
