// Una VM por dibujo. Solo recibe el minuto civil, sin acceso al hardware.
#include "../Berry96.h"
#include "berry.h"
#include "quota.h"
#include <stdio.h>
#include <string.h>
static int ticks96;
static void guard96(bvm *vm,int event,...){
 if(event==BE_OBS_VM_HEARTBEAT && ++ticks96>=16)be_exit(vm,1);
}
int minutes96(int minute){
 if(minute<0||minute>=1440||used96)return -1;
 char source[64];
 snprintf(source,sizeof source,"var minute=%d " ALTIR_SCRIPT96,minute);
 ticks96=denied96=0;peak96=0;
 bvm *vm=be_vm_new();
 if(!vm)return -1;
 be_set_obs_hook(vm,guard96);
 int result=-1;
 if(!be_loadstring(vm,source)&&!be_pcall(vm,0)&&be_isint(vm,-1))result=be_toint(vm,-1);
 be_vm_delete(vm);
 return !used96&&result>=1&&result<=1440?result:-1;
}
