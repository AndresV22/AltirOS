// Local NVS and SPIFFS test doubles.
#include <stdint.h>
#include <cassert>
#include <cstring>
bool reject=false;
#include <string>
#include <map>
#include <vector>
#include <fstream>
std::map<std::string,std::vector<uint8_t>> prefs;
struct Preferences{
 bool isKey(const char *key){return prefs.count(key);}
 bool remove(const char *key){return prefs.erase(key);}
 bool begin(const char*,bool){return true;}
 size_t putBytes(const char*k,const void*p,size_t n){
  if(reject)return 0;
  auto first=(const uint8_t*)p;prefs[k].assign(first,first+n);return n;
 }
 size_t getBytesLength(const char*k){return isKey(k)?prefs[k].size():0;}
 size_t getBytes(const char*k,void*p,size_t n){
  if(getBytesLength(k)!=n)return 0;
  memcpy(p,prefs[k].data(),n);return n;
 }
 void end(){}
};
#include <unistd.h>
#define RTC_DATA_ATTR
enum {ESP_OK, ESP_PARTITION_TYPE_DATA, ESP_PARTITION_SUBTYPE_DATA_SPIFFS};
struct Part{size_t address=0x310000,size=0xe0000;bool encrypted=false;} part;
struct esp_vfs_spiffs_conf_t{const char *base_path,*partition_label;int max_files;bool format_if_mount_failed;};
bool foreign=false,ready=false,mounted=false,fail=false;
int formats=0,used=0;
Part* esp_partition_find_first(int,int,const char*){return &part;}
int esp_partition_read(Part*,size_t off,void* b,size_t n){
 memset(b,255,n);if(foreign&&off+n==part.size)((char*)b)[n-1]=1;return fail;
}
int esp_vfs_spiffs_register(esp_vfs_spiffs_conf_t *c){assert(!c->format_if_mount_failed&&!mounted);mounted=ready;return !mounted;}
int esp_vfs_spiffs_unregister(const char*){assert(mounted);mounted=false;return 0;}
bool esp_spiffs_mounted(const char*){return mounted;}
int esp_spiffs_info(const char*,size_t*t,size_t*u){assert(mounted);*t=800*1024;*u=used;return 0;}
int esp_spiffs_format(const char*){assert(!foreign&&!fail);formats++;ready=true;return 0;}
#ifdef __APPLE__
#include <CommonCrypto/CommonDigest.h>
#else
#include <openssl/sha.h>
#define CC_SHA256 SHA256
#endif
#define PSA_SUCCESS 0
#define PSA_ALG_SHA_256 0
int psa_crypto_init(){return 0;}
int psa_hash_compare(int,const uint8_t*p,size_t n,const uint8_t*d,int){uint8_t out[32]; CC_SHA256(p,n,out);return memcmp(out,d,32);}
#include <zlib.h>
#define TINFL_FLAG_PARSE_ZLIB_HEADER 1
size_t tinfl_decompress_mem_to_mem(uint8_t*p,size_t n,const uint8_t*s,size_t l,int){unsigned long cap=n;return uncompress(p,&cap,s,l)==Z_OK?cap:0;}
#include <dirent.h>
#include <sys/stat.h>
#include <cerrno>
static bool failScan=false;
static dirent *nextEntry95(DIR *d){
 auto e=readdir(d);
 if(!e&&failScan)errno=EIO;
 return e;
}
#define readdir nextEntry95
#include "Storage09.cpp"
#undef readdir

