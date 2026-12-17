#pragma once
#include "FaceAssets.h"

int septemberDays(){
 tmElements_t target=stamp;target.Month=9;target.Day=18;
 if(stamp.Month>9||(stamp.Month==9&&stamp.Day>18))target.Year++;
 return (makeTime(target)-makeTime(stamp))/86400;
}
void digital(int y,int w,int h,int t){
 const uint8_t masks[]={63,6,91,79,102,109,125,7,127,111};
 const int nums[]={shownHour()/10,shownHour()%10,stamp.Minute/10,stamp.Minute%10};
 int x=(200-4*w-20-t)/2;
 for(int i=0;i<4;i++){
  if(i==2){surface().fillRect(x,y+h/3,t,t,fg);surface().fillRect(x,y+2*h/3,t,t,fg);x+=t+5;}
  uint8_t bits=masks[nums[i]];
  int m=(h-t)/2;
  if(bits&1)surface().fillRect(x,y,w,t,fg);
  if(bits&2)surface().fillRect(x+w-t,y,t,m+t,fg);
  if(bits&4)surface().fillRect(x+w-t,y+m,t,h-m,fg);
  if(bits&8)surface().fillRect(x,y+h-t,w,t,fg);
  if(bits&16)surface().fillRect(x,y+m,t,h-m,fg);
  if(bits&32)surface().fillRect(x,y,t,m+t,fg);
  if(bits&64)surface().fillRect(x,y+m,w,t,fg);
  x+=w+5;
 }
}
void chargeBar(int y,int level){
 surface().drawRect(10,y,180,12,fg);
 if(level>0)surface().fillRect(12,y+2,(176*level+50)/100,8,fg);
}
#include "Astronomy.h"
int zone07(){
 return net06.weather.updated?net06.weather.offset:net06.configured?net06.place.utcHours*3600:-10800;
}
double light07(double t){
 using namespace sky07;
 return cs07(elong07(t))*cs07(5.128*sn07(93.272095+13.22935024*t));
}
String phaseName07(double t){
 double a=sky07::elong07(t);
 return a<7||a>=353?"Nueva":a<83?"Creciente":a<97?"Cuarto crec.":a<173?"Gibosa crec.":a<187?"Llena":a<263?"Gibosa meng.":a<277?"Cuarto meng.":"Menguante";
}
void moonDisc07(double t,int cy){
 double a=sky07::elong07(t),v=light07(t);
 surface().drawCircle(100,cy,42,fg);surface().fillCircle(100,cy,40,GxEPD_BLACK);
 for(int row=0;row<80;row++){
  double half=sqrt(1600-(row-39.5)*(row-39.5));
  int width=round(half*(1-v)),x0=a<180?40-round(half):40+round(half)-width;
  for(int x=x0;x<x0+width;x++)
   if(x>=0&&x<80&&(moonMap[row*10+x/8]&(128>>(x%8))))surface().drawPixel(60+x,cy-40+row,GxEPD_WHITE);
 }
}
void lunarView(String time,String day){
 double t=(double(makeTime(stamp))-zone07())/86400-10957.5;
 moonDisc07(t,47);
 String phase=phaseName07(t);double v=light07(t);
 mid(phase+" "+String(int(round(50*(1-v))))+"%",98);
 mid(time,124,4);mid(day,175);
}
#include "Pixel.h"
void extraView(String time,String dateText){
 const String day=String(days[stamp.Wday-1])+" "+two(stamp.Day)+" "+months[stamp.Month-1];
 switch(dataOS.face){
 case 6:{
  int bat=batteryPercent();
  mid(dateText,11);surface().drawFastHLine(10,36,180,fg);
  digital(51,36,64,7);surface().drawFastHLine(10,131,180,fg);
  label("Batería",10,145);String b=String(bat)+"%";label(b,190-12*b.length(),145);chargeBar(173,bat);break;}
 case 7:
  surface().drawRoundRect(4,6,192,188,12,fg);surface().drawRoundRect(8,10,184,180,9,fg);
  surface().fillRect(15,19,170,30,fg);mid(day,27,2,true);digital(66,32,59,7);
  mid(String(tmYearToCalendar(stamp.Year))+"  /  "+String(batteryPercent())+"%",150);break;
 case 8:{
  int bat=batteryPercent();
  mid(day,9);mid(time,39,5);surface().drawFastHLine(10,88,180,fg);
  mid("Batería "+String(bat)+"%",101);chargeBar(124,bat);
  int n=septemberDays();mid(n?"18 SEP EN":"HOY",150,1);mid(n?String(n)+(n==1?" día":" días"):"18 SEP",168);break;}
 case 9:pixelView(day);break;
 case 10:lunarView(time,day);break;
 }
}
