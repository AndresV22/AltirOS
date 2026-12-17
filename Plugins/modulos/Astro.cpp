#include "api.h"
#include "math.h"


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
static const uint8_t moonMap[] PROGMEM={0,0,0,0,63,252,0,0,0,0,0,0,0,5,221,221,192,0,0,0,0,0,0,63,255,255,252,0,0,0,0,0,0,119,119,95,119,0,0,0,0,0,3,255,255,225,255,192,0,0,0,0,13,221,253,196,253,208,0,0,0,0,63,255,255,206,255,252,0,0,0,0,87,117,119,113,215,86,0,0,0,1,255,255,255,255,255,255,128,0,0,1,221,221,223,253,221,223,192,0,0,7,255,255,255,255,255,250,224,0,0,7,87,119,119,123,247,120,80,0,0,31,255,255,255,241,255,251,184,0,0,31,253,255,253,217,255,221,188,0,0,127,255,255,255,255,255,255,254,0,0,119,119,119,119,119,247,87,85,0,0,255,255,255,255,255,255,255,255,0,1,223,223,223,221,253,255,255,253,128,3,255,255,255,255,255,255,235,255,192,3,87,121,119,119,119,87,113,247,64,7,255,245,255,255,254,171,235,255,224,5,125,223,255,255,221,71,214,125,192,14,255,255,255,255,250,234,234,191,240,6,55,119,119,247,117,21,82,23,112,30,127,175,255,255,238,170,170,175,248,31,223,87,255,253,245,100,85,221,248,63,174,171,255,255,26,174,170,127,252,23,23,21,127,247,87,21,122,53,116,62,170,171,255,255,30,174,250,170,252,92,68,71,223,223,253,85,127,117,92,122,170,173,255,243,251,174,255,234,174,118,21,24,255,97,55,93,247,81,22,120,170,170,255,237,159,255,254,170,174,84,87,93,255,241,79,223,255,84,76,244,170,191,255,254,223,255,255,170,171,90,23,119,119,255,31,127,245,81,19,254,171,191,255,255,255,254,234,170,171,212,71,95,127,221,255,255,84,68,69,250,170,170,255,255,255,255,170,170,171,81,23,81,87,119,127,125,81,1,151,250,170,170,190,170,191,254,170,174,175,252,84,69,84,85,87,245,85,84,71,250,170,170,170,170,175,254,170,170,175,85,81,17,21,21,95,117,19,145,23,254,170,170,171,234,255,254,187,106,175,95,244,84,87,255,247,249,212,197,85,127,250,170,175,255,235,241,234,106,174,113,113,17,23,119,81,241,117,145,20,122,186,170,171,254,170,255,250,170,174,85,85,84,85,253,69,127,245,68,86,122,174,170,175,254,186,239,251,170,174,48,23,21,117,127,209,85,113,48,20,58,175,170,234,255,250,174,250,170,172,28,93,215,84,95,213,85,117,84,92,26,175,254,170,190,170,174,170,186,232,21,87,119,83,85,21,21,81,9,24,15,255,254,170,174,170,170,170,202,176,15,253,253,69,93,84,85,85,117,80,7,255,254,170,170,250,174,170,170,224,7,87,119,17,21,137,149,113,17,96,3,255,254,170,174,138,174,170,170,192,1,221,223,197,85,116,68,85,85,192,1,255,255,234,190,171,174,175,175,128,0,119,119,117,117,81,5,23,87,0,0,255,255,254,250,170,174,171,191,0,0,95,221,223,245,85,69,93,92,0,0,63,255,255,250,170,174,255,252,0,0,23,119,119,87,81,17,117,80,0,0,15,255,255,255,234,170,255,240,0,0,5,223,253,255,213,93,223,192,0,0,3,255,255,255,231,191,255,192,0,0,1,119,119,87,67,87,87,0,0,0,0,127,254,170,190,171,254,0,0,0,0,61,244,68,68,85,220,0,0,0,0,15,255,170,186,191,240,0,0,0,0,1,85,119,119,119,64,0,0,0,0,0,255,255,255,255,0,0,0,0,0,0,29,221,221,220,0,0,0,0,0,0,7,255,255,224,0,0,0,0,0,0,0,23,84,0,0,0,0};

