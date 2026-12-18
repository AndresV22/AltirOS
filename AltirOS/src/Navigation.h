#pragma once
#include "Storage09.h"
#include "Package98.h"
#include "Shared103.h"
#include "Modules09.h"
#include "Bundles94.h"
// Built-in IDs stay stable. External IDs point to occupied catalog slots.
int currentFace093(){
 if(manager092::safe95)return 0;
 int i=int(manager092::catalog.active)-1;
 return i>=0&&i<manager092::catalog.length&&manager092::catalog.slots[i].size?faceCount+3*i+manager092::catalog.slots[i].selected():dataOS.face;
}
bool listed093(int id){
 if(id<faceCount)return faceAvailable94(id);
 int n=id-faceCount;
 if(manager092::safe95||n/3>=manager092::catalog.length)return false;
 auto &s=manager092::catalog.slots[n/3];return s.selectable()&&n%3<s.faces();
}
// Walk the index without allocating a list proportional to the package count.
template<typename Visitor> int visit94(Visitor visit){
 int n=0;
 for(int i:menu08)if(available94(i)&&daily.visible(i))visit(n++,i);
 for(int i=0;i<manager092::catalog.length;i++){
  const auto &s=manager092::catalog.slots[i];
  if(!manager092::safe95&&s.enabled()&&!s.module())for(int k=0;k<s.apps();k++)visit(n++,appCount05+3*i+k);
 }
 return n;
}
int menuItem94(int pos){
 int result=2;visit94([&](int j,int i){if(pos==j)result=i;});return result;
}
const char* menuName94(int i){
 if(i<appCount05)return modules09[i].name;
 int n=i-appCount05;
 auto &s=manager092::catalog.slots[n/3];
 if(!s.multi())return s.id;
 static char name[16];auto p=manager092::read(n/3);if(!p)return s.id;
 auto item=package98::part(p,s.size,true,n%3);
 if(!item.data){free(p);return s.id;}
 memcpy(name,item.data+16,16);free(p);return name;
}
const char* vibeNames[]={"Apagada","Corta","Doble","Larga"};
const uint8_t rates[]={5,15,30,60};
const char* settingNames[]={"Formato","Tema","Vibración","Refresco","Arriba","Abajo","Atrás","Fecha y hora","Señal horaria","Meta de pasos","Paso en cm","Batería baja","Menú visible","Peso en kg","Plugins","WiFi","Pruebas","Sistema","Idioma","Energía"};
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
 if(i>=appCount05||!available94(i)){ui.go(Home);return;}
 tools04.editing=false;origin=i;direct=quick;fromSettings=false;
 ui.go(modules09[i].page,i==0?currentFace093():0);
 if(optional94(i)){
  ui.field=0;
  if(i==16)ui.pos=card08();
  if(i==1&&!dataOS.pet().named&&!dataOS.pet().dead())ui.edit(false);
  return;
 }
 if(modules09[i].enter)modules09[i].enter();
}
void goBack(){
 if(fromSettings&&ui.page!=Settings){
  int row=ui.page==NetworkPage?15:ui.page==Tests?16:ui.page==Info?17:7;
  fromSettings=false;origin=2;ui.go(Settings,row);return;
 }
 if(direct)ui.go(Home);else ui.go(Menu,origin);}
