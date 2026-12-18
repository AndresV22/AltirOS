#pragma once
// V1 instructions and validation shared by the firmware and SDK.
#include "Berry96.h"
#include "Script10.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
namespace plugin091 {
enum Event:uint8_t {Open=1,Minute=2,Button=4,Preview=8};
enum Op:uint8_t {Rect=1,Text,Time,Date,Battery,Steps,Bitmap,Period,Goal,Progress,LCDTime,Counter,BerryMinutes,DayPercent,Temperature,MoonLight,BerryStatus,BerryApp,AlarmIcon,ChronoIcon,TimerIcon,ChimeIcon,
 CircleShape,MoonDisk,Symbol,CalendarText,ClockText,PowerBar,DayBar,WeekBar,MonthBar,YearBar,MoonBar,HourBar,AnalogClock,LocalizedText,ScriptApp,AppCount,AppGoal,AppRatio,AppBar,GoalImage,AppText};
// Share the maximum glyph count between validation and right alignment.
inline int variableCells99(int op){
 switch(op){
  case AppCount:case AppGoal:return 2;
  case AppRatio:return 5;
  case Battery:case DayPercent:case MoonLight:return 4;
  case Steps:return 5;
  case Goal:return 5;
  case Temperature:return 6;
  default:return 0;
 }
}
inline int alignedX99(int x,int scale,int cells,int used){
 return x+(cells>used?(cells-used)*6*scale:0);
}
enum Permission:uint8_t {ClockData=1,PowerData=2,ActivityData=4,WeatherData=8};
inline uint32_t crc(const uint8_t *p,size_t len){
 // IEEE CRC-32 in four-bit steps with a 64-byte flash table.
 static constexpr uint32_t table[]={
  0x00000000,0x1db71064,0x3b6e20c8,0x26d930ac,
  0x76dc4190,0x6b6b51f4,0x4db26158,0x5005713c,
  0xedb88320,0xf00f9344,0xd6d6a3e8,0xcb61b38c,
  0x9b64c2b0,0x86d3d2d4,0xa00ae278,0xbdbdf21c
 };
 uint32_t v=0xffffffffu;
 while(len--){
  v^=*p++;
  v=(v>>4)^table[v&15];
  v=(v>>4)^table[v&15];
 }
 return ~v;
}
inline unsigned offset(const uint8_t *q){return q[6]+256u*q[7];}
// The app and watch face share a resource table.
inline bool valid(const uint8_t *p,size_t n,bool singleApp=false){
 if(!p||n<44||n>8192||memcmp(p,"ALTR\1",5)||(p[5]!=1&&p[5]!=2&&p[5]!=4)||p[6]>15||p[7]!=15||
    p[8]||p[9]>9||(p[9]==9&&p[10]>10)||!(p[11]|p[12]|p[13])||
    !p[14]||p[14]>96||!p[16]||p[31])return false;
 bool combined=p[5]==4,modern=p[9]==9&&p[10]>=7;
 if((combined||p[6]>7)&&!modern)return false;
 bool app=p[5]==2||combined,counter=p[15]==129;
 if(combined&&counter)return false;
 if(app?(!counter&&(p[15]<1||p[15]>4)):p[15]!=0)return false;
 unsigned pages=app?(1u<<(p[15]&7))-1:15,seen=0;
 bool hasCounter=false;
 for(int i=16;i<32;i++){
  uint8_t c=p[i];
  if((i>16&&!p[i-1]&&c)||(c&&!(c>='a'&&c<='z')&&!(i>16&&((c>='0'&&c<='9')||c=='-'))))return false;
 }
 size_t base=32+8*p[14];
 if(base>n-4)return false;
 uint32_t sum=crc(p,n-4);
 for(int i=0;i<4;i++)if(p[n-4+i]!=uint8_t(sum>>(8*i)))return false;
 if(p[9]==9&&p[10]==10&&app){
  static const uint8_t record[]={ScriptApp,1,0,0,1,0,0,0};
  return singleApp&&p[5]==2&&p[14]==1&&p[15]==1&&!memcmp(p+32,record,2)&&p[34]<=63&&p[35]<=1&&(!p[35]||p[34])&&!memcmp(p+36,record+4,4)&&
   script10::valid(p+base,n-4-base,p[6]);
 }
 const auto manifest=p+base;
 if(combined){
  if(base+8>n-4||memcmp(manifest,"CMP1",4)||manifest[4]!=p[15]||manifest[5]!=p[6])return false;
  base+=8;
 }
 unsigned work=0,events=0,widgets=0;
 for(unsigned i=0;i<p[14];i++){
  const auto q=p+32+8*i;
  int op=q[0],a=q[4],b=q[5],w=a,h=b,chars=0,perm=0;
  unsigned pos=offset(q),len=0;
  int target=q[1]&112;
  if(!(q[1]&15)||!a||op<1||op==ScriptApp||op>AppText||(target&&(!combined||(target!=16&&target!=32))))return false;
  if(target!=16)seen|=q[1]&15;
  if(combined&&op>2&&op!=Bitmap&&op<=MoonLight)widgets|=1u<<(op-1);
  if(op>=CircleShape&&op!=LocalizedText&&(app||p[9]!=9||p[10]<8))return false;
  if(op>=AppCount&&(p[10]!=10||app))return false;
  switch(op){
   case AppCount:case AppGoal:case AppRatio:chars=variableCells99(op);break;
   case AppText:{
    if(!b||b>33||pos+b>n-4-base)return false;
    len=b;
    for(int j=0;j<b;j++){
     uint8_t token=p[base+pos+j];
     if(token==1||token==2)chars+=2;
     else if(token>=32&&token<=126)chars++;
     else return false;
    }
    if(chars>33)return false;
    break;}
   case AppBar:break;
   case GoalImage:len=((a+7)/8)*b;break;
   case LocalizedText:{
    // English and Spanish ASCII strings share one record and a NUL separator.
    if(combined||p[9]!=9||p[10]<9||b<3||b>67||pos+b>n-4-base)return false;
    const auto bytes=p+base+pos;
    unsigned split=0;
    for(unsigned k=0;k<unsigned(b);k++){
     if(!bytes[k]&&k&&!split)split=k;
     else if(bytes[k]<32||bytes[k]>126)return false;
    }
    if(!split||split>33||split+1>=b||b-1-split>33)return false;
    chars=split>b-1-split?split:b-1-split;len=b;break;}
   case AnalogClock:
    if(a<32||a>200||b>31||(b&12)==12)return false;
    h=w=a;perm=ClockData;events|=q[1]&15;break;
   case CircleShape:if(b>1)return false;h=w=a;break;
   case MoonDisk:if(a>12||b>1)return false;h=w=a*16;perm=ClockData;break;
   case Symbol:if(a>12||b>=14)return false;h=w=a*8;perm=b==0?PowerData:0;break;
   case CalendarText:{
    static const uint8_t lengths[]={10,10,5,5,10,3,2,3,4,6,8,8,2};
    if(b>=sizeof lengths||a>12)return false;
    w=lengths[b]*6*a;h=8*a;perm=ClockData;break;}
   case ClockText:
    if(b>5)return false;
    if(b==3||b==4){if(a!=174)return false;w=174;h=49;}
    else{if(a>12)return false;w=(b==5?2:b==2?8:5)*6*a;h=8*a;}
    if(b!=5)events|=q[1]&15;
    perm=ClockData;break;
   case PowerBar:perm=PowerData;break;
   case DayBar:case WeekBar:case MonthBar:case YearBar:case MoonBar:case HourBar:
    perm=ClockData;break;
   case AlarmIcon:case ChronoIcon:case TimerIcon:case ChimeIcon:
    if(app||p[9]!=9||p[10]<8||a>12||b)return false;
    perm=ClockData;w=h=8*a;break;
   case BerryApp:
    if(!app||combined||p[15]!=2||p[14]!=1||p[9]!=9||p[10]<8||p[6]!=15||
       q[1]!=3||q[2]||q[3]||a!=200||b!=200||pos)return false;
    break;
   case BerryStatus:
    if(combined||app||p[10]<8||p[9]!=9||a!=2||b||p[6]!=15)return false;
    w=144;h=38;break;
   case Temperature:if(!modern)return false;perm=WeatherData;chars=variableCells99(op);break;
   case MoonLight:if(!modern)return false;perm=ClockData;chars=variableCells99(op);break;
   case DayPercent:
    if(!modern||b!=sizeof(ALTIR_SCRIPT97)-1)return false;
    chars=variableCells99(op);len=b;perm=ClockData;break;
   case BerryMinutes:
    if(p[8]||p[9]!=9||p[10]<6||b!=sizeof(ALTIR_SCRIPT96)-1)return false;
    chars=4;len=b;perm=ClockData;break;
   case Counter:if(!counter)return false;chars=4;hasCounter=true;break;
   case Rect:break;
   case Text:if(!b||b>33)return false;chars=len=b;break;
   case LCDTime:if(a!=174||b!=49)return false;perm=ClockData;if(!combined||target)events|=target==32?15:q[1]&15;break;
   case Time:chars=5;perm=ClockData;if(!combined||target)events|=target==32?15:q[1]&15;break;
   case Date:chars=9;perm=ClockData;break;
   case Battery:chars=variableCells99(op);perm=PowerData;break;
   case Steps:chars=variableCells99(op);perm=ActivityData;break;
   case Bitmap:len=((a+7)/8)*b;break;
   case Period:chars=2;perm=ClockData;break;
   case Goal:chars=variableCells99(op);perm=ActivityData;break;
   case Progress:perm=ActivityData;break;
   default:return false;
  }
  if(chars){
   if(a>12||(op!=Text&&op!=AppText&&op!=LocalizedText&&op!=BerryMinutes&&op!=DayPercent&&b))return false;
   w=6*a*chars;h=8*a;
  }
  if((perm&~p[6])||!h||q[2]+w>200||q[3]+h>200||(!len&&pos)||pos+len>n-4-base)return false;
  if(op==DayPercent&&memcmp(p+base+pos,ALTIR_SCRIPT97,len))return false;
  if(op==BerryMinutes&&memcmp(p+base+pos,ALTIR_SCRIPT96,len))return false;
  if(op==Text)for(unsigned j=0;j<len;j++)if(p[base+pos+j]<32||p[base+pos+j]>126)return false;
  work+=w*h;if(work>240000)return false;
 }
 if(combined&&(events!=15||offset(manifest)!=widgets))return false;
 return app?(seen==pages&&counter==hasCounter):events==15;
}
}
