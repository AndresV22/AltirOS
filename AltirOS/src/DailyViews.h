#pragma once
void calendar05(){
 if(!clockOK){title("Calendario");mid("Revisar RTC",82);return;}
 const char *names[]={"Enero","Febrero","Marzo","Abril","Mayo","Junio","Julio","Agosto","Septiembre","Octubre","Noviembre","Diciembre"};
 const char *abbr[]={"LU","MA","MI","JU","VI","SA","DO"};
 int pos=tmYearToCalendar(stamp.Year)*12+stamp.Month-1+ui.field;
 int y=pos/12,m=pos%12+1;
 mid(String(names[m-1])+" "+String(y),5);
 surface().fillRect(143,24,55,19,fg);
 for(int i=0;i<7;i++)label(abbr[i],5+28*i,27,2,i>4);
 surface().drawFastHLine(3,43,194,fg);
 int first=monday05(y,m,1),total=daysIn(y,m);
 for(int i=0;i<total;i++){
  int slot=i+first,x=16+28*(slot%7),top=46+21*(slot/7);
  bool today=!ui.field&&i+1==stamp.Day;
  if(today)surface().fillRect(x-13,top,26,20,fg);
  label(String(i+1),x-(i<9?5:11),top+3,2,today);
 }
 surface().drawFastHLine(3,174,194,fg);
 label(String(days[stamp.Wday-1])+" "+two(stamp.Day)+" "+months[stamp.Month-1],5,183,1);
 label(ui.field?"OK volver a hoy":String("Semana ")+String(isoWeek05(y,m,stamp.Day)),103,183,1);
}
void status05(int y,bool right=false){
 bool alarm=tools04.snooze[0]!=0;
 for(int i=0;i<8;i++)alarm|=schedule04.alarms[i].enabled||tools04.snooze[i]!=0;
 String s;
 if(alarm)s+="ALM ";
 if(tools04.timer.running)s+="TMR ";
 if(tools04.chrono.running)s+="CRO ";
 if(daily.low&&pct05<=daily.low)s+="BAT!";
 if(right)label(s,196-6*glyphCount(s),y,1);else mid(s,y,1);
}
String km05(uint32_t steps){
 uint32_t tenths=(steps*daily.stride+5000)/10000;
 return String(tenths/10)+","+String(tenths%10)+" km";
}
void activity05(bool face){
 auto &g=surface();
 if(face){
  label(String(days[stamp.Wday-1])+" "+two(stamp.Day)+" "+months[stamp.Month-1],7,8);
  String b=String(pct05)+"%";label(b,194-b.length()*12,8);
  g.drawFastHLine(7,29,186,fg);g.fillRoundRect(5,78,190,37,5,fg);
  mid(two(shownHour())+":"+two(stamp.Minute),38,5);
  if(cfg.h12)label(suffix12(),178,48,1);
 }else title("Actividad");
 int n=daily.count(today05);
 if(!stepsOK||n<0){
  if(face)g.fillRect(5,78,190,37,bg);
  mid(clockOK?"Sin lectura":"Revisar RTC",94);
  mid(clockOK?"BMA423":"Fecha y hora",125,1);
 }else{
  int y=face?82:39;
  int percent=int(uint64_t(n)*100/daily.goal);
  String steps=String(n),goal=String(int(daily.goal));
  label(steps,9,y,n>99999?2:3,face);
  label("PASOS",10,y+24,1,face);
  label("META",165,y,1,face);
  label(goal,191-12*goal.length(),y+12,2,face);
  chargeBar(y+37,percent>100?100:percent);
  String kcal=daily.weight?String(int(daily.kcal(n))):String("--");
  label(kcal,9,y+58);label("kcal",12+12*kcal.length(),y+64,1);
  String dist=km05(n);
  int scale=dist.length()>7?1:2;
  label(dist,191-dist.length()*6*scale,y+58,scale);
  if(face)label(String(percent)+"%",10,179,percent>=10000?1:2);
  else{
   mid(String(percent)+"% de la meta",124);
   mid(daily.weight?"Calorías y km estimados":"Para kcal, ajusta tu peso",153,1);
  }
 }
 if(face)status05(183,true);
 else mid("OK o flechas   7 días",181,1);
}
void history05(){
 title("7 días");
 if(!clockOK){mid("Revisar RTC",90);return;}
 uint32_t peak=daily.goal;
 for(int i=0;i<7;i++){int n=daily.count(today05-i);if(n>int(peak))peak=n;}
 int target=130-int(85*daily.goal/peak);
 for(int x=5;x<198;x+=5)surface().drawFastHLine(x,target,3,fg);
 for(int i=0;i<7;i++){
  int n=daily.count(today05-6+i),x=8+27*i;
  int w=(stamp.Wday+i)%7;
  if(n<0)label("-",x+6,119,1);
  else{
   int height=int(uint64_t(n)*85/peak);
   if(height)surface().fillRect(x,131-height,19,height,fg);
   label(String(n),x+10-3*String(n).length(),i%2?162:152,1);
  }
  if(i==6)surface().fillRect(x-2,133,23,15,fg);
  label(days[w],x+1,138,1,i==6);
 }
 surface().drawFastHLine(6,131,188,fg);
 mid(String("Meta ")+String(int(daily.goal))+"   OK hoy",183,1);
}
void power05(){
 title("Batería");
 mid(String(pct05)+"%",37,4);mid(voltage(),73);
 surface().drawRect(8,95,184,51,fg);
 for(int i=0;i<25;i++){
  int a=daily.sample(hour05-24+i);
  if(a<0)continue;
  int x=14+7*i,y=142-43*a/100;
  surface().fillRect(x-1,y-1,3,3,fg);
  int b=daily.sample(hour05-23+i);
  if(i<24&&b>=0)for(int j=1;j<7;j++)surface().fillRect(x+j,142-43*(a*(7-j)+b*j)/700,1,2,fg);
 }
 label("-24 h",8,151,1);label("Ahora",161,151,1);
 int eta=daily.remaining(hour05);
 if(daily.low&&pct05<=daily.low)mid("Batería baja",174);
 else if(eta<0)mid("Sin tendencia de descarga",178,1);
 else mid(String("Aprox. ")+String(eta)+" h",173);
}
void visibility05(){
 title("Menú visible");
 int rows[menuSize08],n=0,pos=0;for(int j=0;j<menuSize08;j++)if(available94(menu08[j])){if(j==ui.pos)pos=n;rows[n++]=j;}
 int start=constrain(pos-2,0,n-5);
 for(int j=0;j<5;j++){
  int i=menu08[rows[start+j]],y=33+28*j;bool on=start+j==pos;
  if(on)surface().fillRect(5,y,190,25,fg);
  label(modules09[i].name,10,y+6,2,on);
  label(i==2?"Fijo":daily.visible(i)?"Sí":"No",157,y+9,1,on);
 }
 mid("OK cambiar    Atrás salir",183,1);
}
