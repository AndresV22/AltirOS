#pragma once
String hh07(double minutes){
 if(minutes<0)return "--:--";
 int n=int(round(minutes));
 return two(n/60)+":"+two(n%60);
}
void skyView07(){
 using namespace sky07;
 if(!clockOK){title("Astronomía");mid("Ajusta la fecha",85);return;}
 bool saved=net06.configured&&net06.place.valid();
 double lat=net06.place.lat,lon=net06.place.lon;
 int zone=zone07();
 uint32_t local=makeTime(stamp)+ui.field*86400UL;
 tmElements_t date;breakTime(local,date);
 double t=(double(local)-zone)/86400-10957.5;
 double day=(floor(local/86400.0)-zone/86400.0)-10957.5;
 const char* names[]={"Luna","Sol","Crepúsculo","Luna local","Fases"};
 label(names[ui.pos],6,5);label(two(date.Day)+"/"+two(date.Month),135,5);
 surface().drawFastHLine(5,24,190,fg);
 if(ui.pos==0){
  moonDisc07(t,72);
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
  mid(net06.configured?net06.place.city:"Sin ciudad",60);
  mid(net06.configured?"WiFi > Sincronizar":"WiFi > Configurar",104,1);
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
  mid(String(net06.place.city)+" UTC"+(zone>=0?"+":"")+String(zone/3600),163,1);
 }
 surface().drawFastHLine(5,177,190,fg);
 mid(String(int(ui.pos)+1)+"/5   ^ v   OK "+(ui.field==7?"hoy":"+1 día"),185,1);
}
