// One VM per frame. Only the local minute is provided, with no hardware access.
#include "../Berry96.h"
#include "berry.h"
#include "quota.h"
#include <stdio.h>
#include <string.h>
static int ticks96;
static void guard96(bvm *vm,int event,...){
 if(event==BE_OBS_VM_HEARTBEAT && ++ticks96>=16)be_exit(vm,1);
}
static int runClock97(int minute,int percent){
 if(minute<0||minute>=1440||used96)return -1;
 char source[64];
 snprintf(source,sizeof source,"var minute=%d %s",minute,percent?ALTIR_SCRIPT97:ALTIR_SCRIPT96);
 ticks96=denied96=0;peak96=0;
 bvm *vm=be_vm_new();
 if(!vm)return -1;
 be_set_obs_hook(vm,guard96);
 int result=-1;
 if(!be_loadstring(vm,source)&&!be_pcall(vm,0)&&be_isint(vm,-1))result=be_toint(vm,-1);
 be_vm_delete(vm);
 return !used96&&result>=(percent?0:1)&&result<=(percent?99:1440)?result:-1;
}
int minutes96(int minute){return runClock97(minute,0);}
int dayPercent97(int minute){return runClock97(minute,1);}

#include "../Berry98.h"
static const BerrySnapshot98 *input98;
static BerryFrame98 pending98;
#define NUMBER98(name,field) static int name(bvm *vm){be_pushint(vm,input98->field);be_return(vm);}
#define BOOL98(name,field) static int name(bvm *vm){be_pushbool(vm,input98->field);be_return(vm);}
NUMBER98(hour98,hour) NUMBER98(minute98,minute) NUMBER98(day98,day)
NUMBER98(month98,month) NUMBER98(battery98,battery) NUMBER98(steps98,steps)
NUMBER98(goal98,goal) NUMBER98(moon98,moon) NUMBER98(event98,event)
BOOL98(alarm98,alarm) BOOL98(chrono98,chrono) BOOL98(timer98,timer) BOOL98(chime98,chime)
static int temperature98(bvm *vm){
 if(!input98->weather)be_return_nil(vm);
 be_pushint(vm,input98->temperature);be_return(vm);
}
static int row98(bvm *vm){
 if(be_top(vm)!=2||!be_isint(vm,1)||!be_isstring(vm,2)){be_raise(vm,"value_error","fila");return 0;}
 int row=be_toint(vm,1);
 const char *s=be_tostring(vm,2);
 size_t n=strlen(s);
 if(row<0||row>1||n>12){be_raise(vm,"value_error","fila");return 0;}
 for(size_t i=0;i<n;i++)if((unsigned char)s[i]<32||(unsigned char)s[i]>126){be_raise(vm,"value_error","texto");return 0;}
 memcpy(pending98.rows[row],s,n+1);pending98.mask|=1u<<row;
 be_return_nil(vm);
}
#include "graphics98.h"
NUMBER98(stateGoal103,target)
NUMBER98(stateDaily103,daily)
static int stateProgress103(bvm *vm){
 int percent=input98->target?pending98.state*100/input98->target:0;
 be_pushint(vm,percent>100?100:percent);
 be_return(vm);
}
static int stateGet10(bvm *vm){be_pushint(vm,pending98.state);be_return(vm);}
static int stateSet10(bvm *vm){
 if(!integers98(vm,1)||be_toint(vm,1)>63)return invalid98(vm);
 pending98.state=be_toint(vm,1);be_return_nil(vm);
}
// Only called with source checked by Script10.h in a validated V3 component.
int berryScript10(const BerrySnapshot98 *snapshot,BerryFrame98 *frame,const char *script){
 if(!snapshot||!frame||used96||input98)return 0;
 static const struct {const char *name;bntvfunc call;} api[]={
  {"clock_hour",hour98},{"clock_minute",minute98},{"clock_day",day98},{"clock_month",month98},
  {"battery_percent",battery98},{"activity_steps",steps98},{"activity_goal",goal98},
  {"weather_temperature",temperature98},{"astro_moon",moon98},{"event_kind",event98},
  {"alarm_enabled",alarm98},{"chrono_running",chrono98},{"timer_running",timer98},{"chime_enabled",chime98},{"display_row",row98},{"display_pixel",pixel98},{"display_fill_rect",fill98},
  {"display_line",line98},{"display_rect",rect98},{"display_circle",circle98},{"display_disc",disc98},
  {"display_progress",progress98},{"display_icon",icon98},{"display_font",selectFont98},{"display_width",width98},
  {"event_key",key98},{"event_page",page98},{"vibration_pulse",pulse98},{"system_language",language98},{"display_text",text98}
 };
 static const char source[]=
  "display_row(0, (alarm_enabled() ? 'A' : '-')+' '+(chrono_running() ? 'C' : '-')+' '+"
  "(timer_running() ? 'T' : '-')+' '+(chime_enabled() ? 'S' : '-')) "
  "var t=weather_temperature() "
  "display_row(1, t==nil ? 'Luna '+str(astro_moon())+'%' : str(t)+' C')";
 ticks96=denied96=0;peak96=0;memset(&pending98,0,sizeof pending98);
 bvm *vm=be_vm_new();if(!vm)return 0;
 font98=0;input98=snapshot;
 be_set_obs_hook(vm,guard96);
 for(size_t i=0;i<sizeof api/sizeof *api;i++)be_regfunc(vm,api[i].name,api[i].call);
 if(script){
  pending98.state=snapshot->state;
  be_regfunc(vm,"state_goal",stateGoal103);
  be_regfunc(vm,"state_progress",stateProgress103);
  be_regfunc(vm,"state_daily",stateDaily103);
  be_regfunc(vm,"state_get",stateGet10);
  be_regfunc(vm,"state_set",stateSet10);
 }
 int ok=!be_loadstring(vm,script?script:(snapshot->app?appSource98:source))&&!be_pcall(vm,0);
 be_vm_delete(vm);input98=NULL;
 if(ok&&!used96&&!denied96&&(!script||pending98.count)){*frame=pending98;return 1;}
 return 0;
}
int berryFrame98(const BerrySnapshot98 *snapshot,BerryFrame98 *frame){
 return berryScript10(snapshot,frame,NULL);
}
