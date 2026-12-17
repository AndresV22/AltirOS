#pragma once
#include <stdint.h>
#ifdef ESP32
#include <esp_heap_caps.h>
#endif
struct Run081{
 uint64_t start;
 uint32_t minutes;
 uint16_t initial,last,lowest;
 uint8_t phase,firstPct,lastPct;
 bool rise;
 void sample(uint64_t now,int mv,int pct,bool toggle){
  if(phase!=1){
   if(!toggle)return;
   *this=Run081{};start=now;initial=lowest=mv;firstPct=pct;phase=1;
  }else if(toggle)phase=2;
  if(mv<lowest)lowest=mv;
  if(mv>=lowest+150)rise=true;
  last=mv;lastPct=pct;
  if(now>=start)minutes=(now-start)/60000;
 }
};
struct Audit081{uint32_t low[3];Run081 run;};
extern Audit081 audit081;
extern bool batteryToggle081;
#ifdef ESP32
inline int owner081=-1;
inline void begin081(int i){
 if(i>=0&&owner081<0&&heap_caps_monitor_local_minimum_free_size_start()==ESP_OK)owner081=i;
}
inline void end081(int i){
 if(i<0||owner081!=i)return;
 uint32_t n=heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT);
 heap_caps_monitor_local_minimum_free_size_stop();owner081=-1;
 if(!audit081.low[i]||n<audit081.low[i])audit081.low[i]=n;
}
#else
inline void begin081(int){}
inline void end081(int){}
#endif
struct Scope081{int id;explicit Scope081(int n):id(n){begin081(id);}~Scope081(){end081(id);}};
