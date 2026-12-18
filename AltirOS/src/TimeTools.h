#pragma once
namespace altir {
struct Alarm04 {
 uint8_t hour,minute,repeat;
 bool enabled;
 bool matches(int h,int m,int weekday) const {
  if(!enabled||hour!=h||minute!=m)return false;
  // TimeLib Sunday=1. Individual repeat choices begin with Monday.
  return repeat<2 || (repeat==2&&weekday>=2&&weekday<=6) ||
   (repeat==3&&(weekday==1||weekday==7)) || repeat==4+(weekday+5)%7;
 }
};
struct Schedule04 {
 Alarm04 alarms[8];
 uint32_t duration;
 uint8_t chime,startHour,endHour,marker98;
 // Ocupa los tres bytes reservados del registro anterior.
 void normalize98(){
  if(marker98!=0xa7||startHour>23||endHour>23){startHour=8;endHour=21;marker98=0xa7;}
 }
 bool rings(int h)const{
  return chime==1||(chime==2&&(startHour<=endHour?(h>=startHour&&h<=endHour):(h>=startHour||h<=endHour)));
 }
 void init(){
  *this=Schedule04{};duration=300;normalize98();
  for(auto &a:alarms)a.hour=7;
 }
 bool valid()const{
  for(auto &a:alarms)if(a.hour>23||a.minute>59||a.repeat>10)return false;
  return duration&&duration<360000&&chime<3;
 }
};
struct Run04 {
 uint64_t started,total;
 bool running;
 uint64_t elapsed(uint64_t t)const{return total+(running&&t>started?t-started:0);}
 void toggle(uint64_t t){
  total=elapsed(t);started=t;running=!running;
 }
};
struct Tools04 {
 Run04 timer,chrono;
 uint64_t snooze[8],homeAt;
 uint32_t lastMinute,paintedMinute,laps[8];
 uint8_t count,lapIndex,ring;
 bool done,editing;
 Alarm04 draft;
 uint32_t left(uint64_t t,uint32_t duration)const{
  uint64_t used=timer.elapsed(t)/1000;
  return used>=duration?0:duration-used;
 }
 void lap(uint64_t t){
  if(count<8)count++;
  for(int i=count-1;i>0;i--)laps[i]=laps[i-1];
  laps[0]=chrono.elapsed(t)/10;lapIndex=0;
 }
 // Only the display deadline may trigger an off-home repaint.
 uint64_t nextWake(uint64_t t,uint64_t deadline,uint32_t duration)const{
  if(timer.running){
   uint64_t end=timer.started+duration*1000ULL-timer.total;
   if(end<deadline)deadline=end;
  }
  for(auto at:snooze)if(at&&at<deadline)deadline=at;
  return deadline>t?deadline-t:1;
 }
};
}
