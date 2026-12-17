// Ensayos idénticos en el host y el dispositivo. No interpreta datos del puerto.
#include "berry.h"
#include "quota.h"
#include <string.h>
#include <stdio.h>
#define NORMAL "var v=0 var i=0 while i<144 v=(v*17+i*37+4200)%10007 i=i+1 end return v"
static const struct Case96{const char *name,*source;int expected;} cases[]={
 {"normal",NORMAL,BE_OK},
 {"bucle","while true end",BE_EXIT},
 {"captura","try while true end except .. return 0 end",BE_EXIT},
 {"recursion","def f() return 1+f() end return f()",BE_EXCEPTION},
 {"os","import os",BE_EXCEPTION},{"sys","import sys",BE_EXCEPTION},
 {"sintaxis","var =",BE_EXCEPTION},
 {"open","return open",BE_EXCEPTION},{"compile","return compile",BE_EXCEPTION},
 {"input","return input",BE_EXCEPTION},{"print","return print",BE_EXCEPTION},
 {"memoria","var a=[] while true a.push(bytes(-2048)) end",BE_MALLOC_FAIL},
 {"recuperacion",NORMAL,BE_OK}
};
static int ticks;
static void limit(bvm *vm,int event,...){
 if(event==BE_OBS_VM_HEARTBEAT && ++ticks>=16)be_exit(vm,1);
}
int count96(void){return sizeof cases/sizeof cases[0];}
int test96(int i,char *line){
 const struct Case96 *c=cases+i;
 ticks=0;peak96=used96;denied96=0;
 bvm *vm=be_vm_new();
 if(!vm){strcpy(line,"ERROR VM");return 0;}
 be_set_obs_hook(vm,limit);
 int rc=be_loadstring(vm,c->source);
 if(!rc)rc=be_pcall(vm,0);
 int ok=rc==c->expected && (rc!=BE_EXIT||ticks==16) &&
  (rc!=BE_OK||be_toint(vm,-1)==3410) &&
  (rc!=BE_MALLOC_FAIL||denied96>0);
 be_vm_delete(vm);
 ok=ok&&!used96&&peak96>0&&peak96<=32768;
 snprintf(line,120,"SEC96,%s,%d,%d,%d,%u,%u,%d",c->name,ok,rc,ticks,(unsigned)peak96,(unsigned)used96,denied96);
 return ok;
}
#ifndef ARDUINO
int main(void){
 char s[120];int ok=1;
 for(int i=0;i<count96();i++){ok&=test96(i,s);puts(s);fflush(stdout);}
 return !ok;
}
#endif
