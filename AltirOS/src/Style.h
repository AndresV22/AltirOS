#pragma once
#include <stdint.h>
#include <string.h>
// Compact printable wire format. 13 menu IDs, 13 styles, face, arcana, 3 shortcuts.
struct Style08{
 uint8_t order[13],look[13],face,card,links[3];
 void reset(){*this=Style08{{0,9,10,11,12,4,13,14,1,5,6,16,2},{},0,22,{0,1,8}};}
 bool valid()const{
  uint32_t mask=0;
  for(int i=0;i<13;i++){
   if(order[i]>16||look[i]>=20)return false;
   mask|=1UL<<order[i];
  }
  return mask==0x17e77 && face!=5 && face<13 && card<=22 && links[0]<17 && links[1]<17 && links[2]<17;
 }
};
static_assert(sizeof(Style08)==31,"style layout");
extern Style08 style08;
extern bool styleChanged;
