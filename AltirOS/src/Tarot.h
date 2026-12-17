#pragma once
#include "Arcana.h"
void tarot08(int id,int y){
 surface().drawBitmap(24,y,artArc[id],152,152,fg);
 surface().drawRect(22,y-2,156,156,fg);
}
void tarotPage(){
 int i=ui.pos;
 if(!ui.field){
  mid(String(numArc[i])+"  "+nameArc[i],3,1);
  tarot08(i,17);mid("OK leer   ^ v explorar",182,1);return;
 }
 title(nameArc[i]);mid(keyArc[i],36,1);
 for(int j=0;j<6&&linesArc[i][j];j++)mid(linesArc[i][j],57+14*j,1);
 const char *actions[]={"Fijar carta","Carta diaria","Ver dibujo"};
 mid(actions[ui.field-1],149);mid("^ v elegir   OK confirmar",180,1);
}
