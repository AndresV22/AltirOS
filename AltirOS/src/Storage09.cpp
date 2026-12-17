#include "Storage09.h"
#include <esp_partition.h>
#include <esp_spiffs.h>
#include <esp_attr.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
namespace fs09 {
RTC_DATA_ATTR Report report;
bool requested=false;
static const char label[]="spiffs";
static const char pending[]="/altir/altir09.tmp";
static const char active[]="/altir/altir09.id";
static const char marker[]="AltirOS storage v1\n";
enum Record{Missing,Match,Conflict};
static Record readMarker(const char* path){
 FILE* file=fopen(path,"rb");
 if(!file)return errno==ENOENT?Missing:Conflict;
 char buf[sizeof(marker)]={};
 size_t n=fread(buf,1,sizeof(buf),file);
 bool valid=n==sizeof(marker)-1&&!ferror(file)&&!memcmp(buf,marker,n);
 fclose(file);return valid?Match:Conflict;
}
static bool mount(){
 esp_vfs_spiffs_conf_t c={};
 c.base_path="/altir";c.partition_label=label;c.max_files=2;c.format_if_mount_failed=false;
 return esp_vfs_spiffs_register(&c)==ESP_OK;
}
static bool stats(){
 size_t total=0,used=0;
 if(esp_spiffs_info(label,&total,&used)!=ESP_OK||!total||used>total)return false;
 report.total=total;report.used=used;
 // Reserve at least 25 percent of reported capacity for collection and staging.
 report.budget=used<total*3/4?total*3/4-used:0;
 return true;
}
static Status probe(bool test){
 auto current=readMarker(active);
 if(current==Match)return Verified;
 if(current==Conflict)return Protected;
 auto stage=readMarker(pending);
 if(stage==Conflict)return Protected;
 if(!test)return Ready;
 if(stage==Missing){
  if(report.budget<8192)return NoSpace;
  // Only this service uses the mount, while the portal is closed.
  FILE* f=fopen(pending,"wb");
  if(!f)return IoError;
  bool ok=fwrite(marker,1,sizeof(marker)-1,f)==sizeof(marker)-1;
  if(fclose(f)!=0||!ok||readMarker(pending)!=Match)return IoError;
 }
 if(rename(pending,active)!=0)return IoError;
 if(esp_vfs_spiffs_unregister(label)!=ESP_OK||!mount()||readMarker(active)!=Match)return IoError;
 return stage==Match?Recovered:Verified;
}
void inspect(bool test){
 report={WrongLayout,0,0,0};
 auto part=esp_partition_find_first(ESP_PARTITION_TYPE_DATA,ESP_PARTITION_SUBTYPE_DATA_SPIFFS,label);
 if(!part||part->address!=0x310000||part->size!=0xe0000||part->encrypted)return;
 if(!mount()){
  // A failed mount alone NEVER permits formatting.
  uint8_t buf[1024];
  for(size_t off=0;off<part->size;off+=sizeof(buf)){
   if(esp_partition_read(part,off,buf,sizeof(buf))!=ESP_OK){report.status=IoError;return;}
   for(auto b:buf)if(b!=0xff){report.status=Protected;return;}
  }
  if(!test){report.status=Blank;return;}
  if(esp_spiffs_format(label)!=ESP_OK||!mount()){report.status=IoError;return;}
 }
 report.status=stats()?probe(test):IoError;
 if(esp_spiffs_mounted(label)){
  if(test&&!stats())report.status=IoError;
  if(esp_vfs_spiffs_unregister(label)!=ESP_OK)report.status=IoError;
 }
}
}

