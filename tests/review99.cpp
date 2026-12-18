// Exercise failure paths without changing a physical device.
#include "Checks99.h"
#include "State.h"
#include "TimeTools.h"
#include <cassert>
struct Clock {int Year,Month,Day,Hour,Minute,Second;};
struct Store {
 bool weather=true,removeOK=true,writeOK=true;
 int profile=1;
 bool isKey(const char *key){assert(!strcmp(key,"weather92"));return weather;}
 bool remove(const char *){if(removeOK)weather=false;return removeOK;}
 size_t putBytes(const char *key,const int *p,size_t n){
  assert(!strcmp(key,"profile06"));
  if(!writeOK)return 0;
  profile=*p;return n;
 }
};
int main(){
 using namespace checks99;
 assert(validClock(Clock{54,2,29,23,59,59}));
 assert(validClock(Clock{30,2,29,0,0,0}));
 Clock invalid[]={{55,2,29},{55,13,1},{55,0,1},{55,1,0},{55,4,31},{55,1,1,24},{55,1,1,0,60},{55,1,1,0,0,60},{130,1,1}};
 for(Clock v:invalid)
  assert(!validClock(v));
 Store n;
 n.removeOK=false;
 assert(!saveProfile(n,2,true)&&n.profile==1&&n.weather);
 assert(saveProfile(n,3,false)&&n.profile==3&&n.weather);
 n.removeOK=true;n.writeOK=false;
 assert(!saveProfile(n,4,true)&&n.profile==3&&!n.weather);
 n.writeOK=true;
 assert(saveProfile(n,4,true)&&n.profile==4&&!n.weather);
 altir::Data data{};data.init();
 for(int k=0;k<256;k++){
  data.pets[2].hunger=k;data.pets[2].dirt=k;
  data.normalizePets99();
  assert(data.pets[2].mood()==(k>4?4:k));
 }
 altir::Tools04 tools{};
 tools.timer={1000,1000,true};
 assert(tools.nextWake(2000,120000,5)==3000);
 tools.snooze[0]=2500;
 assert(tools.nextWake(2000,120000,5)==500);
}
