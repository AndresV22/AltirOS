#pragma once
// V3 groups V1 components. Validate the file before accessing component views.
#include "Plugin091.h"
namespace package98 {
inline unsigned read16(const uint8_t *p){return p[0]+256u*p[1];}
struct Part {const uint8_t *data,*icon;size_t size;};
inline Part part(const uint8_t *p,size_t n,bool app,int index){
 if(!p||n<32||index<0)return {};
 if(p[4]==1)return index==0?Part{p,nullptr,n}:Part{};
 // Official RV32 modules have no component table.
 if(p[4]!=3||p[5]!=4||index>=p[app?14:15])return {};
 if(33u+6u*(p[14]+p[15])>n)return {};
 auto q=p+33+6*(index+(app?0:p[14]));
 unsigned pos=read16(q),len=read16(q+2),icon=read16(q+4);
 if(len<44||pos+len>n-4||(icon&&icon+128>n-4))return {};
 return {p+pos,icon?p+icon:nullptr,len};
}
// Validate the container, shared resources, and component permissions.
inline bool valid(const uint8_t *p,size_t n){
 if(n<43||n>65535||memcmp(p,"ALTR\3\4",6)||p[7]!=15||p[8]||p[9]!=9||(p[10]<8||p[10]>10)||
    !(p[11]|p[12]|p[13])||p[14]>3||p[15]>3||!(p[14]+p[15])||p[31]||p[32]>63)return false;
 for(int i=16;i<32;i++){
  int c=p[i];
  if(i>16&&!p[i-1]&&c)return false;
  if(!(c>='a'&&c<='z')&&!(i>16&&(!c||c=='-'||(c>='0'&&c<='9'))))return false;
 }
 uint32_t sum=plugin091::crc(p,n-4);
 if(memcmp(&sum,p+n-4,4))return false;
 unsigned cursor=33+6*(p[14]+p[15]),permissions=0;
 if(cursor>n-4)return false;
 for(int j=0;j<p[14]+p[15];j++){
  auto q=p+33+j*6;
  unsigned pos=read16(q),len=read16(q+2),icon=read16(q+4);
  if(pos!=cursor||pos+len>n-4||!plugin091::valid(p+pos,len,p[14]==1&&j==0)||(p[pos+9]==9&&p[pos+10]>p[10])||p[pos+5]!=(j<p[14]?2:1))return false;
  permissions|=p[pos+6];cursor+=len;
  for(int k=0;k<j;k++)if(!memcmp(p+pos+16,p+read16(p+33+k*6)+16,16))return false;
  if(icon){
   bool shared=false;
   for(int k=0;k<j;k++)if(read16(p+37+k*6)==icon)shared=true;
   if(!shared){if(icon!=cursor||cursor+128>n-4)return false;cursor+=128;}
  }
 }
 return cursor==n-4&&permissions==p[6];
}
}