#include "Manager092.h"
#include "Plugin091.h"
#include <Preferences.h>
#include <stdlib.h>
namespace manager092 {
RTC_DATA_ATTR Catalog catalog;
void load(){
 catalog={};
 Preferences n;
 if(!n.begin("altir02",true))return;
 Catalog c{};
 if(n.getBytesLength("plugins92")==sizeof(c)&&n.getBytes("plugins92",&c,sizeof(c))==sizeof(c)&&c.active<=8){
  bool ok=true;
  for(auto &s:c.slots){
   if(s.id[15]||s.size>8192||s.bank>1||s.invert>1)ok=false;
   for(int j=0;j<16&&s.id[j];j++){
    char x=s.id[j];if(!(x>='a'&&x<='z')&&!(x>='0'&&x<='9')&&x!='-')ok=false;
   }
  }
  if(ok)catalog=c;
 }
 n.end();
}
static bool save(const Catalog &c){
 Preferences n;
 if(!n.begin("altir02",false))return false;
 bool ok=n.putBytes("plugins92",&c,sizeof(c))==sizeof(c);
 n.end();if(ok)catalog=c;return ok;
}
bool disable(){
 if(!catalog.active)return true;
 Catalog c=catalog;c.active=0;return save(c);
}
static bool openFS(){
 auto part=esp_partition_find_first(ESP_PARTITION_TYPE_DATA,ESP_PARTITION_SUBTYPE_DATA_SPIFFS,fs09::label);
 return part&&part->address==0x310000&&part->size==0xe0000&&!part->encrypted&&fs09::mount();
}
struct Close {~Close(){esp_vfs_spiffs_unregister(fs09::label);}};
static void path(char *p,int i,int bank){snprintf(p,32,"/altir/os92_%d%d.altiro",i,bank);}
static bool matches(const char *name,const Slot &s,uint8_t *b){
 FILE *f=fopen(name,"rb");if(!f)return false;
 bool ok=fread(b,1,s.size,f)==s.size&&fgetc(f)==EOF&&!ferror(f);
 fclose(f);
 return ok&&plugin091::valid(b,s.size)&&!memcmp(b+16,s.id,16)&&!memcmp(b+11,s.version,3);
}
uint8_t *read(int i){
 if(i<0||i>=8||!catalog.slots[i].size||!openFS())return nullptr;
 Close guard;
 auto &s=catalog.slots[i];char name[32];path(name,i,s.bank);
 auto b=(uint8_t*)malloc(s.size);
 if(b&&matches(name,s,b))return b;
 free(b);return nullptr;
}
const char *command(uint8_t *b,size_t n){
 const char *err="Error de almacenamiento. Revisa Sistema > Archivos.";
 Catalog c=catalog;
 if(n==2&&b[1]<'8'&&b[1]>='0'){
  int i=b[1]-'0';auto &s=c.slots[i];
  if(!s.size)return "Ranura vacía.";
  if(*b=='A'){
   auto p=read(i);if(!p)return err;free(p);c.active=i+1;
  }else if(*b=='D')c.active=0;
  else if(*b=='I')s.invert^=1;
  else if(*b=='X'){
   if(!openFS())return err;
   Close guard;char name[32];path(name,i,s.bank);
   if(c.active==i+1)c.active=0;
   s={};if(!save(c))return err;
   return remove(name)==0?"OK":"Retirado del catálogo. No se pudo borrar el archivo.";
  }else return "Acción inválida.";
  return save(c)?"OK":err;
 }
 if(!plugin091::valid(b,n))return "Paquete inválido o incompatible.";
 int i=-1;
 for(int j=0;j<8;j++){
  if(!strcmp(c.slots[j].id,(char*)b+16)){i=j;break;}
  if(i<0&&!c.slots[j].size)i=j;
 }
 if(i<0)return "Límite de ocho esferas.";
 auto &s=c.slots[i];bool update=s.size;
 if(update&&memcmp(s.version,b+11,3)>=0)return "La actualización requiere una versión superior.";
 fs09::inspect(false);
 if(fs09::report.status!=fs09::Verified)return "En el reloj abre Sistema > Archivos y verifica la memoria.";
 if(fs09::report.budget<n+8192)return "Espacio insuficiente.";
 if(!openFS())return err;
 Close guard;
 char old[32],name[32];path(old,i,s.bank);s.bank^=1;path(name,i,s.bank);
 memcpy(s.id,b+16,16);memcpy(s.version,b+11,3);s.size=n;
 FILE *f=fopen(name,"rb");
 if(f){fclose(f);return "Destino ocupado. Se conservó el archivo.";}
 if(errno!=ENOENT)return err;
 f=fopen(name,"wb");if(!f)return err;
 bool ok=fwrite(b,1,n,f)==n;
 if(fclose(f)||!ok||!matches(name,s,b)||!save(c)){remove(name);return err;}
 if(update)remove(old);
 return "OK";
}
}
