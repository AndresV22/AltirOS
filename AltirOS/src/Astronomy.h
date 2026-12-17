#pragma once
#include <math.h>
// Days from J2000, east positive. Truncated periodic terms, geometric horizon.
namespace sky07 {
const double rad07=0.017453292519943295;
double norm07(double x){return x-360*floor(x/360);}
double sn07(double x){return sin(norm07(x)*rad07);}
double cs07(double x){return sn07(90+x);}
double elong07(double t){
 const double D=297.8501921+12.19074912*t,M=357.5291092+.98560028*t,L=134.9633964+13.06499295*t,F=93.272095+13.22935024*t;
 return norm07(D+6.289*sn07(L)+1.274*sn07(2*D-L)+.658*sn07(2*D)+.214*sn07(2*L)-2.1*sn07(M)-.114*sn07(2*F)+.059*sn07(2*D-2*L)+.057*sn07(2*D-M-L)+.053*sn07(2*D+L)+.046*sn07(2*D-M)-.035*sn07(D)-.031*sn07(M+L)+.011*sn07(M-L)-.02*sn07(2*M));
}
double phase07(double t,double target){
 double u=t+norm07(target-elong07(t))/12.19075;
 for(int i=0;i<6;i++)u+=(norm07(target-elong07(u)+180)-180)/12.19075;
 return u;
}
double age07(double t){
 double u=t-elong07(t)/12.19075;
 for(int i=0;i<6;i++)u+=(norm07(180-elong07(u))-180)/12.19075;
 return t-u;
}
double height07(double t,double lat,double lon,bool moon){
 const double m=357.5291092+.98560028*t;
 double lambda=280.46646+.98564736*t+1.9146*sn07(m)+.020*sn07(2*m);
 double b=0;
 if(moon){
  const double f=93.272095+13.22935024*t,l=134.9633964+13.06499295*t,d=297.8501921+12.19074912*t;
  lambda+=elong07(t);
  b=5.128*sn07(f)+.280*sn07(l+f)+.277*sn07(l-f)+.173*sn07(2*d-f)+.055*sn07(2*d-l+f)+.046*sn07(2*d-l-f)+.033*sn07(2*d+f)+.017*sn07(2*l+f);
 }
 const double e=23.43929-.000000356*t,h=280.460618+360.98564736629*t+lon;
 const double x=cs07(b)*cs07(lambda),y=cs07(b)*sn07(lambda),z=sn07(b);
 return sn07(lat)*(y*sn07(e)+z*cs07(e))+cs07(lat)*(x*cs07(h)+(y*cs07(e)-z*sn07(e))*sn07(h));
}
struct Pair07{double rise,set,minutes;};
Pair07 events07(double day,double lat,double lon,bool moon,double limit){
 const double cut=sn07(limit);
 double prev=height07(day,lat,lon,moon)-cut;
 double rise=-1,set=-1,minutes=0;
 for(int i=15;i<=1440;i+=15){
  const double val=height07(day+i/1440.0,lat,lon,moon)-cut;
  if((prev>=0)!=(val>=0)){
   double lo=i-15,hi=i;
   for(int j=0;j<7;j++){
    const double pivot=(lo+hi)/2;
    if((height07(day+pivot/1440,lat,lon,moon)>=cut)==(prev>=0))lo=pivot;
    else hi=pivot;
   }
   const double at=(lo+hi)/2;
   if(val>=0){rise=at;minutes+=i-at;}
   else{set=at;minutes+=at-i+15;}
  }else if(val>=0)minutes+=15;
  prev=val;
 }
 return {rise,set,minutes};
}
}
