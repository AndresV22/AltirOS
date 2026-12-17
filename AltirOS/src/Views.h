#pragma once
// Monochrome Watchy views. Coordinates in physical display pixels.
// UTF-8 Spanish labels use one cell per glyph in the built-in GFX font.
int glyphCount(const String &s){
 int n=0;
 for(unsigned i=0;i<s.length();i++)if((uint8_t(s[i])&0xc0)!=0x80)++n;
 return n;
}
bool bold08=false;
void label(String s,int x,int y,int size=2,bool inv=false){
 auto &g=surface();
 const uint16_t color=inv?bg:fg;
 g.setTextSize(size);g.setTextColor(color);g.setCursor(x,y);
 if(!strchr(s.c_str(),0xc3)&&!strchr(s.c_str(),0xc2)){
  g.print(s);if(bold08&&size>=2){g.setCursor(x+1,y);g.print(s);}return;
 }
 for(unsigned i=0;i<s.length();i++,x+=6*size){
  uint8_t ch=s[i];
  if(ch==0xc2&&i+1<s.length()&&uint8_t(s[i+1])==0xbf){ch=168;i++;}
  if(ch==0xc3&&i+1<s.length()){
   switch(uint8_t(s[++i])){
    // CP437 codes below 176 are identical in both GFX font modes.
    case 0xa1:ch=160;break;case 0xa9:ch=130;break;case 0xad:ch=161;break;
    case 0xb3:ch=162;break;case 0xba:ch=163;break;case 0xbc:ch=129;break;
    case 0xb1:case 0x91:{
     const uint8_t rows[]={13,18,0,22,25,17,17};
     if(uint8_t(s[i])==0x91){g.print("N");}
     for(int r=0;r<7;r++)for(int c=0;c<5;c++)
      if((rows[r]&(16>>c))&&(uint8_t(s[i])==0xb1||r<2))
       g.fillRect(x+c*size,y+(r-(uint8_t(s[i])==0x91?3:0))*size,size,size,color);
     g.setCursor(x+6*size,y);continue;}
    default:{
     const char* vowels="AEIOU";
     const uint8_t codes[]={0x81,0x89,0x8d,0x93,0x9a};
     ch='?';
     for(int j=0;j<5;j++)if(uint8_t(s[i])==codes[j]){
      ch=vowels[j];
      g.fillRect(x+3*size,y-3*size,size,size,color);
      g.fillRect(x+2*size,y-2*size,size,size,color);
     }
    }
   }
  }
  g.print(String(char(ch)));
 }
}
void mid(String s,int y,int size=2,bool inv=false){label(s,100-glyphCount(s)*3*size,y,size,inv);}
String two(int n){return (n<10?"0":"")+String(n);}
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
void title(String s){mid(s,6);surface().drawFastHLine(8,26,184,fg);}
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
 for(int row=0;row<32;row++)for(int x=0;x<33;x++)if(bitmap[row*5+x/8]&(128>>(x%8)))surface().fillRect(67+2*x,y+2*row,2,2,fg);
}
void petsPage(){
 const bool which=ui.page==Breed;
 const int i=which?ui.pos:dataOS.active;
 const auto &p=dataOS.pets[i];
 title(breeds[i]);petName(p,33);drawPetSprite(i,49);
 mid(p.dead()?"Murió":p.age()>=7?"Adulto":p.age()>=3?"Joven":"Cría",116);
 if(which)mid("Día "+String(p.age()),138);
 else{
  mid("Hambre "+String(p.hunger)+"/4   Suciedad "+String(p.dirt)+"/4",139,1);
  mid(String(p.fed?"Comió":"Falta comida")+" / "+(p.clean?"Limpio":"Falta limpiar"),151,1);
 }
 surface().fillRect(6,166,188,29,fg);
 const char* item=which?"OK elegir":p.dead()?(ui.pos%2?"Cambiar raza":"Adoptar"):actions[ui.pos%4];
 mid(item,173,2,true);
}
int batteryPercent(){return pct05;}
#include "ExtraFaces.h"
#include "DailyViews.h"
void handAt(float units,int length,int width){
 float a=units*2*PI;
 float u=sin(a),v=-cos(a);
 for(int border=1;border>=0;--border){
  int w=width+border;
  for(int i=-6;i<=length+border;i++)
   surface().fillCircle(round(100+u*i),round(98+v*i),w,border?bg:fg);
 }
}
#include "Tarot.h"
#include "PluginView091.h"
#include "Manager092.h"
void faceContent(){
 const Pet &p=dataOS.pet();
 if(!clockOK){mid("Revisar RTC",65);mid("Ajustes > Fecha",116);return;}
 String time=two(shownHour())+":"+two(stamp.Minute);
 String dateText=String(days[stamp.Wday-1])+" "+two(stamp.Day)+" "+months[stamp.Month-1]+" "+String(tmYearToCalendar(stamp.Year));
 switch(dataOS.face){
 case 0:
  mid(time,70,6);mid(dateText,140);
  surface().drawFastHLine(78,126,44,fg);
  for(int i=0;i<12;i++)surface().fillCircle(45+10*i,37,i==stamp.Hour%12?3:1,fg);
  status05(178);break;
 case 12:{
  int id=card08();mid(time,2,3);

  mid(String(numArc[id])+" "+nameArc[id],189,1);
  tarot08(id,32);
  label(two(stamp.Day)+"/"+two(stamp.Month),6,10,1);break;}
 case 11:activity05(true);break;
 case 1:
  surface().drawBitmap(10,9,commandLine,180,18,fg);
  mid(time,44,5);mid(dateText,99);
  for(int x=10;x<190;x+=8)surface().drawFastHLine(x,124,4,fg);
  {String b=String(batteryPercent())+"%";label("batería",10,139);label(b,190-b.length()*12,139);}
  surface().drawBitmap(10,171,promptLine,81,18,fg);surface().fillRect(100,173,9,14,fg);break;
 case 2:{
  surface().drawCircle(100,98,96,fg);
  surface().drawCircle(100,98,93,fg);
  for(int i=0;i<12;i++){
   float t=i*PI/6;
   for(int r=79;r<89;r++)surface().fillCircle(100+r*sin(t),98-r*cos(t),1,fg);
  }
  for(int x:{51,149})for(int i=0;i<24;i++)surface().drawPixel(x+22*sin(i*PI/12),98+22*cos(i*PI/12),fg);
  for(int i=0;i<60;i++){float a=i*PI/30;surface().fillCircle(100+89*sin(a),98-89*cos(a),i%5?1:3,fg);}
  mid("12",23);mid(two(stamp.Day)+" "+months[stamp.Month-1],151);
  surface().drawCircle(51,98,26,fg);surface().drawCircle(149,98,26,fg);
  String bat=String(batteryPercent())+"%";int size=bat.length()==4?1:2;
  label(bat,51-3*size*bat.length(),size==1?95:91,size);label(days[stamp.Wday-1],131,91);
  handAt((stamp.Hour%12+stamp.Minute/60.0f)/12,52,2);handAt(stamp.Minute/60.0f,81,1);
  surface().fillCircle(100,98,5,fg);surface().fillCircle(100,98,2,bg);break;}
 case 3:
  for(int x:{28,48,151,171}){
   int y=73+x%31;surface().drawFastHLine(x-3,y,7,fg);surface().fillRect(x,y-3,1,7,fg);
  }
  surface().drawFastHLine(26,121,148,fg);
  surface().fillRect(0,177,200,23,fg);mid(time,8,5);drawPetSprite(dataOS.active,55);petName(p,132);
  mid(p.dead()?"Murió":p.mood()==3?"Crítico":p.mood()?"Triste":"Feliz",155);
  mid(dateText,181,2,true);break;
 case 4:{
  int n=septemberDays();
  mid(time,9,4);mid(dateText,51);
  for(int i=0;i<12;i++){
   int x=4+16*i;
   surface().fillTriangle(x,71,x+12,71,x+6,78,fg);
  }
  label(String(n),73-15*String(n).length(),86,5);
  surface().drawRect(137,87,45,30,fg);surface().fillRect(137,87,15,15,fg);
  for(int y=102;y<116;y+=2)surface().drawFastHLine(138,y,43,fg);
  for(int i=0;i<5;i++){float t=2*PI*i/5;surface().fillTriangle(144,94,144+6*sin(t),94-6*cos(t),144+3*sin(t+.9),94-3*cos(t+.9),bg);}
  mid(!n?"Hoy es 18 SEP":n==1?"día para 18 SEP":"días para 18 SEP",144);surface().fillRect(0,169,200,31,fg);mid("Fiestas Patrias",177,2,true);break;}
 default:extraView(time,dateText);break;
 }
}
void plain08(){
 faceContent();
 if(clockOK&&cfg.h12&&dataOS.face!=11){
  int x=174,y=3;
  switch(dataOS.face){
   case 12:y=10;x=166;break;case 0:y=48;break;case 1:y=44;x=181;break;
   case 2:x=94;y=54;break;case 3:y=34;break;case 4:y=21;break;
   case 6:y=40;break;case 7:y=53;x=159;break;
   case 8:y=73;break;case 9:y=90;x=178;break;case 10:y=128;break;
  }
  label(suffix12(),x,y,1);
 }
}
void homeView(GFXcanvas1 *reuse=nullptr){
 if(dataOS.face==13){
  if(!clockOK){mid("Revisar RTC",65);mid("Ajustes > Fecha",116);return;}
  if(!plugin091::render(cumbre091,sizeof(cumbre091),ui.page==Faces?plugin091::Preview:plugin091::event)){
   mid(two(shownHour())+":"+two(stamp.Minute),65,6);mid("Plugin inválido",144);
  }
  return;
 }
 int look=style08.look[dataOS.face],slot=look/4;
 bold08=look&2;
 if(!slot||!clockOK){plain08();bold08=false;return;}
 if(!reuse){
  GFXcanvas1 page(200,200);
  if(page.getBuffer()){homeView(&page);return;}
  plain08();bold08=false;return;
 }
 auto &page=*reuse;
 auto old=target03;target03=&page;page.fillScreen(bg);page.setTextWrap(false);
 plain08();target03=old;bold08=false;
 for(int y=0;y<182;y++)for(int x=0;x<200;x++)
  surface().drawPixel(x,y,page.getPixel(x,y*200/182)?GxEPD_WHITE:GxEPD_BLACK);
 surface().fillRect(0,182,200,18,fg);
 String line;
 if(slot==1)line=String("Batería  ")+String(batteryPercent())+"%";
 if(slot==2){int n=daily.count(today05);line=n<0?String("Sin pasos"):String("Pasos  ")+String(n);}
 if(slot==3)line=net06.weather.updated?String(net06.place.city)+"  "+String(int(net06.weather.temp))+" C":String("Sin clima - sincroniza");
 if(slot==4)line=String("Luna  ")+String(int(round(50*(1-light07((double(makeTime(stamp))-zone07())/86400-10957.5)))))+"%";
 mid(line,187,1,true);
}