#include "TimeActions.h"
// Insert Power before Plugins without renumbering saved settings destinations.
int settingPos99(int id){return id==19?14:id>=14?id+1:id;}
int settingId99(int pos){return pos==14?19:pos>14?pos-1:pos;}
void openPower99(){ui.go(PowerMenu99);ui.field=0;ui.values[0]=0;}
void changeSetting(){
 switch(ui.pos){
 case 0:cfg.h12=!cfg.h12;break;
 case 1:dataOS.dark=!dataOS.dark;dirty=true;return;
 case 2:cfg.vibe=(cfg.vibe+1)%4;buzz(cfg.vibe);break;
 case 3:cfg.rate=(cfg.rate+1)%4;break;
 case 4:case 5:case 6:do{cfg.links[ui.pos-4]=(cfg.links[ui.pos-4]+1)%appCount05;}while(!available94(cfg.links[ui.pos-4]));break;
 case 8:
  ui.go(Chime98);ui.field=0;ui.values[0]=schedule04.chime;
  ui.values[1]=schedule04.startHour;ui.values[2]=schedule04.endHour;return;
 case 9:daily.goal=daily.goal>=30000?1000:daily.goal+1000;save05=true;return;
 case 10:daily.stride=daily.stride>=120?40:daily.stride+5;save05=true;return;
 case 11:daily.low=(daily.low+5)%35;sensor05.notified=false;save05=true;return;
 case 13:ui.field=daily.weight;ui.go(WeightPage);return;
 case 12:ui.go(VisibilityPage);while(!available94(menu08[ui.pos]))ui.pos++;return;
 case 19:openPower99();return;
 case 18:{
  const uint8_t previous=language99;
  if(!storage.begin("altir02",false)){failed=true;return;}
  language99=(previous+1)%languageCount99;
  bool saved=writeLanguage99(storage);
  storage.end();
  setLanguage99(saved?language99:previous);
  if(!saved)failed=true;
  return;
 }
 case 14:ui.field=0;ui.go(Plugins94);return;
 case 15:case 16:case 17:case 7:{int id=ui.pos==15?15:ui.pos==16?7:ui.pos==17?8:3;openApp(id,direct);origin=2;fromSettings=true;return;}
 }
 cfgDirty=true;
}
// Include disabled apps and skip empty slots.
int installed94(int pos,int &slot){
 int n=0;slot=0;
 for(int i=0;i<manager092::catalog.length;i++)if(manager092::catalog.slots[i].size){
  if(n==pos)slot=i;
  n++;
 }
 return n;
}
bool active94(int i){
 auto &s=manager092::catalog.slots[i];
 return s.enabled();
}
enum PluginStep94 { Browse94, Actions94, Confirm94, Goal103, Daily103, Deleted94, Error94, Partial94 };
void manage94(Key k,int step){
 int i,n=installed94(ui.pos,i);
 if(ui.field>=Deleted94){
  if(k==Back||k==Accept)ui.field=Browse94;
  return;
 }
 if(k==Back||!n){
  if(ui.field==Browse94){if(k==Back||k==Accept)ui.go(Settings,14);}
  else {ui.field=Browse94;ui.values[0]=0;}
  return;
 }
 if(ui.pos>=n)ui.pos=0;
 if(ui.field==Browse94){
  if(step)ui.pos=cycle(ui.pos,step,n);
  if(k==Accept){ui.field=Actions94;ui.values[0]=0;
   auto raw=manager092::read(i);
   Shared103 settings{};
   if(raw)loadShared103(i,raw,settings);
   free(raw);
   ui.values[1]=settings.goal;ui.values[2]=settings.daily;}
  return;
 }
 if(ui.field==Goal103||ui.field==Daily103){
  if(step){
   if(ui.field==Goal103)ui.values[1]=cycle(ui.values[1]-1,-step,63)+1;
   else ui.values[2]^=1;
  }
  if(k==Accept){
   if(ui.field==Goal103)ui.field=Daily103;
   else{
    Shared103 settings{dataOS.day,uint8_t(ui.values[1]),uint8_t(ui.values[2])};
    ui.field=storeShared103(i,settings)?Browse94:Error94;
   }
  }
  return;
 }
 if(step)ui.values[0]=cycle(ui.values[0],step,ui.field==Actions94&&ui.values[1]?3:2);
 if(k!=Accept)return;
 if(ui.values[0]==2){ui.field=Goal103;return;}

 bool removing=ui.field==Confirm94;
 if(removing&&!ui.values[0]){ui.field=Browse94;return;}
 if(!removing&&ui.values[0]){ui.field=Confirm94;ui.values[0]=0;return;}
 const char *result=manager092::action(removing?'X':active94(i)?'D':'A',i);normalize94();
 if(!manager092::catalog.slots[i].size){
  manager092::counts94[i]=0;
  if(ui.pos&&ui.pos==n-1)ui.pos--;
  ui.field=!strcmp(result,"OK")?Deleted94:Partial94;
 }else ui.field=!strcmp(result,"OK")?Browse94:Error94;
}
#include "Rescue95.h"
void input(Key k){
 int step=k==Up?-1:k==Down?1:0;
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
 if(k==PowerChord99){openPower99();return;}
 if(ui.page==PowerMenu99){
  if(k==Back||k==HoldBack){
   if(ui.field)ui.field=0;else ui.go(Settings,19);
  }else if(step){
   if(ui.field)ui.values[0]^=1;else ui.pos^=1;
  }else if(k==Accept){
   if(!ui.field){ui.field=1;ui.values[0]=0;}
   else if(!ui.values[0])ui.field=0;
   else powerAction99=ui.pos+1;
  }
  return;
 }
 if(k==Both){ui.go(Credits);return;}
 if(k==HoldBack){ui.go(Home);return;}
 if(ui.page==Chime98){
  if(k==Back){ui.go(Settings,8);return;}
  if(step)ui.values[ui.field]=cycle(ui.values[ui.field],-step,ui.field?24:3);
  if(k==Accept){
   if(ui.values[0]==2&&ui.field<2){ui.field++;return;}
   schedule04.chime=ui.values[0];schedule04.startHour=ui.values[1];schedule04.endHour=ui.values[2];
   save04=true;ui.go(Settings,8);
  }
  return;
 }
 if(ui.page==Rescue95){repairKey95(k,step);return;}
 if(ui.page==Plugins94){manage94(k,step);return;}
 if(ui.page==External94||ui.page==Options94){
  int i=ui.pos/3;
  if(i>=manager092::catalog.length||!manager092::catalog.slots[i].enabled()){ui.go(Home);return;}
  auto &s=manager092::catalog.slots[i];
  if(ui.page==Options94){
   if(k==Back||k==HoldOK)ui.go(External94,ui.pos);
   else if(step)ui.values[0]=cycle(ui.values[0],step,s.counter()?3:1);
   else if(ui.values[0]==2)manager092::counts94[i]=0;
   else{
    if(strcmp(manager092::action(ui.values[0]?'S':'I',i),"OK"))failed=true;
   }
  }else if(k==Back)ui.go(Menu,appCount05+ui.pos);
  else if(k==HoldOK||(!step&&s.counter())){ui.values[0]=0;ui.go(Options94,ui.pos);}
  else if(s.multi()&&ui.values[3]){
   if(step)ui.values[4]=cycle(ui.values[4],-step,64);
   else if(k==Accept&&strcmp(manager092::action('P',i,ui.values[4]),"OK"))failed=true;
  }
  else if(s.counter()){
   auto &v=manager092::counts94[i];v=constrain(v-step*s.step(),0,9999);
  }else if(step||!ui.values[2])ui.field=cycle(ui.field,step?step:1,ui.values[1]?ui.values[1]:1);
  return;
 }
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
 if(int id=pageOwner94(ui.page)){
  if(!packet94(id,0,k)){ui.go(Home);failed=true;}return;
 }
 if(const auto *mod=module09(ui.page)){
  mod->key(k,step);return;
 }
 if(ui.page==KeysPage){
  if(k>=Up&&k<=Back){heldMask99=1u<<(k-1);keyMask|=heldMask99;}
  return;
 }
 if(ui.page==Home){
  if(k==Accept){ui.go(Menu,menuItem94(0));}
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
  else if(step){do{ui.pos=cycle(ui.pos,step,menuSize08);}while(!available94(menu08[ui.pos]));}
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
  if(step){
   int j=0,n=visit94([&](int k,int id){if(id==ui.pos)j=k;});
   ui.pos=menuItem94(cycle(j,step,n));
  }else if(ui.pos>=appCount05){
   ui.field=0;ui.values[1]=1;ui.values[3]=0;ui.values[4]=manager092::catalog.slots[(ui.pos-appCount05)/3].options>>2;ui.go(External94,ui.pos-appCount05);
  }
  else openApp(ui.pos,false);
  break;
 default:ui.go(Home);
 }
}
