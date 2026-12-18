#pragma once
#include "Berry96.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
namespace plugin091 {
enum Event:uint8_t {Open=1,Minute=2,Button=4,Preview=8};
enum Op:uint8_t {Rect=1,Text,Time,Date,Battery,Steps,Bitmap,Period,Goal,Progress,LCDTime,Counter,BerryMinutes,DayPercent,Temperature,MoonLight,BerryStatus,BerryApp};
enum Permission:uint8_t {ClockData=1,PowerData=2,ActivityData=4,WeatherData=8};
inline uint32_t crc(const uint8_t *p,size_t len){
 uint32_t v=0xffffffffu;
 while(len--){
  v^=*p++;
  for(int i=0;i<8;i++)v=(v>>1)^((v&1)?0xedb88320u:0);
 }
 return ~v;
}
inline unsigned offset(const uint8_t *q){return q[6]+256u*q[7];}
// El manifiesto comparte una tabla de recursos entre la app y la esfera.
inline bool valid(const uint8_t *p,size_t n){
 if(!p||n<44||n>8192||memcmp(p,"ALTR\1",5)||(p[5]!=1&&p[5]!=2&&p[5]!=4)||p[6]>15||p[7]!=15||
    p[8]||p[9]>9||(p[9]==9&&p[10]>8)||!(p[11]|p[12]|p[13])||
    !p[14]||p[14]>48||!p[16]||p[31])return false;
 bool combined=p[5]==4,modern=p[9]==9&&p[10]>=7;
 if((combined||p[6]>7)&&!modern)return false;
 bool app=p[5]==2||combined,counter=p[15]==129;
 if(combined&&counter)return false;
 if(app?(!counter&&(p[15]<1||p[15]>4)):p[15]!=0)return false;
 unsigned pages=app?(1u<<(p[15]&7))-1:15,seen=0;
 bool hasCounter=false,script=false;
 for(int i=16;i<32;i++){
  uint8_t c=p[i];
  if((i>16&&!p[i-1]&&c)||(c&&!(c>='a'&&c<='z')&&!(i>16&&((c>='0'&&c<='9')||c=='-'))))return false;
 }
 size_t base=32+8*p[14];
 if(base>n-4)return false;
 uint32_t sum=crc(p,n-4);
 for(int i=0;i<4;i++)if(p[n-4+i]!=uint8_t(sum>>(8*i)))return false;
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
  if(!(q[1]&15)||!a||op<1||op>18||(target&&(!combined||(target!=16&&target!=32))))return false;
  if(target!=16)seen|=q[1]&15;
  if(op>2&&op!=Bitmap)widgets|=1u<<(op-1);
  switch(op){
   case BerryApp:
    if(!app||combined||p[15]!=2||p[14]!=1||p[9]!=9||p[10]!=8||p[6]!=15||
       q[1]!=3||q[2]||q[3]||a!=200||b!=200||pos)return false;
    break;
   case BerryStatus:
    if(combined||app||script||p[10]!=8||p[9]!=9||a!=2||b||p[6]!=15)return false;
    script=true;w=144;h=38;break;
   case Temperature:if(!modern)return false;perm=WeatherData;chars=6;break;
   case MoonLight:if(!modern)return false;perm=ClockData;chars=4;break;
   case DayPercent:
    if(!modern||script||b!=sizeof(ALTIR_SCRIPT97)-1)return false;
    script=true;chars=4;len=b;perm=ClockData;break;
   case BerryMinutes:
    if(script||p[8]||p[9]!=9||p[10]<6||b!=sizeof(ALTIR_SCRIPT96)-1)return false;
    script=true;chars=4;len=b;perm=ClockData;break;
   case Counter:if(!counter)return false;chars=4;hasCounter=true;break;
   case Rect:break;
   case Text:if(!b||b>33)return false;chars=len=b;break;
   case LCDTime:if(a!=174||b!=49)return false;perm=ClockData;if(!combined||target)events|=target==32?15:q[1]&15;break;
   case Time:chars=5;perm=ClockData;if(!combined||target)events|=target==32?15:q[1]&15;break;
   case Date:chars=9;perm=ClockData;break;
   case Battery:chars=4;perm=PowerData;break;
   case Steps:chars=7;perm=ActivityData;break;
   case Bitmap:len=((a+7)/8)*b;break;
   case Period:chars=2;perm=ClockData;break;
   case Goal:chars=5;perm=ActivityData;break;
   case Progress:perm=ActivityData;break;
   default:return false;
  }
  if(chars){
   if(a>6||(op!=Text&&op!=BerryMinutes&&op!=DayPercent&&b))return false;
   w=6*a*chars;h=8*a;
  }
  if((perm&~p[6])||!h||q[2]+w>200||q[3]+h>200||(!len&&pos)||pos+len>n-4-base)return false;
  if(op==DayPercent&&memcmp(p+base+pos,ALTIR_SCRIPT97,len))return false;
  if(op==BerryMinutes&&memcmp(p+base+pos,ALTIR_SCRIPT96,len))return false;
  if(op==Text)for(unsigned j=0;j<len;j++)if(p[base+pos+j]<32||p[base+pos+j]>126)return false;
  work+=w*h;if(work>120000)return false;
 }
 if(combined&&(events!=15||offset(manifest)!=widgets))return false;
 return app?(seen==pages&&counter==hasCounter):events==15;
}
}
