#pragma once
#include "Plugin091.h"

#include "LCD093.h"
namespace plugin091 {
static Event event=Open;
// manager092::read ya comprobó el CRC y los límites de cada instrucción.
bool renderVerified(const uint8_t *p,size_t size,Event reason,int count=0){
 if(!p||size<44||p[4]!=1)return false;
 const auto assets=p+32+8*p[14];
 int steps=(p[6]&ActivityData)?daily.count(today05):-1;
 for(int i=0;i<p[14];i++){
  const auto q=p+32+8*i;
  if(!(q[1]&reason))continue;
  int x=q[2],y=q[3],a=q[4],b=q[5];
  bool inverse=q[1]&128;
  auto color=inverse?bg:fg;
  const auto data=assets+offset(q);
  String s;
  switch(q[0]){
   case BerryMinutes:{
    int v=minutes96(stamp.Hour*60+stamp.Minute);
    s=v<0?String("----"):two(v/100)+two(v%100);break;}
   case Counter:s=two(count/100)+two(count%100);break;
   case Rect:surface().fillRect(x,y,a,b,color);continue;
   case Text:{char t[34];memcpy(t,data,b);t[b]=0;s=String(t);break;}
   case LCDTime:lcd093(x,y,shownHour(),stamp.Minute,color);continue;
   case Time:s=two(shownHour())+":"+two(stamp.Minute);break;
   case Date:s=String(days[stamp.Wday-1])+" "+two(stamp.Day)+"/"+two(stamp.Month);break;
   case Battery:s=String(batteryPercent())+"%";break;
   case Steps:s=steps<0?String("--"):String(min(steps,9999999));break;
   case Period:s=suffix12();break;
   case Goal:s=String(int(daily.goal));break;
   case Progress:
    if(steps>0&&daily.goal)surface().fillRect(x,y,a*min(steps,int(daily.goal))/daily.goal,b,color);
    continue;
   case Bitmap:
    for(int j=0;j<b;j++){
     int start=0;
     for(int k=0;k<=a;k++){
      if(k<a&&(data[j*((a+7)/8)+k/8]&(128>>(k%8))))continue;
      if(start<k)surface().drawFastHLine(x+start,y+j,k-start,color);
      start=k+1;
     }
    }
    continue;
  }
  label(s,x,y,a,inverse);
 }
 return true;
}
}
