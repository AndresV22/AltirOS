#pragma once
#include "Style.h"
namespace altir {
constexpr int appCount05=17;
// IDs stay stable in saved shortcuts and visibility bits.
constexpr int menuSize08=13;
static auto &menu08=style08.order;
struct Daily05 {
 uint16_t goal,hidden,weight;
 uint8_t stride,low;
 uint32_t date[7],steps[7],hour[25];
 uint8_t level[25];
 void init(){*this=Daily05{};goal=8000;stride=75;low=0;}
 bool valid()const{return (!weight||(weight>=20&&weight<=250))&&goal>=1000&&goal<=30000&&stride>=40&&stride<=120&&low<=30&&!(hidden&4);}
 // Approximate net energy for walking, 2.4 J/kg/m (PMID 31292471).
 uint32_t kcal(uint32_t n)const{
  return (uint64_t(n)*stride*weight*24+2092000)/4184000;
 }
 bool visible(int i)const{return !(hidden&(1u<<(i==16?15:i)));}
 int next(int i,int delta)const{
  int j=0;while(j<menuSize08&&menu08[j]!=i)j++;
  if(j==menuSize08)j=menuSize08-1;
  do{j=cycle(j,delta,menuSize08);}while(!visible(menu08[j]));
  return menu08[j];
 }
 int32_t count(uint32_t d)const{return d&&date[d%7]==d?int32_t(steps[d%7]):-1;}
 void add(uint32_t d,uint32_t n){
  int k=d%7;
  if(date[k]!=d){date[k]=d;steps[k]=0;}
  steps[k]+=n;
 }
 int sample(uint32_t h)const{return h&&hour[h%25]==h?level[h%25]:-1;}
 bool record(uint32_t h,int pct){
  if(sample(h)>=0)return false;
  hour[h%25]=h;level[h%25]=pct;return true;
 }
 // Only use consecutive hourly samples since the last significant rise.
 int remaining(uint32_t h)const{
  int end=sample(h),prev=end,n=0;
  if(end<0)return -1;
  for(int i=1;i<=24;i++){
   int p=sample(h-i);
   if(p<0||prev>p+2)break;
   n=i;prev=p;
  }
  if(n<6||prev-end<5)return -1;
  return (n*end+(prev-end)/2)/(prev-end);
 }
};
struct Sensor05 {
 uint32_t raw,day;
 uint8_t address;
 bool baseline,notified;
 void update(Daily05 &history,uint32_t d,uint32_t reading,bool restart){
  uint32_t diff=baseline&&!restart&&reading>=raw?reading-raw:0;
  // Attribute the interval ending at midnight to yesterday.
  if(day+1==d&&day){history.add(day,diff);diff=0;}
  if(day!=d)diff=0;
  history.add(d,diff);raw=reading;baseline=true;day=d;
 }
};
inline int monday05(int y,int m,int d){
 static const int off[]={0,3,2,5,0,3,5,1,4,6,2,4};
 if(m<3)--y;
 return (y+y/4-y/100+y/400+off[m-1]+d+6)%7;
}
inline int isoWeek05(int y,int m,int day){
 const int elapsed[]={0,31,59,90,120,151,181,212,243,273,304,334};
 int thursday=elapsed[m-1]+day+(m>2&&y%4==0)+3-monday05(y,m,day);
 if(thursday<1){--y;thursday+=365+(y%4==0);}
 if(thursday>365+(y%4==0))return 1;
 return (thursday-1)/7+1;
}
}
