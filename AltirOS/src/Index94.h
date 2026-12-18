#pragma once
// Dos bancos SPIFFS. NVS publica el banco nuevo solo tras verificar la escritura.
struct Legacy92 { Slot slots[8];uint8_t active; };
struct Index94 {uint32_t crc;uint16_t length,active;uint8_t bank,version;};
RTC_DATA_ATTR static Index94 index94;
RTC_DATA_ATTR static Slot cache94[32];
static const char *indexPath(int bank){return bank?"/altir/os94b.idx":"/altir/os94a.idx";}
static bool blocked=false;
RTC_DATA_ATTR bool safe95=false,recovered95=false,mirrorFailed95=false;
static bool cleanStart95(bool legacy);
// NVS determina la versión publicada. Nunca usar un banco con otro CRC.
static bool readBank95(int bank,Slot *slots,size_t n,uint32_t crc){
 FILE *f=fopen(indexPath(bank),"rb");if(!f)return false;
 bool ok=fread(slots,1,n,f)==n&&fgetc(f)==EOF&&!ferror(f);fclose(f);
 return ok&&plugin091::crc((const uint8_t*)slots,n)==crc;
}
static bool mirror95(int bank,const Slot *slots,size_t bytes,bool compare){
 const char *name=indexPath(bank);
 if(compare){
  FILE *f=fopen(name,"rb");
  if(f){
   uint8_t part[256];bool same=true;
   for(size_t i=0;i<bytes&&same;i+=sizeof part){
    size_t n=bytes-i<sizeof part?bytes-i:sizeof part;
    same=fread(part,1,n,f)==n&&!memcmp(part,(const uint8_t*)slots+i,n);
   }
   same=same&&fgetc(f)==EOF&&!ferror(f);fclose(f);if(same)return true;
  }
 }
 FILE *f=fopen(name,"wb");if(!f)return false;
 bool ok=fwrite(slots,1,bytes,f)==bytes;return !fclose(f)&&ok;
}
static bool reserve(int n){
 if(n>physicalSlots)return false;
 if(n<=catalog.capacity)return true;
 int cap=(n+15)&~15;
 Slot *p=(Slot*)calloc(cap,sizeof(Slot));if(!p)return false;
 if(catalog.length)memcpy(p,catalog.slots,catalog.length*sizeof(Slot));
 if(catalog.slots!=cache94)free(catalog.slots);
 catalog.slots=p;catalog.capacity=cap;return true;
}
static bool validIndex(){
 if(catalog.active>catalog.length)return false;
 for(int i=0;i<catalog.length;i++){
  auto &s=catalog.slots[i];
  if(!s.size){if(s.flags||s.id[0])return false;continue;}
  if(s.id[15]||(!s.module()&&(s.id[0]<'a'||s.id[0]>'z'))||s.bank>1)return false;
  if(s.multi()){
   if(!s.app()||s.size<43||!(s.apps()+s.faces())||(s.selected()&&s.selected()>=s.faces()))return false;
  }else if((s.flags&32?(!s.module()||!s.app()||s.counter()||s.size<44):(s.size<44||s.size>8192))||s.bank>1||s.flags>127||(s.combined()&&(!s.app()||(s.flags&56)))||(!s.app()&&(s.flags&~5)))return false;
  for(int j=0;j<16&&s.id[j];j++){
   char x=s.id[j];if(!(x>='a'&&x<='z')&&!(x>='0'&&x<='9')&&x!='-')return false;
  }
 }
 return !catalog.active||(catalog.slots[catalog.active-1].selectable());
}
static bool restore(bool first){
 if(catalog.slots!=cache94)free(catalog.slots);
 catalog={cache94,0,0,32};
 if(first){
  index94={};memset(cache94,0,sizeof cache94);
  Preferences n;
  // Distinguir un arranque limpio de un fallo de acceso a NVS.
  if(!n.begin("altir02",false))return false;
  size_t bytes=n.getBytesLength("catalog94");
  if(!bytes){
   Legacy92 old{};size_t legacy=n.getBytesLength("plugins92");
   bool ok=!legacy||(legacy==sizeof old&&n.getBytes("plugins92",&old,legacy)==legacy);
   n.end();if(!ok||!cleanStart95(legacy!=0))return false;
   memcpy(cache94,old.slots,sizeof old.slots);
   catalog.length=8;while(catalog.length&&!cache94[catalog.length-1].size)--catalog.length;
   catalog.active=old.active;index94.length=catalog.length;index94.active=catalog.active;
   return validIndex();
  }
  bool ok=bytes==sizeof index94&&n.getBytes("catalog94",&index94,bytes)==bytes;
  n.end();if(!ok||!(index94.version&1)||index94.version>63||index94.bank>1)return false;
  if(!index94.length){
   if(index94.crc||index94.active||!openFS())return false;
   Close close;
   if(!readBank95(index94.bank,cache94,0,0)){
    if(!readBank95(index94.bank^1,cache94,0,0))return false;
    index94.bank^=1;recovered95=true;
   }
   mirrorFailed95=!mirror95(index94.bank^1,cache94,0,true);
  }
 }
 if(!reserve(index94.length))return false;
 catalog.length=index94.length;catalog.active=index94.active;
 if(catalog.length&&(first||catalog.slots!=cache94)){
  if(!openFS())return false;
  Close close;
  size_t n=catalog.length*sizeof(Slot);
  int bank=index94.bank;
  if(!readBank95(bank,catalog.slots,n,index94.crc)){
   if(!readBank95(bank^1,catalog.slots,n,index94.crc))return false;
   recovered95=true;
   // El banco sano será el origen de la próxima transacción.
   index94.bank^=1;
   bank=index94.bank;
  }
  if(!validIndex())return false;
  if(first)mirrorFailed95=!mirror95(bank^1,catalog.slots,n,true);
 }
 return validIndex();
}
void load(bool first){
 if(first)recovered95=mirrorFailed95=false;
 blocked=!restore(first);
 if(blocked){catalog.length=catalog.active=0;index94.length=physicalSlots+1;}
}
bool healthy(){return !blocked;}
static bool publish(Index94 next){
 Preferences n;if(!n.begin("altir02",false))return false;
 bool ok=n.putBytes("catalog94",&next,sizeof next)==sizeof next;
 n.end();if(ok){index94=next;catalog.active=next.active;catalog.length=next.length;}
 return ok;
}
// El llamador mantiene montado SPIFFS. Revertir la única fila tocada si falla.
static bool commit(int i,const Slot &s,int active,int seeded=0){
 Slot old=catalog.slots[i];catalog.slots[i]=s;
 int count=i>=catalog.length?i+1:catalog.length;
 while(count&&!catalog.slots[count-1].size)--count;
 Index94 next={};next.version=index94.version|1|seeded;next.length=count;next.active=active;next.bank=index94.bank^1;
 size_t bytes=count*sizeof(Slot);
 const auto *raw=(const uint8_t*)catalog.slots;
 next.crc=plugin091::crc(raw,bytes);
 const char *name=indexPath(next.bank);
 FILE *f=fopen(name,"wb");
 bool ok=f&&fwrite(raw,1,bytes,f)==bytes;
 if(f&&fclose(f))ok=false;
 if(ok){
  f=fopen(name,"rb");ok=f!=nullptr;
  uint8_t buf[256];
  for(size_t j=0;ok&&j<bytes;j+=sizeof buf){
   size_t n=bytes-j<sizeof buf?bytes-j:sizeof buf;
   ok=fread(buf,1,n,f)==n&&!memcmp(buf,raw+j,n);
  }
  if(f)fclose(f);
 }
 if(!ok||!publish(next)){catalog.slots[i]=old;remove(name);mirrorFailed95=index94.version!=0;return false;}
 mirrorFailed95=!mirror95(next.bank^1,catalog.slots,bytes,false);
 if(count<=32&&catalog.slots!=cache94)memcpy(cache94,raw,bytes);
 return true;
}
static bool activate(int active){
 if(blocked)return false;
 if(catalog.active==active)return true;
 if(index94.version){auto next=index94;next.active=active;return publish(next);}
 if(!openFS())return false;
 Close guard;return commit(0,catalog.slots[0],active);
}
bool disable(){return activate(0);}
size_t available(size_t budget){
 size_t reserveBytes=8192+2*(catalog.length+1)*sizeof(Slot);
 return budget>reserveBytes?budget-reserveBytes:0;
}
