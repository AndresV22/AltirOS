// Exercise the actual locale selection and persistence helpers with a fake NVS slot.
#include "Locale99.h"
#include <cassert>
uint8_t language99=0;
struct Store {
 int value=-1; bool ignoreWrite=false;
 uint8_t getUChar(const char *key,uint8_t fallback){
  assert(!strcmp(key,"lang99"));return value<0?fallback:value;
 }
 size_t putUChar(const char *key,uint8_t data){
  assert(!strcmp(key,"lang99"));if(!ignoreWrite)value=data;return 1;
 }
};
int main(){
 Store store;
 language99=readLanguage99(store);
 assert(locale99().monthFirst&&tr99("Ajustes")=="Settings");
 assert(tr99("Semana 12")=="Week 12"&&tr99("Miércoles")=="Wednesday");
 assert(tr99("18 días")=="18 days"&&tr99("15:42")=="15:42");
 assert(tr99("Hambre 2/4   Suciedad 1/4")=="Hunger 2/4   Waste 1/4");
 assert(tr99("Edad 12 días")=="Age 12 days");
 assert(tr99("Hoy es 18 SEP")=="Today is SEP 18");
 assert(tr99("II  La Papisa")=="II  High Priestess");
 assert(tr99("PASOS")=="STEPS"&&tr99("META")=="GOAL");
 for(const auto &label:labels99)assert(tr99(label.es)==label.en);
 language99=1;assert(writeLanguage99(store));
 language99=0;language99=readLanguage99(store);
 assert(!locale99().monthFirst&&tr99("Ajustes")=="Ajustes");
 assert(!strcmp(locale99().days[3],"MIÉ")&&!strcmp(locale99().months[0],"ENE"));
 store.ignoreWrite=true;language99=0;assert(!writeLanguage99(store));
 store.value=255;assert(readLanguage99(store)==0);
}
