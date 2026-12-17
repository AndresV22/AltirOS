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
#include <psa/crypto.h>
#include "Factory94.h"
#if ALTIR_PREINSTALL
#include <miniz.h>
#endif
namespace manager092 {
Catalog catalog{};
RTC_DATA_ATTR uint16_t counts94[physicalSlots];
#include "Hashes94.h"
static bool approved(const uint8_t *p,size_t n){
 if(n<44||n>65535||memcmp(p,"ALTR\2\3",6)||!p[14]||p[14]>4)return false;
 return psa_crypto_init()==PSA_SUCCESS&&psa_hash_compare(PSA_ALG_SHA_256,p,n,hashes94[p[14]-1],32)==PSA_SUCCESS;
}
static bool openFS(){
 auto part=esp_partition_find_first(ESP_PARTITION_TYPE_DATA,ESP_PARTITION_SUBTYPE_DATA_SPIFFS,fs09::label);
 return part&&part->address==0x310000&&part->size==0xe0000&&!part->encrypted&&fs09::mount();
}
struct Close {~Close(){esp_vfs_spiffs_unregister(fs09::label);}};
#include "Index94.h"
static void path(char *p,int i,int bank){snprintf(p,32,"/altir/os92_%d%d.altiro",i,bank);}
static bool matches(const char *name,const Slot &s,uint8_t *b){
 FILE *f=fopen(name,"rb");if(!f)return false;
 bool ok=fread(b,1,s.size,f)==s.size&&fgetc(f)==EOF&&!ferror(f);
 fclose(f);
 return ok&&(s.module()?approved(b,s.size):(plugin091::valid(b,s.size)&&s.app()==(b[5]==2)))&&s.counter()==(b[15]==129)&&!memcmp(b+16,s.id,16)&&!memcmp(b+11,s.version,3);
}
uint8_t *read(int i){
 if(i<0||i>=catalog.length||!catalog.slots[i].size||!openFS())return nullptr;
 Close guard;
 auto &s=catalog.slots[i];char name[32];path(name,i,s.bank);
 auto b=(uint8_t*)malloc(s.size);
 if(b&&matches(name,s,b))return b;
 free(b);return nullptr;
}
static const char *err="Error de almacenamiento. Revisa Sistema > Archivos.";
const char *action(char op,int i){
 if(blocked||i<0||i>=catalog.length)return err;
 Slot s=catalog.slots[i];int active=catalog.active;
  if(!s.size)return "Ranura vacía.";
  if(s.app()&&(op=='A'||op=='D')){
   if(op=='A')s.flags&=~4;else s.flags|=4;
  }else if(op=='S'&&s.counter())s.flags^=16;
  else if(op=='A'){
   auto p=read(i);if(!p)return err;free(p);active=i+1;
  }else if(op=='D'&&active==i+1)active=0;
  else if(op=='I'&&!s.module())s.flags^=1;
  else if(op=='X'){
   if(!openFS())return err;
   Close guard;char name[32];path(name,i,s.bank);
   if(active==i+1)active=0;
   s={};if(!commit(i,s,active))return err;
   return remove(name)==0?"OK":"Retirado del catálogo. No se pudo borrar el archivo.";
  }else return "Acción inválida.";
  if(op=='A'&&!s.app())return activate(active)?"OK":err;
  if(op=='D'&&!s.app())return disable()?"OK":err;
  if(!openFS())return err;
  Close guard;return commit(i,s,active)?"OK":err;
}
static const char *install(uint8_t *b,size_t n,bool factory){
 if(blocked)return err;
 if(n>=2&&n<=6){
  int i=0;for(size_t j=1;j<n;j++){
   if(b[j]<'0'||b[j]>'9')return err;
   i=i*10+b[j]-'0';
  }
  return action(b[0],i);
 }
 bool bundle=approved(b,n);
 if(!bundle&&!plugin091::valid(b,n))return "Paquete inválido o incompatible.";
 int i=-1;
 for(int j=0;j<catalog.length;j++){
  if(!strcmp(catalog.slots[j].id,(char*)b+16)){i=j;break;}
  if(i<0&&!catalog.slots[j].size)i=j;
 }
 if(i<0)i=catalog.length;
 if(!reserve(i+1))return "Sin recursos para ampliar el catálogo.";
 Slot s=i==catalog.length?Slot{}:catalog.slots[i];bool update=s.size;
 if(update&&(bool(s.module())!=bundle||s.app()!=(b[5]>=2)||s.counter()!=(b[15]==129)))return "Tipo de paquete incompatible.";
 if(!update)s.flags=bundle?(factory?38:34):b[5]==2?(b[15]==129?10:2):0;
 if(update&&memcmp(s.version,b+11,3)>=0)return "La actualización requiere una versión superior.";
 fs09::inspect(false);
 if(fs09::report.status!=fs09::Verified)return "En el reloj abre Sistema > Archivos y verifica la memoria.";
 if(available(fs09::report.budget)<n)return "Espacio insuficiente.";
 if(!openFS())return err;
 Close guard;
 char old[32],name[32];path(old,i,s.bank);s.bank^=1;path(name,i,s.bank);
 memcpy(s.id,b+16,16);memcpy(s.version,b+11,3);s.size=n;
 FILE *f=fopen(name,"rb");
 if(f){fclose(f);return "Destino ocupado. Se conservó el archivo.";}
 if(errno!=ENOENT)return err;
 f=fopen(name,"wb");if(!f)return err;
 bool ok=fwrite(b,1,n,f)==n;
 int seed=bundle?1<<b[14]:!strcmp(s.id,"cumbre")&&!s.app()?32:0;
 int active=factory&&seed==32&&!catalog.active?i+1:catalog.active;
 if(fclose(f)||!ok||!matches(name,s,b)||!commit(i,s,active,seed)){remove(name);return err;}
 if(update)remove(old);else counts94[i]=0;
 return "OK";
}
}
namespace manager092 {
const char *command(uint8_t *b,size_t n){return install(b,n,false);}
#if ALTIR_PREINSTALL
struct Seed94 {const uint8_t *data;size_t packed,bytes;};
#include "FactoryData94.h"
#endif
void provision(){
#if ALTIR_PREINSTALL
 // Los bits 1 a 5 persisten incluso al desinstalar. Nunca reactivar en un reinicio.
 if(blocked||(index94.version&62)==62)return;
 fs09::inspect(false);
 if(fs09::report.status==fs09::Blank)fs09::inspect(true);
 if(fs09::report.status!=fs09::Verified)return;
 for(int i=0;i<5;i++){
  int bit=2<<i;
  if(index94.version&bit)continue;
  const auto &seed=seeds94[i];
  uint8_t *buf=(uint8_t*)malloc(seed.bytes);
  if(!buf)break;
  if(tinfl_decompress_mem_to_mem(buf,seed.bytes,seed.data,seed.packed,TINFL_FLAG_PARSE_ZLIB_HEADER)==seed.bytes&&(i==4?plugin091::valid(buf,seed.bytes):approved(buf,seed.bytes))){
   bool exists=false;
   for(int j=0;j<catalog.length;j++)if(!strcmp(catalog.slots[j].id,(char*)buf+16)){
    exists=true;
    if(openFS()){Close guard;commit(j,catalog.slots[j],i==4&&!catalog.active&&!catalog.slots[j].app()?j+1:catalog.active,bit);}
    break;
   }
   if(!exists)install(buf,seed.bytes,true);
  }
  free(buf);
 }
 fs09::inspect(false);
#endif
}
}
