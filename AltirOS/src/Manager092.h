#pragma once
#include <stdint.h>
#include <stddef.h>
#include <string.h>
namespace manager092 {
struct Slot {char id[16]; uint8_t version[3],bank,flags,options; uint16_t size;
 // The low bit preserves the 0.9.3 inversion flag.
 bool multi()const{return flags&128;}
 int selected()const{return multi()?options&3:0;}
 int apps()const{return multi()?(flags>>3)&3:app();}
 int faces()const{return multi()?(flags>>5)&3:(!app()||combined());}
 bool app()const{return flags&2;}
 int module()const{
  if(multi()||!(flags&32))return 0;
  return !strcmp(id,"mascota")?1:!strcmp(id,"astro")?4:!strcmp(id,"18-sep")?5:!strcmp(id,"tarot")?16:0;
 }
 bool enabled()const{return size&&!(flags&4);}
 bool combined()const{return multi()?faces()>0:flags&64;}
 bool selectable()const{return enabled()&&faces()>0;}
 bool counter()const{return !multi()&&(flags&8);}
 bool inverted()const{return flags&1;}
 int step()const{return flags&16?5:1;}
};
// SPIFFS necesita como mínimo una página de índice y otra de datos por archivo.
constexpr int physicalSlots=0xe0000/(2*256);
struct Catalog {Slot *slots;int length,active,capacity;};
static_assert(sizeof(Slot)==24,"legacy slot layout");
extern Catalog catalog;
extern uint16_t counts94[physicalSlots];
void load(bool first=true);
void provision(bool missing=false);
bool factoryReady95();
bool retire95(bool all);
bool reset95();
int orphans95(bool erase);
extern bool safe95,recovered95,mirrorFailed95;
bool healthy();
size_t available(size_t budget);
const char *action(char op,int i,int value=0);
bool disable();
uint8_t *read(int i);
const char *webCommand95(uint8_t *data,size_t size);
const char *command(uint8_t *data,size_t size);
}
