#pragma once
const char* repeat04[]={"Una vez","Diaria","Lun a vie","Sáb y dom","Lunes","Martes","Miércoles","Jueves","Viernes","Sábado","Domingo"};
const char* chime04[]={"Apagada","Todo el día","08 a 21 h"};
// Civil time drives alarms. Elapsed time is independent of manual RTC edits.
uint8_t due04(uint32_t minuteID,int hour,int minute,int weekday){
 uint8_t pattern=0;
 if(minuteID&&minuteID!=tools04.lastMinute){
  tools04.lastMinute=minuteID;
  if(!minute&&(schedule04.chime==1||(schedule04.chime==2&&hour>=8&&hour<=21)))pattern=1;
  for(int i=0;i<8;i++){
   auto &a=schedule04.alarms[i];
   if(!a.matches(hour,minute,weekday))continue;
   tools04.ring|=1<<i;pattern=3;
   if(!a.repeat){a.enabled=false;save04=true;}
  }
 }
 for(int i=0;i<8;i++)if(tools04.snooze[i]&&now04>=tools04.snooze[i]){
  tools04.ring|=1<<i;tools04.snooze[i]=0;pattern=3;
 }
 if(tools04.timer.running&&!tools04.left(now04,schedule04.duration)){
  tools04.done=true;tools04.timer=Run04{0,schedule04.duration*1000ULL,false};
  if(pattern<2)pattern=2;
 }
 return pattern;
}
void alarmKey04(Key k,int delta){
 auto &t=tools04;
 if(!t.editing){
  if(k==Back)goBack();
  else if(delta)ui.pos=cycle(ui.pos,-delta,8);
  else {t.draft=schedule04.alarms[ui.pos];t.editing=true;ui.field=0;}
  return;
 }
 auto &a=t.draft;
 if(k==Back){if(ui.field)--ui.field;else t.editing=false;}
 else if(delta){
  if(ui.field==0)a.hour=cycle(a.hour,delta,24);
  if(ui.field==1)a.minute=cycle(a.minute,delta,60);
  if(ui.field==2)a.repeat=cycle(a.repeat,delta,11);
  if(ui.field==3)a.enabled=!a.enabled;
 }else if(++ui.field==4){
  schedule04.alarms[ui.pos]=a;save04=true;t.editing=false;
  t.snooze[ui.pos]=0;
 }
}
void timerKey04(Key k,int delta){
 auto &t=tools04;auto &r=t.timer;int *v=ui.values;
 if(t.editing){
  if(k==Back){if(ui.field)--ui.field;else t.editing=false;}
  else if(delta)v[ui.field]=cycle(v[ui.field],delta,ui.field?60:100);
  else if(ui.field<2)ui.field++;
  else{
   int n=v[0]*3600+v[1]*60+v[2];
   if(n){schedule04.duration=n;save04=true;t.editing=t.done=false;r=Run04{};}
  }
 }else if(k==Back)goBack();
 else if(k==Accept){
  if(t.done){r=Run04{};t.done=false;}
  r.toggle(now04);
 }else if(!r.running){
  if(k==Up){r=Run04{};t.done=false;}
  else{
   uint32_t n=t.done?schedule04.duration:t.left(now04,schedule04.duration);
   v[0]=n/3600;v[1]=n/60%60;v[2]=n%60;ui.field=0;t.editing=true;
  }
 }
}
void chronoKey04(Key k){
 auto &t=tools04;
 if(k==Back)goBack();
 else if(k==Accept){t.chrono.toggle(now04);t.lapIndex=0;}
 else if(t.chrono.running){if(k==Down)t.lap(now04);}
 else if(k==Down){t.chrono=Run04{};t.count=t.lapIndex=0;}
 else if(t.count)t.lapIndex=(t.lapIndex+1)%t.count;
}
