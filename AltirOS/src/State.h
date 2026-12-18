#pragma once
#include <stdint.h>
#include <string.h>
namespace altir {
enum Key : uint8_t { None, Up, Down, Accept, Back, Both, HoldBack, HoldOK, PowerChord99 };
enum Page : uint8_t { Home, Menu, Faces, PetView, Breed, Naming, SetClock, Info, Credits, Settings, Tests, KeysPage, MoonPage, EventPage, PowerPage, AlarmPage, ChronoPage, TimerPage, NoticePage, CalendarPage, ActivityPage, VisibilityPage, WeightPage, WeatherPage, NetworkPage, PortalPage, SyncWait, SyncResult, ClockSeconds, TarotPage, External94, Options94, Plugins94, Rescue95, Chime98, PowerMenu99 };
struct Config03 {
 bool h12; uint8_t vibe,rate,links[3];
 bool valid() const {return vibe<4&&rate<4&&links[0]<17&&links[1]<17&&links[2]<17;}
};
struct Pet {
 uint8_t name[5], ageLo, ageHi, hunger, dirt;
 bool fed, clean, named;
 unsigned age() const {return ageHi*256u+ageLo;}
 unsigned mood() const {return hunger>dirt?hunger:dirt;}
 bool dead() const {return mood()>=4;}
 void day(){
  if(dead())return;
  if(age()<65535 && ++ageLo==0)++ageHi;
  hunger=fed?0:hunger+1;dirt=clean?0:dirt+1;fed=clean=false;
 }
};
struct Data {
 uint32_t version, day;
 Pet pets[3];
 uint8_t active, face;
 bool dark;
 // Keep sprite indices within the five mood frames of every growth stage.
 void normalizePets99(){
  for(auto &p:pets){
   if(p.hunger>4)p.hunger=4;
   if(p.dirt>4)p.dirt=4;
  }
 }
 Pet& pet(){return pets[active];}
 void init(){
  *this=Data{};version=0x020001;
  const char* names[]={"MILO","NUBE","BRASA"};
  for(int b=0;b<3;b++)for(int i=0;names[b][i];i++){
   char ch=names[b][i];pets[b].name[i]=ch-'A'+1+(ch>'N');
  }
 }
 bool advance(uint32_t today){
  if(today<=day)return false;
  if(day)for(uint32_t i=day;i<today&&!pet().dead();i++)pet().day();
  day=today;return true;
 }
};
struct Dial {
 uint8_t letters[5],len,choice;
 bool adopt;
 void begin(bool adoption){*this=Dial{};adopt=adoption;}
 // -1 = cancel, 0 = editing, 1 = committed
 int press(Key key, Pet& pet){
  if(key==Back){if(!len)return -1;letters[--len]=0;choice=0;}
  if((key==Up||key==Down)&&len<5)choice=(choice+(key==Up?1:27))%28;
  if(key!=Accept)return 0;
  if(choice&&len<5){letters[len++]=choice;choice=0;return 0;}
  if(!len)return 0;
  if(adopt)pet=Pet{};
  memcpy(pet.name,letters,5);pet.named=true;return 1;
 }
};
struct View {
 Page page;
 uint16_t pos;
 Dial dial;
 int values[5],field;
 void go(Page p,int index=0){page=p;pos=index;}
 void edit(bool adopt){go(Naming);dial.begin(adopt);}
};
inline int cycle(int value,int delta,int n){return (value+n+delta)%n;}
}

#include "Daily.h"
