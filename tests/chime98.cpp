// Prueba todas las ventanas horarias y la carga de un horario anterior.
#include <cassert>
#include <cstdint>
#include "TimeTools.h"
int main(){
 using altir::Schedule04;
 static_assert(sizeof(Schedule04)==40);
 Schedule04 s{};s.init();
 assert(s.valid()&&!s.chime&&s.startHour==8&&s.endHour==21);
 for(int h=0;h<24;h++){
  s.chime=0;assert(!s.rings(h));s.chime=1;assert(s.rings(h));
 }
 s.chime=2;s.marker98=0;s.startHour=0;s.endHour=0;s.normalize98();
 assert(s.startHour==8&&s.endHour==21&&s.chime==2);
 for(int a=0;a<24;a++)for(int b=0;b<24;b++){
  s.startHour=a;s.endHour=b;s.normalize98();
  for(int h=0;h<24;h++)assert(s.rings(h)==((h-a+24)%24<=(b-a+24)%24));
 }
}
