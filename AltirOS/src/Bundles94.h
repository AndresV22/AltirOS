#pragma once
#include "Manager092.h"
// Índices históricos. Cada paquete ocupa una sola ranura.
inline int owner94(int face){
 return face==3||face==9?1:face==4?5:face==10?4:face==12?16:0;
}
inline int pageOwner94(Page p){
 return p==PetView||p==Naming||p==Breed?1:p==MoonPage?4:p==EventPage?5:p==TarotPage?16:0;
}
inline bool optional94(int id){return id==1||id==4||id==5||id==16;}
inline int slot94(int id){
 if(manager092::safe95)return -1;
 if(id)for(int i=0;i<manager092::catalog.length;i++){
  auto &s=manager092::catalog.slots[i];
  if(s.enabled()&&s.module()==id)return i;
 }
 return -1;
}
inline bool available94(int id){return !optional94(id)||slot94(id)>=0;}
inline bool faceAvailable94(int id){return id!=5&&id!=13&&available94(owner94(id));}
inline void normalize94(){
 if(manager092::safe95)return;
 if(!faceAvailable94(dataOS.face)){dataOS.face=0;dirty=true;}
 for(auto &link:cfg.links)if(!available94(link)){link=0;cfgDirty=true;}
}
bool packet94(int module,int face,Key key);
