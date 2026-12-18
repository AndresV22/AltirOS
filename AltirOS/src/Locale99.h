#pragma once
#include <Arduino.h>
#include "Labels99.h"
extern uint8_t language99;
// Persisted IDs are append-only. A missing or unknown ID selects English.
inline constexpr const char* daysES[]={"DOM","LUN","MAR","MIÉ","JUE","VIE","SÁB"};
inline constexpr const char* monthsES[]={"ENE","FEB","MAR","ABR","MAY","JUN","JUL","AGO","SEP","OCT","NOV","DIC"};
inline constexpr const char* daysEN[]={"SUN","MON","TUE","WED","THU","FRI","SAT"};
inline constexpr const char* monthsEN[]={"JAN","FEB","MAR","APR","MAY","JUN","JUL","AUG","SEP","OCT","NOV","DEC"};
struct Locale99 {
 const char *name;
 const char *const *days,*const *months;
 bool monthFirst;
 const Label99 *labels;
 size_t count;
 uint8_t pluginText;
};
inline constexpr Locale99 locales99[]={
 {"English",daysEN,monthsEN,true,labels99,sizeof(labels99)/sizeof(labels99[0]),0},
 {"Español",daysES,monthsES,false,nullptr,0,1}
};
inline constexpr size_t languageCount99=sizeof(locales99)/sizeof(locales99[0]);
inline uint8_t validLanguage99(uint8_t value){return value<languageCount99?value:0;}
inline const Locale99 &locale99(){return locales99[validLanguage99(language99)];}
template<class Store> uint8_t readLanguage99(Store &store){
 return validLanguage99(store.getUChar("lang99",0));
}
template<class Store> bool writeLanguage99(Store &store){
 return store.putUChar("lang99",language99)==1&&store.getUChar("lang99",255)==language99;
}
// English is the default. Spanish source labels remain stable lookup keys.
inline bool word99(unsigned char c){
 return c>=128||(c>='A'&&c<='Z')||(c>='a'&&c<='z')||c=='_';
}
// Binary search by initial byte. Longer phrases take priority within a group.
inline String tr99(const String &s){
 const auto &locale=locale99();
 if(!locale.count||!s.length())return s;
 const auto *labels=locale.labels;
 // Skip numeric values such as time and step counts.
 if(!strpbrk(s.c_str(),"ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyzÁÉÍÓÚáéíóúñÑ"))return s;
 const char *p=s.c_str(),*start=p;
 String out;
 while(*p){
  if(p!=start&&word99(p[-1])){++p;continue;}
  unsigned lo=0,hi=locale.count,end=hi;
  while(lo<hi){
   unsigned m=(lo+hi)/2;
   if((uint8_t)labels[m].es[0]<(uint8_t)*p)lo=m+1;else hi=m;
  }
  auto before=p;
  for(;lo<end&&labels[lo].es[0]==*p;lo++){
   const auto &row=labels[lo];
   size_t len=strlen(row.es);
   if(strncmp(p,row.es,len)||word99(p[len]))continue;
   out.concat(start,p-start);out+=row.en;p+=len;start=p;break;
  }
  if(before==p)++p;
 }
 if(start==s.c_str())return s;
 out+=start;return out;
}
