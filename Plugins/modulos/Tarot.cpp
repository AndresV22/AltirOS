#include "api.h"
#include "packed.h"
// Descomprime únicamente la carta visible.
void tarot08(int id,int y){
 uint8_t image[2888];int i=0,j=offsets[id];
 while(i<2888){
  int mask=art[j++];
  for(int k=0;k<8&&i<2888;k++){
   if(mask&(1<<k)){
    int v=art[j]+256*art[j+1];j+=2;
    for(int n=3+(v>>12);n--;i++)image[i]=image[i-(v&4095)];
   }else image[i++]=art[j++];
  }
 }
 surface().drawBitmap(24,y,image,152,152,fg);
 surface().drawRect(22,y-2,156,156,fg);
}
ENTRY{
 auto &ui=q.view;
 if(q.face){
  int id=q.current;mid(q.time,2,3);
  mid(String(numArc[id])+" "+nameArc[id],189,1);
  tarot08(id,32);label(q.shortDate,6,10,1);return;
 }
 int step=q.key==Up?-1:q.key==Down?1:0;
 if(q.key){
  if(q.key==Back){if(ui.field)ui.field=0;else ui.go(Menu);}
  else if(step){if(ui.field)ui.field=1+cycle(ui.field-1,step,3);else ui.pos=cycle(ui.pos,step,22);}
  else if(!ui.field)ui.field=1;
  else if(ui.field==3)ui.field=0;
  else{q.card=ui.field==1?ui.pos:22;ui.go(Home);}
  return;
 }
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
