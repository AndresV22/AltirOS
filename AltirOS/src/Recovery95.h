#pragma once
// Solo reconoce nombres canónicos reservados para los dos bancos de AltirOS.
static int fileSlot95(const char *name,int &bank){
 if(strncmp(name,"os92_",5))return -1;
 const char *p=name+5;int v=0;
 while(*p>='0'&&*p<='9'){
  if(p-name>=10)return -1;
  v=v*10+*p++-'0';
 }
 if(p-name<7||strcmp(p,".altiro")||v/10>=physicalSlots||v%10>1)return -1;
 char canonical[32];bank=v%10;path(canonical,v/10,bank);
 return !strcmp(name,strrchr(canonical,'/')?strrchr(canonical,'/')+1:canonical)?v/10:-1;
}
// Cerrar el directorio antes de borrar. Un recorrido incompleto nunca autoriza la limpieza.
static int scan95(uint8_t *bits){
 DIR *dir=opendir("/altir");if(!dir)return -1;
 int n=0;
 for(;;){
  errno=0;auto item=readdir(dir);
  if(!item){if(errno)n=-1;break;}
  int bank=0,i=fileSlot95(item->d_name,bank);
  if(i<0||(i<catalog.length&&catalog.slots[i].size&&catalog.slots[i].bank==bank))continue;
  int k=2*i+bank;
  if(bits)bits[k/8]|=1u<<(k%8);
  n++;
 }
 return closedir(dir)?-1:n;
}
// Si falta la clave de publicación, no sustituir un catálogo existente por uno vacío o antiguo.
static bool cleanStart95(bool legacy){
 if(!openFS()){
  fs09::inspect(false);
  return fs09::report.status==fs09::Blank&&!legacy;
 }
 Close guard;
 for(int bank=0;bank<2;bank++){
  FILE *f=fopen(indexPath(bank),"rb");
  if(f){fclose(f);return false;}
  if(errno!=ENOENT)return false;
 }
 return legacy||scan95(nullptr)==0;
}
int orphans95(bool erase){
 if(blocked||!openFS())return -1;
 Close guard;
 if(fs09::readMarker(fs09::active)!=fs09::Match)return -1;
 uint8_t bits[(2*physicalSlots+7)/8]={};
 int n=scan95(bits);
 if(!erase||n<=0)return n;
 for(int k=0;k<2*physicalSlots;k++)if(bits[k/8]&(1u<<(k%8))){
  char name[32];path(name,k/2,k%2);
  if(remove(name))return -1;
 }
 return n;
}
// Publica el cambio colectivo en una sola transacción.
bool retire95(bool all){
 if(blocked||!openFS())return false;
 bool ok=false;
 {
  Close guard;
  if(fs09::readMarker(fs09::active)!=fs09::Match)return false;
  if(all){
   catalog.length=0;index94.version=1;
   ok=commit(0,Slot{},0);
  }else{
   for(int i=0;i<catalog.length;i++)if(catalog.slots[i].app())catalog.slots[i].flags|=4;
   ok=commit(0,catalog.slots[0],0);
  }
 }
 if(!ok){load(true);return false;}
 if(all){
  memset(counts94,0,sizeof counts94);
  if(orphans95(true)<0)return false;
 }
 return true;
}
