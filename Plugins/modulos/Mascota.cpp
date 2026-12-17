#include <initializer_list>
#include "api.h"
#include "Pets.h"
const char* breeds[]={"Gato","Conejo","Dragón"};
const char* actions[]={"Alimentar","Limpiar","Nombre","Cambiar raza"};
Packet94 *packet;
#define dataOS (packet->data)
#define ui (packet->view)
void letterAt(uint8_t letter,int x,int y,int scale){
 if(!letter||letter>27)return;
 label(String(char('A'+letter-1-(letter>14))),x,y,scale);
 if(letter==15){
  surface().fillRect(x+scale,y-scale-2,2*scale,scale/2+1,fg);
  surface().fillRect(x+3*scale,y-scale,2*scale,scale/2+1,fg);
 }
}
void petName(const Pet& p,int y){
 int n=0;while(n<5&&p.name[n])n++;
 for(int i=0;i<n;i++)letterAt(p.name[i],100-6*n+i*12,y,2);
}
void nameView(){
 auto &d=ui.dial;
 title(d.adopt?"Adoptar":"Nombre");
 mid(breeds[dataOS.active],36);
 for(int i=0;i<5;i++){
  int x=17+i*34;
  if(d.len==i)surface().drawRoundRect(x-2,57,32,48,3,fg);
  letterAt(i<d.len?d.letters[i]:i==d.len?d.choice:0,x+4,66,4);
  surface().fillRect(x+2,97,24,2,fg);
 }
 mid(d.choice?"OK: letra":d.len?"FIN  OK: guardar":"Subir / bajar",117);
 mid(d.len==5?"5 de 5":d.len?"Flechas: elegir":"Arriba A",148,1);
 mid(d.len?"Atrás: borrar":"Atrás: cancelar",177);
}
void drawPetSprite(uint8_t breed,int y){
 auto &p=dataOS.pets[breed];unsigned stage=p.age()>=7?2:p.age()>=3?1:0;
 const uint8_t* bitmap=petsArt[breed*15+stage*5+p.mood()];
 surface().drawBitmap(67,y,bitmap,33,32,fg,1);
}
void petsPage(){
 const bool which=ui.page==Breed;
 const int i=which?ui.pos:dataOS.active;
 const auto &p=dataOS.pets[i];
 title(breeds[i]);petName(p,33);drawPetSprite(i,49);
 mid(p.dead()?"Murió":p.age()>=7?"Adulto":p.age()>=3?"Joven":"Cría",116);
 if(which)mid("Día "+String(int(p.age())),138);
 else{
  mid("Hambre "+String(p.hunger)+"/4   Suciedad "+String(p.dirt)+"/4",139,1);
  mid(String(p.fed?"Comió":"Falta comida")+" / "+(p.clean?"Limpio":"Falta limpiar"),151,1);
 }
 surface().fillRect(6,166,188,29,fg);
 const char* item=which?"OK elegir":p.dead()?(ui.pos%2?"Cambiar raza":"Adoptar"):actions[ui.pos%4];
 mid(item,173,2,true);
}

#include "Pixel.h"
ENTRY{
 packet=&q;
 auto &p=dataOS.pet();
 if(q.face==9){pixelView(q,q.day);return;}
 if(q.face){
  String time=q.time,dateText=q.date;
  for(int x:{28,48,151,171}){
   int y=73+x%31;surface().drawFastHLine(x-3,y,7,fg);surface().fillRect(x,y-3,1,7,fg);
  }
  surface().drawFastHLine(26,121,148,fg);
  surface().fillRect(0,177,200,23,fg);mid(time,8,5);drawPetSprite(dataOS.active,55);petName(p,132);
  mid(p.dead()?"Murió":p.mood()==3?"Crítico":p.mood()?"Triste":"Feliz",155);
  mid(dateText,181,2,true);return;

 }
 Key k=Key(q.key);int step=k==Up?-1:k==Down?1:0;
 if(!k){if(ui.page==Naming)nameView();else petsPage();return;}
 if(ui.page==Naming){if(ui.dial.press(k,p))ui.go(PetView);return;}
 if(ui.page==Breed){
  if(k==Back)ui.go(PetView);
  else if(step)ui.pos=cycle(ui.pos,step,3);
  else{dataOS.active=ui.pos;ui.go(PetView);if(!dataOS.pet().named&&!dataOS.pet().dead())ui.edit(false);}
  return;
 }
 if(k==Back){ui.go(Menu);return;}
 ui.pos%=p.dead()?2:4;
 if(step)ui.pos=cycle(ui.pos,step,p.dead()?2:4);
 else if(ui.pos==(p.dead()?1:3))ui.go(Breed,dataOS.active);
 else if(p.dead()||ui.pos==2)ui.edit(p.dead());
 else if(ui.pos==0&&!p.fed){p.fed=true;p.hunger=0;}
 else if(ui.pos==1&&!p.clean){p.clean=true;p.dirt=0;}
}

