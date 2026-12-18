#pragma once
// Widgets de Studio. Las coordenadas y los formatos llegan validados por Plugin091.
static double lunarTime(){
 return (double(makeTime(stamp))-zone07())/86400-10957.5;
}
static int lunarPercent(){
 return int(round(50*(1-light07(lunarTime()))));
}
static String calendarLabel(int format){
 String d=two(stamp.Day),m=two(stamp.Month),y=String(tmYearToCalendar(stamp.Year));
 switch(format){
  case 0:return d+"/"+m+"/"+y;
  case 1:return m+"/"+d+"/"+y;
  case 2:return d+"/"+m;
  case 3:return m+"/"+d;
  case 4:return y+"-"+m+"-"+d;
  case 5:return days[stamp.Wday-1];
  case 6:return d;
  case 7:return months[stamp.Month-1];
  case 8:return y;
  case 9:return d+" "+months[stamp.Month-1];
  case 10:return d+"/"+m+"/"+y.substring(2);
  case 11:return m+"/"+d+"/"+y.substring(2);
  default:return m;
 }
}
// Devuelve píxeles completos desde el inicio del intervalo local.
static int barWidth(int kind,int width,int minute){
 int year=tmYearToCalendar(stamp.Year);
 int elapsed=stamp.Day-1;
 switch(kind){
  case PowerBar:return width*batteryPercent()/100;
  case MoonBar:return width*lunarPercent()/100;
  case HourBar:return width*stamp.Minute/60;
  case DayBar:return width*minute/1440;
  case WeekBar:return width*(((stamp.Wday+5)%7)*1440+minute)/10080;
  case MonthBar:return width*(elapsed*1440+minute)/(daysIn(year,stamp.Month)*1440);
  default:
   for(int m=1;m<stamp.Month;m++)elapsed+=daysIn(year,m);
   return width*(elapsed*1440+minute)/((337+daysIn(year,2))*1440);
 }
}
static void drawSymbol(int x,int y,int scale,int kind,uint16_t ink){
 static const uint8_t icons[][8]={
  {0,126,66,67,67,66,126,0},
  {12,12,48,90,24,36,68,8},
  {24,60,126,255,126,60,24,24},
  {0,102,255,255,126,60,24,0},
  {36,126,255,66,90,82,66,126},
  {24,24,60,60,126,126,60,0},
  {24,90,60,231,231,60,90,24},
  {0,56,68,198,129,129,126,0},
  {0,126,129,60,66,24,0,24},
  {16,48,96,254,12,24,48,32},
  {24,36,66,153,153,66,36,24},
  {16,40,68,146,146,68,40,16},
  {24,60,126,219,24,24,88,48},
  {16,56,124,254,16,16,56,0}
 };
 for(int row=0;row<8;row++)for(int col=0;col<8;col++)
  if(icons[kind][row]&(128>>col))surface().fillRect(x+col*scale,y+row*scale,scale,scale,ink);
 if(kind==0){
  int fill=(4*scale*batteryPercent()+50)/100;
  if(fill)surface().fillRect(x+2*scale,y+3*scale,fill,2*scale,ink);
 }
}
// Mapa de 96 × 96 generado con lunarTerrain(48) del simulador. Sur arriba.
static const uint8_t terrain98[]={
 0,0,0,0,0,127,254,0,0,0,0,0,0,0,0,0,13,221,223,208,0,0,0,0,
 0,0,0,0,127,255,255,254,0,0,0,0,0,0,0,1,119,87,119,119,64,0,0,0,
 0,0,0,15,255,255,255,255,240,0,0,0,0,0,0,29,253,255,228,255,252,0,0,0,
 0,0,0,255,255,255,235,191,255,0,0,0,0,0,1,117,119,119,99,55,119,64,0,0,
 0,0,7,255,255,255,247,127,255,224,0,0,0,0,29,221,223,253,223,221,223,216,0,0,
 0,0,63,255,255,255,255,255,255,252,0,0,0,0,87,119,117,117,119,119,215,244,0,0,
 0,0,255,255,255,255,255,255,255,167,0,0,0,1,221,223,253,223,255,223,255,131,128,0,
 0,3,255,255,255,255,250,255,255,173,192,0,0,7,119,119,117,119,250,247,117,85,64,0,
 0,15,255,255,255,255,255,255,255,237,240,0,0,29,223,223,221,253,255,255,253,223,248,0,
 0,63,255,255,255,255,255,255,255,255,252,0,0,87,119,119,119,119,119,247,119,119,84,0,
 0,127,255,255,255,255,255,255,255,255,254,0,0,221,221,255,255,221,255,255,253,221,221,0,
 1,255,255,255,255,255,255,255,254,191,255,128,1,119,87,151,247,119,255,87,119,23,119,0,
 3,255,255,95,255,255,255,170,190,187,255,192,1,205,223,191,253,253,253,117,93,71,255,192,
 7,191,255,255,255,255,254,170,190,186,255,224,7,63,119,119,247,119,117,17,21,49,119,64,
 15,111,255,255,255,255,254,170,174,170,255,240,13,29,247,93,223,253,213,69,85,69,125,208,
 31,235,234,191,255,255,250,170,174,170,255,248,23,85,209,87,119,119,29,1,87,31,119,112,
 31,171,170,191,255,255,27,174,175,178,251,248,29,85,196,95,255,255,93,84,95,213,213,220,
 62,170,170,191,255,255,30,170,191,245,170,252,21,17,17,23,255,127,253,147,87,123,21,116,
 126,170,170,255,255,243,254,170,175,254,170,190,95,69,68,71,221,229,255,85,95,253,68,92,
 125,170,170,183,255,205,31,170,191,250,170,174,80,145,209,79,119,69,47,119,119,253,16,22,
 122,170,234,255,255,226,239,255,255,254,170,174,248,68,85,221,255,254,205,255,253,213,68,69,
 253,170,255,255,255,255,31,255,255,170,170,171,87,17,119,119,247,247,247,119,117,21,1,19,
 250,170,239,255,255,255,255,255,238,170,170,171,220,69,117,119,255,255,255,223,213,84,84,93,
 250,170,234,171,255,255,255,255,234,170,170,171,117,17,85,81,119,247,247,127,81,17,17,87,
 254,170,170,170,254,170,175,255,170,170,186,175,221,85,84,85,117,70,87,255,84,84,116,93,
 254,170,170,170,170,170,235,254,170,170,170,175,117,17,17,21,21,17,31,119,81,17,17,21,
 254,170,170,170,254,170,175,254,234,174,170,175,223,84,68,84,95,87,255,255,244,90,69,85,
 255,190,170,170,191,255,255,254,122,182,170,175,119,117,17,17,87,119,117,126,61,83,17,22,
 122,254,170,170,175,255,170,252,186,174,170,174,92,93,69,85,95,221,85,126,127,85,68,84,
 122,174,170,170,175,254,170,255,254,170,170,174,81,23,17,17,87,117,81,87,119,81,17,22,
 58,175,170,170,255,254,170,190,191,234,170,172,60,85,213,85,247,221,213,117,95,87,84,92,
 58,171,234,171,171,255,238,174,175,170,234,188,16,23,117,21,85,247,245,85,95,81,1,16,
 30,171,255,238,170,190,174,170,186,234,171,184,28,71,223,213,69,125,85,77,85,84,197,88,
 15,171,255,234,170,190,170,170,170,171,106,176,5,23,119,113,85,85,81,17,29,84,65,48,
 7,255,255,250,170,174,170,186,170,171,170,224,5,223,223,245,68,93,117,68,85,85,69,192,
 3,255,255,250,170,190,202,170,170,170,171,192,3,119,119,117,17,21,149,17,21,21,19,64,
 1,255,255,250,170,170,138,170,170,234,171,128,1,253,253,252,85,85,124,69,85,85,85,128,
 0,255,255,254,170,186,170,170,171,170,175,0,0,119,85,119,149,117,85,17,19,81,118,0,
 0,127,255,255,170,234,170,170,171,250,254,0,0,29,223,223,245,213,69,68,69,221,220,0,
 0,31,255,255,255,250,170,170,175,255,248,0,0,7,119,119,119,117,17,21,87,119,112,0,
 0,7,255,255,255,254,170,170,175,255,224,0,0,1,221,253,221,255,213,85,95,221,192,0,
 0,1,255,255,255,255,234,171,255,255,128,0,0,0,87,117,119,119,117,81,119,85,0,0,
 0,0,127,255,255,255,242,171,255,254,0,0,0,0,29,223,221,253,225,221,255,252,0,0,
 0,0,31,255,255,170,162,171,255,248,0,0,0,0,7,87,117,16,17,17,87,96,0,0,
 0,0,3,255,250,170,170,170,191,192,0,0,0,0,0,223,221,69,68,69,221,0,0,0,
 0,0,0,63,255,255,191,255,252,0,0,0,0,0,0,7,117,119,87,117,112,0,0,0,
 0,0,0,3,255,255,255,255,192,0,0,0,0,0,0,0,95,221,221,220,0,0,0,0,
 0,0,0,0,15,255,255,240,0,0,0,0,0,0,0,0,0,85,118,0,0,0,0,0
};
static bool visibleTerrain(int col,int row,int diameter,bool north){
 if(diameter<48)return true;
 int i=(row*96/diameter)*96+col*96/diameter;
 if(north)i=96*96-1-i;
 return terrain98[i/8]&(128>>(i%8));
}
// El terminador lunar se proyecta sobre cada fila. El bit de orientación invierte los hemisferios.
static void disk(int x,int y,int diameter,bool option,bool moon,uint16_t ink,uint16_t paper){
 const double time=moon?lunarTime():0;
 const double phase=moon?light07(time):0;
 const bool left=moon&&((sky07::elong07(time)<180)!=option);
 for(int row=0;row<diameter;row++){
  int dy=2*row+1-diameter;
  int span=diameter*diameter-dy*dy;
  int edge=int(sqrt(span));
  int start=(diameter-edge)/2;
  int end=diameter-start;
  if(!moon&&option){surface().drawFastHLine(x+start,y+row,end-start,ink);continue;}
  for(int col=start;col<end;col++){
   int dx=2*col+1-diameter;
   bool rim=diameter<=2||dx*dx+dy*dy>=(diameter-2)*(diameter-2);
   if(rim)surface().drawPixel(x+col,y+row,ink);
   else if(moon)surface().drawPixel(x+col,y+row,(left?-dx:dx)>phase*edge&&visibleTerrain(col,row,diameter,option)?paper:ink);
  }
 }
}

