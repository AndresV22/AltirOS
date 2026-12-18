#pragma once
#include "Packet94.h"
// RV32IM interpreter with read-only code and isolated stack and data.
namespace vm94 {
using U=uint32_t;
using I=int32_t;
static constexpr U base=4096, shared=0x30000, top=0x40000;
struct Machine{
 U r[32]{},pc=base;
 const uint8_t *rom;
 U length;
 uint8_t zero[256]{},stack[8192]{};
 Packet94 io{};
 uint8_t *address(U x,U n,bool write=false){
  if(!n)return nullptr;
  if(n<=sizeof(io)&&x-shared<=sizeof(io)-n)return (uint8_t*)&io+(x-shared);
  if(n<=sizeof(stack)&&x-(top-sizeof(stack))<=sizeof(stack)-n)return stack+(x-(top-sizeof(stack)));
  if(!write&&n<=length&&x-base<=length-n)return const_cast<uint8_t*>(rom)+(x-base);
  if(n<=256&&x-base-length<=256-n)return zero+(x-base-length);
  return nullptr;
 }
 bool service(){
  U *a=r+10;
  if(a[7]>1){
   double x,y,z=0;memcpy(&x,a,8);memcpy(&y,a+2,8);
   switch(a[7]){
    case 2:z=x-y;break;case 3:z=x*y;break;case 4:z=x/y;break;
    case 5:z=I(a[0]);break;case 6:z=a[0];break;
    case 7:a[0]=I(x);return true;case 8:a[0]=U(x);return true;
    case 9:a[0]=x<y?-1:x>y;return true;
    case 10:z=sin(x);break;case 11:z=floor(x);break;case 12:z=round(x);break;case 13:z=sqrt(x);break;
    case 14:z=x+y;break;
    default:return false;
   }
   memcpy(a,&z,8);return true;
  }
  int x=a[1],y=a[2],w=a[3],h=a[4],c=a[5]?fg:bg;
  if(a[0]==6){
   auto p=address(a[6],16,true);if(!p)return false;
   tmElements_t t;breakTime(a[1],t);I date[]={t.Day,t.Month,t.Hour,t.Minute};memcpy(p,date,16);return true;
  }
  if(x< -1||x>200||y<0||y>200||w<0||w>200||h<0||h>200)return false;
  switch(a[0]){
   case 1:{
    auto s=address(a[6],80);if(!s||!memchr(s,0,80)||w>6)return false;
    // Astro's legacy module formats DD/MM internally. Adapt only its date labels.
    String caption((char*)s);
    if(locale99().monthFirst&&io.view.page==MoonPage&&caption.length()==5&&caption[2]=='/')
     caption=caption.substring(3)+"/"+caption.substring(0,2);
    if(x<0)mid(caption,y,w,!a[5]);else label(caption,x,y,w,!a[5]);break;}
   case 2:surface().fillRect(x,y,w,h,c);break;
   case 3:surface().drawRect(x,y,w,h,c);break;
   case 4:surface().drawRoundRect(x,y,w,h,a[6],c);break;
   case 5:{
    int stride=(w+7)/8;auto p=address(a[6],stride*h);if(!p)return false;
    if(a[7]==0)surface().drawBitmap(x,y,(const uint8_t*)p,w,h,c);
    else for(int j=0;j<h;j++)for(int i=0;i<w;i++)
     if(p[j*stride+i/8]&(128>>(i%8)))surface().fillRect(x+i*2,y+j*2,2,2,c);
    break;}
   case 7:surface().drawCircle(x,y,w,c);break;
   case 8:surface().fillCircle(x,y,w,c);break;
   default:return false;
  }
  return true;
 }
 bool run(const uint8_t *code,U bytes){
  rom=code;length=bytes;r[2]=top;r[10]=shared;
  for(U budget=3000000;budget;--budget){
   if(!pc)return true;
   if((pc&3)||length<4||pc-base>length-4)return false;
   U ins;memcpy(&ins,rom+(pc-base),4);
   U rd=ins>>7&31,f=ins>>12&7,x=r[ins>>15&31],y=r[ins>>20&31],next=pc+4,v=0;
   U imm=I(ins)>>20,op=ins&127;
   switch(op){
    case 55:v=ins&~4095u;break;
    case 23:v=pc+(ins&~4095u);break;
    case 111:v=next;next=pc+((imm&0xfff00000)|(ins&0xff000)|((ins>>9)&2048)|((ins>>20)&2046));break;
    case 103:v=next;next=(x+imm)&~1u;break;
    case 99:{
     bool take=f<2?x==y:f<6?I(x)<I(y):x<y;
     if(take!=bool(f&1))next=pc+((imm&0xfffff000)|((ins<<4)&2048)|((ins>>20)&2016)|(rd&30));
     rd=0;break;}
    case 3:case 35:{
     bool store=op==35;
     U size=1u<<(f&3);if(size>4)return false;
     auto p=address(x+(store?((imm&~31u)|rd):imm),size,store);if(!p)return false;
     if(store){memcpy(p,&y,size);rd=0;}
     else{memcpy(&v,p,size);if(f==0)v=int8_t(v);if(f==1)v=int16_t(v);}
     break;}
    case 19:case 51:{
     if(op==19)y=imm;
     else if((ins>>25)==1){
      switch(f){
       case 0:v=x*y;break;case 1:v=(int64_t(I(x))*I(y))>>32;break;
       case 2:v=(int64_t(I(x))*y)>>32;break;case 3:v=(uint64_t(x)*y)>>32;break;
       case 4:v=y?int64_t(I(x))/I(y):-1;break;case 5:v=y?x/y:-1;break;
       case 6:v=y?int64_t(I(x))%I(y):x;break;case 7:v=y?x%y:x;break;
      }break;
     }
     switch(f){
      case 0:v=op==51&&(ins>>30&1)?x-y:x+y;break;
      case 1:v=x<<(y&31);break;case 2:v=I(x)<I(y);break;case 3:v=x<y;break;
      case 4:v=x^y;break;case 5:v=(ins>>30&1)?I(x)>>(y&31):x>>(y&31);break;
      case 6:v=x|y;break;case 7:v=x&y;break;
     }break;}
    case 115:if(ins!=115||!service())return false;rd=0;break;
    default:return false;
   }
   if(rd)r[rd]=v;
   pc=next;
  }
  return false;
 }
};
}
