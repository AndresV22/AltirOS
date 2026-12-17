// Banco aislado para Watchy v2. No accede al RTC, SPIFFS, pantalla ni WiFi.
#include <Arduino.h>
#include <esp_heap_caps.h>
#include <esp_timer.h>
#include <string.h>
extern "C" {
#include "src/lua/lua.h"
#include "src/lua/lauxlib.h"
#include "src/berry/berry.h"
}
static const char luaCode[]="local v=0 local i=0 while i<144 do v=(v*17+i*37+4200)%10007 i=i+1 end return v";
static const char berryCode[]="var v=0 var i=0 while i<144 v=(v*17+i*37+4200)%10007 i=i+1 end return v";
static int nativeResult(){
 int v=0;for(int i=0;i<144;i++)v=(v*17+i*37+4200)%10007;
 return v;
}
static int trial(int motor){
 int v=-1;
 if(!motor){
  lua_State *L=luaL_newstate();
  if(!L)return -1;
  if(!luaL_loadstring(L,luaCode)&&!lua_pcall(L,0,1,0))v=lua_tointeger(L,-1);
  lua_close(L);
 }else{
  bvm *vm=be_vm_new();
  if(!vm)return -1;
  if(!be_dostring(vm,berryCode))v=be_toint(vm,-1);
  be_vm_delete(vm);
 }
 return v;
}
void setup(){
 Serial.begin(115200);
 Serial.setTimeout(200);
 Serial.println("READY96");
}
void loop(){
 if(!Serial.available()){delay(25);return;}
 if(Serial.read()!='T')return;
 const int caps=MALLOC_CAP_INTERNAL|MALLOC_CAP_8BIT;
 Serial.printf("START96,%u\n",getCpuFrequencyMhz());
 for(int r=0;r<42;r++)for(int j=0;j<2;j++){
  int m=(r+j)%2;
  Serial.flush();
  size_t before=heap_caps_get_free_size(caps);
  heap_caps_monitor_local_minimum_free_size_start();
  int64_t t=esp_timer_get_time();
  int result=trial(m);
  int us=int(esp_timer_get_time()-t);
  size_t low=heap_caps_get_minimum_free_size(caps);
  heap_caps_monitor_local_minimum_free_size_stop();
  int delta=int(before)-int(heap_caps_get_free_size(caps));
  Serial.printf("VM96,%d,%s,%d,%d,%d,%d\n",r,m?"Berry":"Lua",us,int(before)-int(low),delta,result==nativeResult());
  delay(2);
 }
 Serial.println("END96");
}