struct {uint32_t day=100;} dataOS;
bool clockOK=true;
#include "Shared103.h"
int main(int argc,char **argv){
 using namespace manager092;
 assert(argc==7);
 load();foreign=true;provision();assert(!formats&&!catalog.length);
 foreign=false;provision();assert(factoryReady95()&&catalog.length==5&&catalog.active==5);
 // Without a published index, leave live files untouched.
 auto meta=prefs["catalog94"];prefs.erase("catalog94");
 load();provision();assert(!healthy()&&!prefs.count("catalog94")&&orphans95(true)<0);
 auto bad=index94;memcpy(&bad,meta.data(),sizeof bad);bad.length=bad.active=0;bad.crc=0;
 prefs["catalog94"]=meta;memcpy(prefs["catalog94"].data(),&bad,sizeof bad);
 load();assert(!healthy()&&orphans95(true)<0);
 prefs["catalog94"]=meta;load();assert(healthy()&&factoryReady95());
 reject=true;assert(!disable()&&catalog.active==5);reject=false;
 auto web=[](std::string cmd){return webCommand95((uint8_t*)cmd.data(),cmd.size());};
 auto token=[](int i){
  auto &s=catalog.slots[i];auto v=s.version;
  return std::to_string(i)+":"+s.id+"@"+std::to_string(v[0])+"."+std::to_string(v[1])+"."+std::to_string(v[2]);
 };
 assert(strcmp(web("X0"),"OK")&&strcmp(web("X0:otro@1.0.0"),"OK"));
 assert(!strcmp(web("A"+token(0)),"OK"));
 // Simulate a read-only destination while preserving the published bank.
 auto target=indexPath(index94.bank^1);
 assert(!remove(target)&&!mkdir(target,0700));
 load();assert(healthy()&&mirrorFailed95);
 assert(!rmdir(target));load();assert(healthy()&&!mirrorFailed95);
 assert(!strcmp(action('X',1),"OK"));
 load();provision();assert(catalog.slots[0].enabled()&&!catalog.slots[1].size);
 provision(true);assert(factoryReady95());
 std::ifstream file(argv[1],std::ios::binary);
 std::string bytes((std::istreambuf_iterator<char>(file)),{});
 assert(bytes.size()>44);
 auto p=(uint8_t*)bytes.data();size_t n=bytes.size();
 used=599*1024;assert(strstr(command(p,n),"Espacio"));used=0;
 p[10]=11;assert(strstr(command(p,n),"posterior"));p[10]=5;
 p[6]|=8;assert(strstr(command(p,n),"Permisos"));p[6]&=7;
 assert(strstr(command(p,n-2),"CRC"));
 auto sign=[&](){uint32_t c=plugin091::crc(p,n-4);memcpy(p+n-4,&c,4);};
 sign();assert(!strcmp(command(p,n),"OK"));
 auto oldToken=token(5);
 ++p[13];sign();reject=true;assert(strcmp(command(p,n),"OK"));reject=false;
 assert(mirrorFailed95);load();assert(!mirrorFailed95);auto previous=read(5);assert(previous&&previous[13]+1==p[13]);free(previous);
 assert(!strcmp(webCommand95(p,n),"OK"));
 assert(strcmp(web("X"+oldToken),"OK")&&catalog.slots[5].size);
 assert(!strcmp(web("X"+token(5)),"OK"));
 // A mixed package uses one slot and preserves its face across restarts.
 std::ifstream mix(argv[2],std::ios::binary);
 bytes.assign(std::istreambuf_iterator<char>(mix),{});
 p=(uint8_t*)bytes.data();n=bytes.size();
 assert(n>44&&plugin091::valid(p,n));
 for(int off:{6,32+8*p[14],32+8*p[14]+4,32+8*p[14]+6,int(bytes.find("return minute"))}){
  p[off]^=1;sign();assert(!plugin091::valid(p,n));p[off]^=1;sign();
 }
 assert(!strcmp(webCommand95(p,n),"OK")&&catalog.length==6);
 assert(catalog.slots[5].enabled()&&catalog.slots[5].selectable()&&catalog.active!=6);
 assert(!strcmp(action('F',5),"OK"));load();
 assert(healthy()&&catalog.active==6);
 assert(!strcmp(action('D',5),"OK")&&!catalog.active&&!catalog.slots[5].selectable());
 assert(strcmp(action('F',5),"OK"));
 assert(!strcmp(action('A',5),"OK")&&!catalog.active);
 assert(!strcmp(action('F',5),"OK")&&!strcmp(action('X',5),"OK")&&!catalog.active);
 // Both standalone faces remain available when switching the home face.
 std::ifstream estado(argv[4],std::ios::binary);
 bytes.assign(std::istreambuf_iterator<char>(estado),{});p=(uint8_t*)bytes.data();n=bytes.size();
 assert(!strcmp(webCommand95(p,n),"OK"));
 assert(!strcmp(action('F',4),"OK")&&!strcmp(action('D',5),"OK"));load();
 assert(catalog.active==5&&!catalog.slots[5].selectable()&&strcmp(action('F',5),"OK"));
 assert(!strcmp(web("A"+token(5)),"OK")&&catalog.active==5);
 assert(!strcmp(action('F',5),"OK"));load();
 assert(catalog.active==6&&catalog.slots[4].selectable()&&catalog.slots[5].selectable());
 assert(!strcmp(action('D',5),"OK")&&!catalog.active&&catalog.slots[4].selectable());
 assert(!strcmp(action('X',5),"OK"));
 std::ifstream duo(argv[3],std::ios::binary);
 bytes.assign(std::istreambuf_iterator<char>(duo),{});p=(uint8_t*)bytes.data();n=bytes.size();
 assert(package98::valid(p,n));
 for(int off:{6,14,15,32,33,35,37,39,43,57}){
  p[off]^=128;sign();assert(!package98::valid(p,n));p[off]^=128;sign();
 }
 assert(!strcmp(webCommand95(p,n),"OK"));
 assert(catalog.slots[5].apps()==2&&catalog.slots[5].faces()==2);
 assert(strcmp(action('F',5,2),"OK")&&!strcmp(action('F',5,1),"OK"));
 assert(!strcmp(web("P"+token(5)+"=42"),"OK")&&strcmp(web("P"+token(5)+"=64"),"OK"));
 ++p[13];sign();assert(!strcmp(webCommand95(p,n),"OK"));load();
 assert(healthy()&&catalog.active==6&&catalog.slots[5].options==169);
 assert(!strcmp(action('D',5),"OK")&&!catalog.active&&!catalog.slots[5].selectable());
 assert(!strcmp(action('A',5),"OK")&&!strcmp(action('F',5,0),"OK"));
 assert(!strcmp(action('X',5),"OK")&&!catalog.active);
 std::ofstream("os92_121.altiro")<<"fragmento";
 std::ofstream("os92_991.altiro")<<"fragmento";
 std::ofstream("otro.altiro")<<"conservar";
 failScan=true;assert(orphans95(true)<0);failScan=false;
 assert(orphans95(false)==2&&orphans95(true)==2&&orphans95(false)==0&&std::ifstream("otro.altiro"));
 std::ofstream(indexPath(index94.bank))<<"corrupto";
 load();assert(healthy()&&recovered95&&factoryReady95());
 assert(retire95(false)&&!catalog.active&&!catalog.slots[0].enabled()&&!catalog.slots[4].selectable());
 prefs["profile06"]={1};prefs["ajeno"]={2};
 assert(reset95()&&!prefs.count("profile06")&&prefs.count("ajeno"));
 load();provision();assert(factoryReady95()&&catalog.active==5);
 // Simulate an older catalog with V2 modules and a V1 Cumbre face.
 assert(retire95(true));load();
 for(int j=0;j<5;j++){
  const auto &seed=seeds94[j];
  std::vector<uint8_t> legacy(seed.bytes);
  assert(tinfl_decompress_mem_to_mem(legacy.data(),legacy.size(),seed.data,seed.packed,TINFL_FLAG_PARSE_ZLIB_HEADER)==seed.bytes);
  if(j<4){legacy[4]=2;legacy[10]=4;legacy[11]=1;assert(approved(legacy.data(),legacy.size()));}
  else {auto part=package98::part(legacy.data(),legacy.size(),false,0);std::vector<uint8_t> face(part.data,part.data+part.size);legacy.swap(face);}
  assert(!strcmp(install(legacy.data(),legacy.size(),true),"OK"));
 }
 assert(catalog.active==5&&!catalog.slots[4].multi());
 assert(!strcmp(action('A',0),"OK")&&!strcmp(action('I',4),"OK"));
 assert(!strcmp(action('X',1),"OK")); // Migration must not restore a deleted module.
 // Retry without erasing when temporary storage runs out.
 used=599*1024;provision();used=0;load();
 assert(healthy()&&catalog.active==5&&!catalog.slots[4].multi());
 // Old files stay readable if NVS rejects publication.
 reject=true;provision();reject=false;load();
 assert(healthy()&&catalog.active==5&&!catalog.slots[4].multi());
 for(int j:{0,2,3,4}){
  auto before=read(j);assert(before&&before[4]==(j==4?1:2));free(before);
 }
 provision();load();
 assert(healthy()&&catalog.active==5&&catalog.slots[4].multi()&&catalog.slots[4].inverted());
 assert(catalog.slots[0].enabled()&&catalog.slots[0].module()==1&&catalog.slots[0].version[0]==2);
 assert(!catalog.slots[1].size&&catalog.slots[2].module()==5&&!catalog.slots[2].enabled());
 for(int j:{0,2,3,4}){auto migrated=read(j);assert(migrated&&migrated[4]==3);free(migrated);}
 provision();assert(!catalog.slots[1].size&&catalog.active==5);
 // Preserve a valid custom V1 face with the same name.
 auto original=read(4);assert(original);
 auto component=package98::part(original,catalog.slots[4].size,false,0);
 std::vector<uint8_t> custom(component.data,component.data+component.size);free(original);
 custom[12]=1;
 uint32_t crc=plugin091::crc(custom.data(),custom.size()-4);
 memcpy(custom.data()+custom.size()-4,&crc,4);
 assert(!strcmp(action('X',4),"OK"));
 assert(!strcmp(install(custom.data(),custom.size(),false),"OK"));
 int slot=0;while(slot<catalog.length&&strcmp(catalog.slots[slot].id,"cumbre"))slot++;
 assert(slot<catalog.length&&!strcmp(action('D',slot),"OK"));
 provision();load();
 auto kept=read(slot);
 assert(kept&&!catalog.active&&!catalog.slots[slot].enabled()&&catalog.slots[slot].size==custom.size());
 assert(!memcmp(kept,custom.data(),custom.size()));free(kept);
 // Install a real Berry package and recover its state after reloading the index.
 std::ifstream berryFile(argv[5],std::ios::binary);
 std::vector<uint8_t> script((std::istreambuf_iterator<char>(berryFile)),{});
 assert(!strcmp(command(script.data(),script.size()),"OK"));
 int idx=0;while(idx<catalog.length&&strcmp(catalog.slots[idx].id,"vasos-berry"))idx++;
 assert(idx<catalog.length&&!strcmp(action('P',idx,42),"OK"));
 load();assert((catalog.slots[idx].options>>2)==42);
 auto saved=read(idx);assert(saved&&!memcmp(saved,script.data(),script.size()));free(saved);
 std::ifstream upgrade(argv[6],std::ios::binary);
 std::vector<uint8_t> bundle((std::istreambuf_iterator<char>(upgrade)),{});
 assert(!strcmp(command(bundle.data(),bundle.size()),"OK"));
 load();assert(catalog.slots[idx].faces()==1&&(catalog.slots[idx].options>>2)==42);
 Shared103 settings{};
 assert(!loadShared103(idx,bundle.data(),settings)&&settings.goal==8&&settings.daily);
 settings.goal=12;assert(storeShared103(idx,settings));
 dataOS.day++;
 assert(loadShared103(idx,bundle.data(),settings)&&settings.goal==12);
 assert((catalog.slots[idx].options>>2)==0);
 assert(!strcmp(action('P',idx,7),"OK"));
 settings.daily=0;assert(storeShared103(idx,settings));dataOS.day++;
 assert(!loadShared103(idx,bundle.data(),settings)&&(catalog.slots[idx].options>>2)==7);
 assert(!strcmp(action('X',idx),"OK")&&!prefs.count("vasos-berry"));
 for(int bank:{0,1})std::ofstream(indexPath(bank))<<"corrupto";
 load();assert(!healthy()&&!retire95(true)&&orphans95(true)<0);
 puts("OK · recuperación y almacenamiento");
}
