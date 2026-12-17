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