#include "Interface.h"
#include "TimeViews.h"
#include "OnlineViews.h"
#include "SkyView.h"
void paint(){
 Scope081 drawing(ui.page==PortalPage?-1:2);
 bool dark=!(ui.page==PortalPage&&ui.pos)&&(dataOS.dark^(ui.page==Home&&!manager092::catalog.active&&((dataOS.face==1)^bool(dataOS.face<13&&(style08.look[dataOS.face]&1)))));
 fg=dark?GxEPD_WHITE:GxEPD_BLACK;bg=dark?GxEPD_BLACK:GxEPD_WHITE;
 surface().setTextWrap(false);surface().fillScreen(bg);
 if(const auto *mod=module09(ui.page))mod->draw();
 else switch(ui.page){
 case SyncWait:case SyncResult:case ClockSeconds:syncView062();break;
 case PortalPage:wifiView06();break;
 case NoticePage:notice04();break;

 case Home:{
  int id=int(manager092::catalog.active)-1;
  if(id<0||id>=8||!clockOK){homeView();break;}
  auto b=manager092::read(id);
  if(!b){homeView();break;}
  auto &slot=manager092::catalog.slots[id];
  if(slot.invert){uint16_t tmp=fg;fg=bg;bg=tmp;surface().fillScreen(bg);}
  plugin091::render(b,slot.size,plugin091::event);
  free(b);break;}
 case Naming:nameView();break;
 case Breed:petsPage();break;
 case Menu:launcher();break;

 case KeysPage:testView();break;

 case WeightPage:
  title("Peso en kg");
  mid(ui.field?String(ui.field):"Sin definir",48,ui.field?5:2);
  mid("Arriba +    Abajo -",100,1);mid("Calorías al caminar",120,1);
  mid("OK guardar",149);mid("Atrás cancelar",179,1);break;
 case VisibilityPage:visibility05();break;

 case Credits:mid("AltiroOS 0.9.3",56);mid("Creado por Relojes Altiro",100,1);mid("Chatgpt Astra 6.3",134,1);break;
 default:homeView();break;
 }
 if(failed){surface().fillRect(0,180,200,20,bg);mid("Error al guardar",183);}
}

#include "Builtin09.h"