// Dibuja un dial en un cuadrado de lado d. El ángulo se mide desde las doce.
static void analogDial98(int x,int y,int d,int style,int minuteOfDay,uint16_t ink){
 const int radius=(d-1)/2;
 const int cx=x+d/2,cy=y+d/2;
 const int marks=style&3,hands=(style>>2)&3;
 const bool outline=style&16;
 auto &g=surface();
 if(outline)g.drawCircle(cx,cy,radius,ink);
 const int reach=radius-(outline?2:0);
 // Desplazar sobre el eje menor mantiene las diagonales sin huecos.
 auto stroke=[&](double turns,int start,int end,int halfWidth){
  double angle=turns*6.283185307179586;
  double sx=sin(angle),sy=-cos(angle);
  const bool horizontal=fabs(sx)>=fabs(sy);
  for(int k=-halfWidth;k<=halfWidth;k++){
   const int ox=cx+(horizontal?0:k),oy=cy+(horizontal?k:0);
   g.drawLine(ox+lround(start*sx),oy+lround(start*sy),
              ox+lround(end*sx),oy+lround(end*sy),ink);
  }
 };
 int ticks=marks==1?4:marks==2?12:marks==3?60:0;
 for(int j=0;j<ticks;j++){
  bool major=(4*j)%ticks==0;
  bool hour=(12*j)%ticks==0;
  int length=major?reach/7:hour?reach/10:reach/25;
  stroke(double(j)/ticks,reach-max(1,length),reach,major&&d>=104?1:0);
 }
 const int tail=hands==2?-reach/6:0;
 const int weight=hands==0?0:d/80;
 stroke(double(minuteOfDay%720)/720,tail,reach*54/100,weight);
 stroke(double(minuteOfDay%60)/60,tail,reach*81/100,weight/2);
 g.fillCircle(cx,cy,max(1,d/48),ink);
}