#define GxEPD_BLACK (q.ink)
#define GxEPD_WHITE (!q.ink)
double light07(double t){
 using namespace sky07;
 return cs07(elong07(t))*cs07(5.128*sn07(93.272095+13.22935024*t));
}
String phaseName07(double t){
 double a=sky07::elong07(t);
 return a<7||a>=353?"Nueva":a<83?"Creciente":a<97?"Cuarto crec.":a<173?"Gibosa crec.":a<187?"Llena":a<263?"Gibosa meng.":a<277?"Cuarto meng.":"Menguante";
}
void pixel(int x,int y,int c){call(2,x,y,1,1,c);}
void moonDisc07(Packet94 &q,double t,int cy){
 double a=sky07::elong07(t),v=light07(t);
 call(7,100,cy,42);call(8,100,cy,40,0,GxEPD_BLACK);
 for(int row=0;row<80;row++){
  double half=sqrt(1600-(row-39.5)*(row-39.5));
  int width=round(half*(1-v)),x0=a<180?40-round(half):40+round(half)-width;
  for(int x=x0;x<x0+width;x++)
   if(x>=0&&x<80&&(moonMap[row*10+x/8]&(128>>(x%8))))pixel(60+x,cy-40+row,GxEPD_WHITE);
 }
}
void lunarView(Packet94 &q,String time,String day){
 double t=(double(q.local)-q.zone)/86400-10957.5;
 for(int i=0;i<34;i++){
  int x=7+i*71%187,y=5+i*37%83;
  if(x<51||x>149){pixel(x,y,fg);if(i%4==0){
   surface().fillRect(x,y-2,1,5,fg);surface().drawFastHLine(x-2,y,5,fg);}}
 }
 moonDisc07(q,t,47);
 String phase=phaseName07(t);double v=light07(t);
 mid(phase+" "+String(int(round(50*(1-v))))+"%",98);
 mid(time,124,4);surface().fillRect(0,169,200,31,fg);mid(day,177,2,true);
}

String hh07(double minutes){
 if(minutes<0)return "--:--";
 int n=int(round(minutes));
 return two(n/60)+":"+two(n%60);
}
ENTRY{
 auto &ui=q.view;
 if(q.face){lunarView(q,q.time,q.day);return;}
 if(q.key){
  if(q.key==Back)ui.go(Menu);
  else if(q.key==Accept)ui.field=(ui.field+1)%8;
  else ui.pos=cycle(ui.pos,q.key==Up?-1:1,5);
  return;
 }
 using namespace sky07;
 if(!q.local){title("Astronomía");mid("Ajusta la fecha",85);return;}
 bool saved=q.saved;
 double lat=q.lat,lon=q.lon;
 int zone=q.zone;
 uint32_t local=q.local+ui.field*86400UL;
 tmElements_t date;breakTime(local,date);
 double t=(double(local)-zone)/86400-10957.5;
 double day=(floor(local/86400.0)-zone/86400.0)-10957.5;
 const char* names[]={"Luna","Sol","Crepúsculo","Luna local","Fases"};
 label(names[ui.pos],6,5);label(two(date.Day)+"/"+two(date.Month),135,5);
 surface().drawFastHLine(5,24,190,fg);
 if(ui.pos==0){
  moonDisc07(q,t,72);
  mid(phaseName07(t),120);
  mid(String(int(round(50*(1-light07(t)))))+"% iluminada",141);
  int age=int(floor(age07(t)));mid("Edad "+String(age)+(age==1?" día":" días"),163,1);
 }else if(ui.pos==4){
  const char* phase[]={"Nueva","Crec.","Llena","Meng."};
  int first=int(elong07(t)/90)+1;
  for(int i=0;i<4;i++){
   int k=(first+i)%4;
   double u=phase07(t,90*k);
   tmElements_t p;breakTime(uint32_t(round((u+10957.5)*1440+zone/60.0))*60UL,p);
   int y=38+30*i;
   label(phase[k],5,y);label(two(p.Day)+"/"+two(p.Month),73,y);
   label(two(p.Hour)+":"+two(p.Minute),145,y+4,1);
  }
  mid("Próximas fases - hora local",163,1);
 }else if(!saved){
  mid(q.configured?q.city:"Sin ciudad",60);
  mid(q.configured?"WiFi > Sincronizar":"WiFi > Configurar",104,1);
 }else{
  if(ui.pos==2){
   const char* kind[]={"Civil","Náut.","Astr."};
   label("ALBA",23,33,1);label("FIN",157,33,1);
   for(int i=0;i<3;i++){
    auto e=events07(day,lat,lon,false,-6*(i+1));
    int y=53+34*i;label(hh07(e.rise),5,y);label(kind[i],85,y+4,1);label(hh07(e.set),136,y);
   }
  }else{
   bool moon=ui.pos==3;
   auto e=events07(day,lat,lon,moon,moon?.125:-.833);
   label("SALIDA",31,39,1);label("PUESTA",131,39,1);
   label(hh07(e.rise),6,57,3);label(hh07(e.set),106,57,3);
   surface().drawFastHLine(10,95,180,fg);
   surface().fillRect(10,91,2,9,fg);surface().fillRect(188,91,2,9,fg);
   int start=e.rise<0?0:round(e.rise/8),end=e.set<0?180:round(e.set/8);
   if(e.minutes>0){
    if(end>start)surface().fillRect(10+start,92,end-start,7,fg);
    else{if(end)surface().fillRect(10,92,end,7,fg);if(start<180)surface().fillRect(10+start,92,180-start,7,fg);}
   }
   mid(moon?"SOBRE EL HORIZONTE":"LUZ DEL DÍA",114,1);
   mid(hh07(e.minutes),129,3);
  }
  mid(String(q.city)+" UTC"+(zone>=0?"+":"")+String(zone/3600),163,1);
 }
 surface().drawFastHLine(5,177,190,fg);
 mid(String(int(ui.pos)+1)+"/5   ^ v   OK "+(ui.field==7?"hoy":"+1 día"),185,1);
}
