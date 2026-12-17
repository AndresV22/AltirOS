// Pruebas locales del intérprete. Cada caso usa una VM nueva.
#include <stdio.h>
#include <string.h>
#include "berry.h"
static int ticks;
static void limit(bvm *vm,int event,...){
 if(event==BE_OBS_VM_HEARTBEAT && ++ticks>=16)be_exit(vm,1);
}
int main(int argc,char **argv){
 if(argc!=3)return 2;
 bvm *vm=be_vm_new();
 if(!vm)return 3;
 be_set_obs_hook(vm,limit);
 int rc=be_loadstring(vm,argv[1]);
 if(!rc)rc=be_pcall(vm,0);
 printf("rc=%d ticks=%d\n",rc,ticks);
 int ok=!strcmp(argv[2],"limit")?rc==BE_EXIT&&ticks==16:
  !strcmp(argv[2],"deny")?rc!=0&&rc!=BE_EXIT:
  !rc&&be_toint(vm,-1)==3410;
 be_vm_delete(vm);
 return !ok;
}
