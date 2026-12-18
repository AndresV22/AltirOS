#pragma once
#include "Icons.h"
void launcher(){
 int cursor=0,n=visit94([&](int j,int id){if(id==ui.pos)cursor=j;});
 int base=cursor/9*9;
 label("Aplicaciones",7,6);label(String(base/9+1)+"/"+String((n+8)/9),152,9,1);
 surface().drawFastHLine(8,26,184,fg);
 for(int j=0;j<9&&base+j<n;j++){
  int i=menuItem94(base+j);
  const bool on=ui.pos==i;int x=34+66*(j%3),y=30+56*(j/3);
  if(on)epd.fillRoundRect(x-30,y,61,54,7,fg);
  if(i>=appCount05){
   int nPart=i-appCount05;
   auto &v=manager092::catalog.slots[nPart/3];
   auto c=on?bg:fg;
   String name(v.id);
   auto p=v.multi()?manager092::read(nPart/3):nullptr;
   auto item=p?package98::part(p,v.size,true,nPart%3):package98::Part{};
   if(item.data)name=(const char*)item.data+16;
   if(item.icon)epd.drawBitmap(x-16,y+4,item.icon,32,32,c);
   else{
    epd.drawRoundRect(x-15,y+6,30,28,4,c);
    if(v.counter())label("+-",x-11,y+13,2,on);
    else for(int k=0;k<4;k++)epd.fillRect(x-9+11*(k%2),y+11+11*(k/2),7,7,c);
   }
   free(p);
   name=name.substring(0,10);
   label(name,x-3*name.length(),y+40,1,on);continue;
  }
  if(i==5){
   // 36 x 24 Chilean flag. Keep the white star legible when selected.
   const uint8_t star[]={8,8,127,62,28,54,34};
   int left=x-18,top=y+8;
   surface().fillRect(left,top,36,24,GxEPD_WHITE);
   surface().drawRect(left,top,36,24,GxEPD_BLACK);
   surface().fillRect(left,top,12,12,GxEPD_BLACK);
   for(int r=0;r<7;r++)for(int c=0;c<7;c++)
    if(star[r]&(64>>c))surface().drawPixel(left+3+c,top+2+r,GxEPD_WHITE);
   for(int r=12;r<23;r++)for(int c=1;c<35;c++)
    if(r==12||(r+c)%2==0)surface().drawPixel(left+c,top+r,GxEPD_BLACK);
   if(on!=dataOS.dark)surface().drawRect(left-1,top-1,38,26,GxEPD_WHITE);
  }else for(int r=0;r<14;r++)for(int c=0;c<14;c++)
   if(icons[i][r]&(1u<<(13-c)))epd.fillRect(x-14+2*c,y+6+2*r,2,2,on?bg:fg);
  label(modules09[i].name,x-3*glyphCount(tr99(modules09[i].name)),y+40,1,on);
 }
 if(base&&n<=15){
  surface().drawFastHLine(10,145,180,fg);
  mid(menuName94(ui.pos),154);mid("OK abrir     Atrás salir",181,1);
 }
}
void facePreview(){
 int id=ui.pos,slot=id<faceCount?-1:(id-faceCount)/3;
 if(!listed093(id)){ui.go(Faces,0);id=0;slot=-1;}
 String name=slot<0?faces[id]:manager092::catalog.slots[slot].id;
 bool current=id==currentFace093();
 int total=0,position=0;
 for(int i=0;i<faceCount+3*manager092::catalog.length;i++)if(listed093(i)){total++;if(i<=id)position++;}
 GFXcanvas1 thumb(200,200);
 if(!thumb.getBuffer()){title("Esferas");mid(name,84);mid("OK elegir",158);return;}
 target03=&thumb;
 const bool dark=dataOS.dark^(slot>=0?bool(manager092::catalog.slots[slot].inverted()):((id==1)^bool(id<13&&(style08.look[id]&1))));
 fg=dark?1:0;bg=dark?0:1;
 thumb.fillScreen(bg);thumb.setTextWrap(false);
 if(slot<0){
  uint8_t saved=dataOS.face;dataOS.face=id;homeView(&thumb);dataOS.face=saved;
 }else{
  auto b=clockOK?manager092::read(slot):nullptr;
  if(b){
   auto item=package98::part(b,manager092::catalog.slots[slot].size,false,(id-faceCount)%3);
   if(item.data&&b[4]==3)name=(const char*)item.data+16;
   plugin091::shared103={};
   loadShared103(slot,b,plugin091::shared103);
   plugin091::renderVerified(item.data,item.size,plugin091::Preview,manager092::catalog.slots[slot].options>>2);
  }
  else mid(clockOK?"Error al leer":"Revisar RTC",90);
  free(b);
 }
 target03=&epd;fg=dataOS.dark?1:0;bg=dataOS.dark?0:1;
 for(int y=0;y<152;y++)for(int x=0;x<152;x++){
  epd.drawPixel(24+x,3+y,thumb.getPixel(x*200/152,y*200/152)?GxEPD_WHITE:GxEPD_BLACK);
 }
 epd.drawFastHLine(8,158,184,fg);
 mid(name,164);
 mid(String(position)+"/"+String(total)+(slot>=0||owner94(id)?"  EXT":"")+(current?"   Actual":"   OK elegir"),186,1);
}
String settingValue(int i){
 if(i==0)return cfg.h12?"12 h":"24 h";
 if(i==1)return dataOS.dark?"Oscuro":"Claro";
 if(i==2)return vibeNames[cfg.vibe];
 if(i==3)return String(rates[cfg.rate])+" min";
 if(i==13)return daily.weight?String(int(daily.weight))+" kg":"Sin definir";
 if(i==9)return String(int(daily.goal));
 if(i==10)return String(int(daily.stride))+" cm";
 if(i==11)return daily.low?String(int(daily.low))+"%":"Apagado";
 if(i==12)return "Editar";
 if(i==8)return chime04[schedule04.chime];
 if(i==18)return locale99().name;
 if(i>=14)return "Abrir";
 if(i==7)return "Editar";
 return modules09[cfg.links[i-4]].name;
}
void settingsView(){
 title("Ajustes");
 int start=constrain(settingPos99(ui.pos)-1,0,16);
 for(int j=0;j<4;j++){
  int i=settingId99(start+j),y=31+39*j;bool on=i==ui.pos;
  if(on)epd.fillRoundRect(6,y,188,37,4,fg);
  label(settingNames[i],13,y+4,1,on);
  label(settingValue(i),13,y+17,2,on);
  if(on)label(">",173,y+13,2,true);
 }
 mid("OK cambiar    Atrás salir",191,1);
}
#include "AuditViews081.h"
void diagnostics(){
 if(ui.pos){auditView081();return;}
 mid("AltirOS 0.9.10-alpha.3",8,1);
 surface().drawFastHLine(8,26,184,fg);
 const int id=accelId();
 label("RTC",9,39,1);label(chip.rtcType==PCF8563?"PCF8563":chip.rtcType==DS3231?"DS3231":"Sin RTC",9,51);
 label("Acelerómetro",9,77,1);label(id==0x13?String("BMA423"):id<0?String("Sin respuesta"):String("ID 0x")+String(id,HEX),9,89);
 label("RAM libre / Flash programa",9,114,1);
 label(String(ESP.getFreeHeap()/1024)+" / "+String(ESP.getSketchSize()/1024)+" K",9,127);
 mid("Watchy v2.0",158);mid("1/6   ^ v páginas   OK salir",184,1);
}
void testView(){
 title("Pruebas");
 if(ui.page==KeysPage){
  mid(keyMask==15?"4 de 4 botones":"Pulsa los cuatro",36,1);
  const char* names[]={"Arriba","Abajo","OK","Atrás"};
  for(int i=0;i<4;i++){
   // Key order is Up, Down, Accept, Back. Keep the bit mask in that order.
   int x=i<2?103:9, y=(i==0||i==3)?56:105;
   bool hit=heldMask99&(1u<<i);
   if(hit)epd.fillRect(x,y,88,42,fg);else epd.drawRect(x,y,88,42,fg);
   label(names[i],x+44-6*glyphCount(tr99(names[i])),y+14,2,hit);
  }
  mid("Mantener Atrás para salir",172,1);
 }else{
  for(int j=0;j<2;j++){
   int y=44+j*47;
   if(j==ui.pos)epd.fillRoundRect(9,y,182,40,5,fg);
   mid(j?"Vibración":"Botones",y+13,2,j==ui.pos);
  }
  mid(testMotor?"Pulso enviado":keyMask==15?"4 de 4 botones":"OK probar",152);
  mid("Atrás para salir",180,1);
 }
}
