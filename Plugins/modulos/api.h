#pragma once
#include "../../AltirOS/src/Packet94.h"
using namespace altir;
#define PROGMEM
#define fg 1
#define bg 0
extern "C" int call(int op,int x=0,int y=0,int w=0,int h=0,int c=1,int ptr=0,int scale=0);
asm(".text; .global call; call: ecall; ret");
extern "C" void *memset(void *s,int c,size_t n){for(size_t i=0;i<n;i++)((char*)s)[i]=c;return s;}
extern "C" void *memcpy(void *s,const void *b,size_t n){for(size_t i=0;i<n;i++)((char*)s)[i]=((char*)b)[i];return s;}
struct String{
 char s[80]={};
 String(const char *p=""){add(p);}
 String(char c){s[0]=c;}
 String(int n){int i=0;unsigned u=n<0?-n:n;if(n<0)s[i++]='-';unsigned d=1;while(u/d>9)d*=10;do{s[i++]='0'+u/d%10;d/=10;}while(d);}
 int length()const{return __builtin_strlen(s);}
 void add(const char *p){int i=length();while(i<79&&*p)s[i++]=*p++;}
 friend String operator+(String a,const String &b){a.add(b.s);return a;}
};
extern "C" size_t strlen(const char *p){size_t i=0;while(p[i])i++;return i;}
void label(const String &s,int x,int y,int size=2,bool inv=false){call(1,x,y,size,0,!inv,(int)s.s);}
void mid(const String &s,int y,int size=2,bool inv=false){label(s,-1,y,size,inv);}
void title(const String &s){mid(s,6);call(2,8,26,184,1);}
struct Surface{
 void fillRect(int x,int y,int w,int h,int c){call(2,x,y,w,h,c);}
 void drawRect(int x,int y,int w,int h,int c){call(3,x,y,w,h,c);}
 void drawRoundRect(int x,int y,int w,int h,int r,int c){call(4,x,y,w,h,c,r);}
 void drawFastHLine(int x,int y,int w,int c){fillRect(x,y,w,1,c);}
 void drawBitmap(int x,int y,const uint8_t *p,int w,int h,int c,int scale=0){call(5,x,y,w,h,c,(int)p,scale);}
};
Surface g;
Surface& surface(){return g;}
#define ENTRY extern "C" __attribute__((section(".start"))) void run(Packet94 &q)
