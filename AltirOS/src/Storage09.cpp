// Manage SPIFFS, the catalog, and dual-bank installation.
#include "Storage09.h"
#include "Package98.h"
#include <esp_partition.h>
#include <esp_spiffs.h>
#include <esp_attr.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <dirent.h>
#include <initializer_list>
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
// Check the entire file against the hash for its module and format.
static bool approved(const uint8_t *p,size_t n){
 if(n<44||n>65535||memcmp(p,"ALTR",4)||(p[4]!=2&&p[4]!=3)||p[5]!=3||!p[14]||p[14]>4)return false;
 return psa_crypto_init()==PSA_SUCCESS&&psa_hash_compare(PSA_ALG_SHA_256,p,n,hashes94[p[14]-1+(p[4]==3?4:0)],32)==PSA_SUCCESS;
}
static bool openFS(){
 auto part=esp_partition_find_first(ESP_PARTITION_TYPE_DATA,ESP_PARTITION_SUBTYPE_DATA_SPIFFS,fs09::label);
 return part&&part->address==0x310000&&part->size==0xe0000&&!part->encrypted&&fs09::mount();
}
struct Close {~Close(){esp_vfs_spiffs_unregister(fs09::label);}};
#include "Index94.h"
static void path(char *p,int i,int bank){snprintf(p,32,"/altir/os92_%d%d.altiro",i,bank);}
#include "Recovery95.h"
static void forgetSettings103(const char *id){
 Preferences prefs;
 if(prefs.begin("altir103",false)){
  if(prefs.isKey(id))prefs.remove(id);
  prefs.end();
 }
}
static bool matches(const char *name,const Slot &s,uint8_t *b){
 FILE *f=fopen(name,"rb");if(!f)return false;
 bool ok=fread(b,1,s.size,f)==s.size&&fgetc(f)==EOF&&!ferror(f);
 fclose(f);
 if(s.multi())return ok&&package98::valid(b,s.size)&&s.apps()==b[14]&&s.faces()==b[15]&&!memcmp(b+16,s.id,16)&&!memcmp(b+11,s.version,3);
 return ok&&(s.module()?approved(b,s.size):(plugin091::valid(b,s.size)&&s.app()==(b[5]==2||b[5]==4)&&s.combined()==(b[5]==4)))&&s.counter()==(b[15]==129)&&!memcmp(b+16,s.id,16)&&!memcmp(b+11,s.version,3);
}
// Return a validated copy of slot i. The caller must free it.
uint8_t *read(int i){
 if(i<0||i>=catalog.length||!catalog.slots[i].size||!openFS())return nullptr;
 Close guard;
 auto &s=catalog.slots[i];char name[32];path(name,i,s.bank);
 auto b=(uint8_t*)malloc(s.size);
 if(b&&matches(name,s,b))return b;
 free(b);return nullptr;
}
static const char *err="Error de almacenamiento. Revisa Sistema > Archivos.";
const char *action(char op,int i,int value){
 if(blocked||i<0||i>=catalog.length)return err;
 Slot s=catalog.slots[i];int active=catalog.active;
  if(!s.size)return "Ranura vacía.";
  if(op=='F'){
   if(safe95||!s.selectable()||value<0||value>=s.faces())return err;
   auto data=read(i);if(!data)return err;free(data);
   if(s.multi()&&s.selected()!=value){
    s.options=(s.options&252)|value;
    if(!openFS())return err;
    Close guard;return commit(i,s,i+1)?"OK":err;
   }
   return activate(i+1)?"OK":err;
  }
  if((op=='A'&&s.enabled())||(op=='D'&&!s.enabled()))return "OK";
  if(op=='A'){
   auto p=read(i);if(!p)return "No se pudo validar la aplicación.";free(p);
  }
  if(op=='A'||op=='D'){
   if(op=='A')s.flags&=~4;else{s.flags|=4;if(active==i+1)active=0;}
  }else if(op=='P'&&s.multi()&&value>=0&&value<=63){
   if(value==(s.options>>2))return "OK";
   s.options=(value<<2)|s.selected();
  }else if(op=='S'&&s.counter())s.flags^=16;
  else if(op=='I'&&!s.module())s.flags^=1;
  else if(op=='X'){
   if(!openFS())return err;
   Close guard;char name[32];path(name,i,s.bank);
   if(active==i+1)active=0;
   const Slot removed=s;
   s={};if(!commit(i,s,active))return err;
   if(removed.multi())forgetSettings103(removed.id);
   return (remove(name)==0||errno==ENOENT)?"OK":"Retirado del catálogo. No se pudo borrar el archivo.";
  }else return "Acción inválida.";
  if(!openFS())return err;
  Close guard;return commit(i,s,active)?"OK":err;
}
// Reuse the mutable input buffer to verify the write.
static const char *install(uint8_t *b,size_t n,bool factory){
 if(blocked)return err;
 if(n>=2&&n<=6){
  int i=0;for(size_t j=1;j<n;j++){
   if(b[j]<'0'||b[j]>'9')return err;
   i=i*10+b[j]-'0';
  }
  return action(b[0],i);
 }
 if(n<44||n>65535||memcmp(b,"ALTR",4))return "Cabecera o tamaño inválido.";
 if(b[8]||b[9]>9||(b[9]==9&&b[10]>10))return "El paquete necesita una versión posterior de AltirOS.";
 if(b[4]!=1&&b[4]!=2&&b[4]!=3)return "Formato desconocido.";
 if(b[4]==1){
  if(n>8192)return "El formato 1 admite hasta 8 KiB.";
  if(b[6]&~(b[9]==9&&b[10]>=7?15:7))return "Permisos no admitidos.";
  uint32_t sum=plugin091::crc(b,n-4);
  if(memcmp(&sum,b+n-4,4))return "CRC incorrecto. Descarga el archivo de nuevo.";
 }
 bool bundle=approved(b,n);
 bool multi=b[4]==3&&!bundle;
 if(!bundle&&(b[4]==2||(b[4]==3&&b[5]==3)))return "El módulo no coincide con la huella de este firmware.";
 if(!bundle&&!(b[4]==3?package98::valid(b,n):plugin091::valid(b,n)))return "Revisa los límites de dibujo, eventos y permisos.";
 int i=-1;
 for(int j=0;j<catalog.length;j++){
  if(!strcmp(catalog.slots[j].id,(char*)b+16)){i=j;break;}
  if(i<0&&!catalog.slots[j].size)i=j;
 }
 if(i<0)i=catalog.length;
 if(!reserve(i+1))return "Sin recursos para ampliar el catálogo.";
 Slot s=i==catalog.length?Slot{}:catalog.slots[i];bool update=s.size;
 // Preserve the Cumbre slot, selection, and inversion when moving from V1 to V3.
 bool migrate=update&&!s.multi()&&!s.app()&&multi&&!strcmp(s.id,"cumbre")&&b[14]==0&&b[15]==1;
 if(migrate){
  auto prev=read(i);if(!prev)return err;
  const auto part=package98::part(b,n,false,0);
  bool identical=part.data&&part.size==s.size&&!memcmp(part.data,prev,s.size);
  free(prev);if(!identical)return "La esfera anterior necesita una migración manual.";
 }
 if(update&&s.multi()!=multi&&!migrate)return "Formato incompatible.";
 if(multi){
  if(update&&!migrate){
   if(s.apps()!=b[14]||s.faces()>b[15])return "Componentes incompatibles.";
   auto prev=read(i);if(!prev)return err;
   bool same=true;
   for(int j=0;j<s.apps()+s.faces();j++)
    if(memcmp(prev+package98::read16(prev+33+6*j)+16,b+package98::read16(b+33+6*j)+16,16))same=false;
   free(prev);if(!same)return "Componentes incompatibles.";
   s.flags=(s.flags&~96)|(b[15]<<5);
  }else{s.flags=(s.flags&5)|130|(b[14]<<3)|(b[15]<<5);s.options=b[32]<<2;}
 }else if(update&&(s.combined()!=(b[5]==4)||bool(s.module())!=bundle||s.app()!=(b[5]>=2)||s.counter()!=(b[15]==129)))return "Tipo de paquete incompatible.";
 if(!update&&!multi)s.flags=bundle?(factory?38:34):b[5]==4?66:b[5]==2?(b[15]==129?10:2):0;
 if(update&&memcmp(s.version,b+11,3)>=0)return "La actualización requiere una versión superior.";
 fs09::inspect(false);
 if(fs09::report.status!=fs09::Verified)return "En el reloj abre Sistema > Archivos y verifica la memoria.";
 if(available(fs09::report.budget)<n)return "Espacio insuficiente.";
 if(!openFS())return err;
 Close guard;
 char old[32],name[32];path(old,i,s.bank);s.bank^=1;path(name,i,s.bank);
 memcpy(s.id,b+16,16);memcpy(s.version,b+11,3);s.size=n;
 FILE *f=fopen(name,"rb");
 if(f){fclose(f);return "Banco ocupado. Usa Recuperación > Limpiar restos.";}
 if(errno!=ENOENT)return err;
 f=fopen(name,"wb");if(!f)return err;
 bool ok=fwrite(b,1,n,f)==n;
 int seed=bundle?1<<b[14]:!strcmp(s.id,"cumbre")&&s.faces()==1?32:0;
 int active=factory&&!update&&seed==32&&!catalog.active?i+1:catalog.active;
 if(fclose(f)||!ok||!matches(name,s,b)||!commit(i,s,active,seed)){remove(name);return err;}
 if(update)remove(old);
 else{
  counts94[i]=0;
  if(multi)forgetSettings103(s.id);
 }
 return "OK";
}
}
namespace manager092 {
// Open tabs may refer to slots that have since been reused.
const char *webCommand95(uint8_t *b,size_t n){
 if(n>=44)return install(b,n,false);
 const char *stale="El catálogo cambió. Recarga Plugins.";
 if(blocked||n<3||!strchr("ADXISP",b[0])||!b[0])return stale;
 size_t j=1;int i=0;
 while(j<n&&b[j]>='0'&&b[j]<='9'){
  i=i*10+b[j++]-'0';if(i>=catalog.length)return stale;
 }
 if(j==1||j>=n||b[j++]!=':')return stale;
 auto &s=catalog.slots[i];if(!s.size)return stale;
 int value=0;
 if(b[0]=='P'){
  if(n<3||b[n-3]!='='||b[n-2]<'0'||b[n-2]>'9'||b[n-1]<'0'||b[n-1]>'9')return stale;
  value=10*(b[n-2]-'0')+b[n-1]-'0';n-=3;if(j>=n)return stale;
 }
 char token[32];
 int len=snprintf(token,sizeof token,"%s@%u.%u.%u",s.id,unsigned(s.version[0]),unsigned(s.version[1]),unsigned(s.version[2]));
 if(len<0||size_t(len)>=sizeof token||n-j!=size_t(len)||memcmp(b+j,token,len))return stale;
 return action(b[0],i,value);
}
const char *command(uint8_t *b,size_t n){return install(b,n,false);}
#if ALTIR_PREINSTALL
struct Seed94 {const uint8_t *data;size_t packed,bytes;};
#include "FactoryData94.h"
#endif
bool factoryReady95(){
 for(auto name:{"mascota","astro","18-sep","tarot","cumbre"}){
  bool found=false;
  for(int i=0;i<catalog.length;i++){
   const auto &s=catalog.slots[i];
   if(s.size&&!strcmp(name,s.id)&&(s.module()||(s.faces()==1&&!strcmp(name,"cumbre")))){
    auto p=read(i);if(p){free(p);found=true;}break;
   }
  }
  if(!found)return false;
 }
 return true;
}
// Set missing only for an explicit restore of deleted packages.
void provision(bool missing){
#if ALTIR_PREINSTALL
 // Bits 1–5 survive removal. Never reactivate packages on reboot.
 if(blocked)return;
 // Migrate only installed legacy packages.
 // Scan once. Official V2 modules use version 1.0.0.
 unsigned pending=0;
 for(int j=0;j<catalog.length;j++){
  const auto &s=catalog.slots[j];
  if(!s.size||s.version[0]!=1)continue;
  switch(s.module()){
   case 1:pending|=2;break;
   case 4:pending|=4;break;
   case 5:pending|=8;break;
   case 16:pending|=16;break;
   default:if(!s.app()&&!strcmp(s.id,"cumbre"))pending|=32;
  }
 }
 if(!missing&&!pending&&(index94.version&62)==62)return;
 fs09::inspect(false);
 if(fs09::report.status==fs09::Blank)fs09::inspect(true);
 if(fs09::report.status!=fs09::Verified)return;
 for(int i=0;i<5;i++){
  int bit=2<<i;
  if(!missing&&(index94.version&bit)&&!(pending&bit))continue;
  const auto &seed=seeds94[i];
  uint8_t *buf=(uint8_t*)malloc(seed.bytes);
  if(!buf)break;
  if(tinfl_decompress_mem_to_mem(buf,seed.bytes,seed.data,seed.packed,TINFL_FLAG_PARSE_ZLIB_HEADER)==seed.bytes&&(i==4?package98::valid(buf,seed.bytes):approved(buf,seed.bytes))){
   bool exists=false;
   for(int j=0;j<catalog.length;j++)if(!strcmp(catalog.slots[j].id,(char*)buf+16)){
    exists=true;
    const auto &s=catalog.slots[j];
    if(pending&bit){
     // Publish the bit only when the new copy is committed.
     // Keep the old package for the next boot if installation fails.
     install(buf,seed.bytes,true);
     break;
    }
    if(!(index94.version&bit)&&openFS()){Close guard;commit(j,catalog.slots[j],i==4&&!catalog.active&&catalog.slots[j].selectable()?j+1:catalog.active,bit);}
    break;
   }
   if(!exists&&(missing||!(index94.version&bit)))install(buf,seed.bytes,true);
  }
  free(buf);
 }
 fs09::inspect(false);
#endif
}
}
namespace manager092 {
// Requires both confirmations. Keep the empty index and volume marker.
bool reset95(){
 if(!retire95(true))return false;
 Preferences n;if(!n.begin("altir02",false))return false;
 bool ok=true;
 for(auto key:{"state","lang99","prefs03","schedule04","daily05","look08","weather92","profile06","run081","plugins92","cumbre091","apKey061"})
  if(n.isKey(key)&&!n.remove(key))ok=false;
 n.end();return ok;
}
}
