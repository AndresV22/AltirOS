#pragma once
// Render verified layers on the display or preview.
#include "Plugin091.h"

#include "LCD093.h"
#include "Berry98.h"
namespace plugin091 {
static Event event=Open;
static Shared103 shared103;
static uint8_t appKey98;
RTC_DATA_ATTR static uint64_t pulseAt98;
RTC_DATA_ATTR static int failedSlot98;
RTC_DATA_ATTR static uint8_t consecutive98;

// A failed script never publishes a partial frame or a vibration.
static void apply98(const BerryFrame98 &frame,bool inverse){
 auto &g=surface();
 auto color=inverse?bg:fg;
 static const uint8_t icon[]={0x18,0x3c,0x7e,0xdb,0x18,0x18,0x3c,0x7e};
 for(int i=0;i<frame.count;i++){
  const auto &d=frame.draw[i];
  switch(d.kind){
   case 1:g.drawPixel(d.x,d.y,color);break;
   case 2:g.fillRect(d.x,d.y,d.a,d.b,color);break;
   case 3:{
    bool prior=bold08;bold08=false;
    label(d.text,d.x,d.y,d.a,inverse);
    if(d.value)label(d.text,d.x+1,d.y,d.a,inverse);
    bold08=prior;break;}
   case 4:g.drawLine(d.x,d.y,d.a,d.b,color);break;
   case 5:g.drawRect(d.x,d.y,d.a,d.b,color);break;
   case 6:g.drawCircle(d.x,d.y,d.a,color);break;
   case 7:g.fillCircle(d.x,d.y,d.a,color);break;
   case 8:if(d.value)g.fillRect(d.x,d.y,d.a*d.value/100,d.b,color);break;
   case 9:g.drawBitmap(d.x,d.y,icon,8,8,color);break;
  }
 }
 if(frame.pulse&&cfg.vibe&&appKey98==Accept&&!tools04.ring){
  uint64_t now=elapsedClock04();
  if(!pulseAt98||now<pulseAt98||now-pulseAt98>=1000){
   pulseAt98=now;
   pinMode(VIB_MOTOR_PIN,OUTPUT);digitalWrite(VIB_MOTOR_PIN,HIGH);
   delay(frame.pulse);digitalWrite(VIB_MOTOR_PIN,LOW);
  }
 }
}
#include "StudioWidgets.h"
// manager092::read already checked the CRC and instruction bounds.
bool renderVerified(const uint8_t *p,size_t size,Event reason,int count=0,bool app=false){
 if(!p||size<44||p[4]!=1)return false;
 const auto assets=p+32+8*p[14]+(p[5]==4?8:0);
 const int minuteOfDay=stamp.Hour*60+stamp.Minute;
 int steps=(p[6]&ActivityData)?daily.count(today05):-1;
 for(int i=0;i<p[14];i++){
  const auto q=p+32+8*i;
  if(p[5]==4){
   int target=q[1]&112;
   if(app?target==16:target==0)continue;
   if((app||target!=32)&&!(q[1]&reason))continue;
  }else if(!(q[1]&reason))continue;
  int x=q[2],y=q[3],a=q[4],b=q[5];
  bool inverse=q[1]&128;
  auto color=inverse?bg:fg;
  const auto data=assets+offset(q);
  String s;
  switch(q[0]){
   case AlarmIcon:case ChronoIcon:case TimerIcon:case ChimeIcon:{
    // Inactive indicators leave the underlying layer visible.
    static const uint8_t icons[4][8]={
     {24,60,66,66,66,126,0,24}, {60,24,126,153,153,129,66,60},
     {126,66,36,24,24,36,90,126}, {0,36,90,90,90,90,36,0}
    };
    bool active=false;
    if(q[0]==AlarmIcon){
     for(const auto &alarm:schedule04.alarms)active|=alarm.enabled;
    }else if(q[0]==ChronoIcon)active=tools04.chrono.running;
    else if(q[0]==TimerIcon)active=tools04.timer.running;
    else active=schedule04.chime!=0;
    if(active)for(int row=0;row<8;row++)for(int col=0;col<8;col++)
     if(icons[q[0]-AlarmIcon][row]&(128>>col))surface().fillRect(x+col*a,y+row*a,a,a,color);
    continue;}
   case BerryStatus:{
    bool alarm=false;
    for(const auto &entry:schedule04.alarms)alarm|=entry.enabled;
    String row=String(alarm?"A":"-")+" "+(tools04.chrono.running?"C":"-")+" "+(tools04.timer.running?"T":"-")+" "+(schedule04.chime?"S":"-");
    label(row,x,y,a,inverse);
    label(net06.weather.updated?String(int(net06.weather.temp))+" C":String("Luna ")+String(lunarPercent())+"%",x,y+22,a,inverse);
    continue;}
   case ScriptApp:case BerryApp:{
    bool alarm=false;
    for(const auto &item:schedule04.alarms)alarm|=item.enabled;
    const auto &weather=net06.weather;
    int moon=int(round(50*(1-light07((double(makeTime(stamp))-zone07())/86400-10957.5))));
    BerrySnapshot98 inputs={stamp.Hour,stamp.Minute,stamp.Day,stamp.Month,batteryPercent(),steps,
     int(daily.goal),weather.updated?constrain(int(weather.temp),-999,999):0,moon,reason,
     uint8_t(alarm),uint8_t(tools04.chrono.running),uint8_t(tools04.timer.running),
     uint8_t(schedule04.chime!=0),uint8_t(weather.updated!=0)};
    inputs.app=app;inputs.page=app?ui.field:0;inputs.key=app?appKey98:0;
    if(app)inputs.event=appKey98?Button:Open;
    BerryFrame98 frame{};
    inputs.language=language99;
    if(q[0]==ScriptApp){
     if(!app||size<46||!script10::valid(data,size-44,p[6]))return false;
     inputs.state=count;inputs.target=shared103.goal;inputs.daily=shared103.daily;
     if(!berryScript10(&inputs,&frame,(const char*)data))return false;
     if(appKey98==Accept&&strcmp(manager092::action('P',ui.pos/3,frame.state),"OK"))return false;
     ui.values[4]=frame.state;
    }else if(!berryFrame98(&inputs,&frame))return false;
    apply98(frame,inverse);
    for(int row=0;row<2;row++)if(frame.mask&(1u<<row))label(frame.rows[row],x,y+row*22,a,inverse);
    continue;}
   case Temperature:s=net06.weather.updated?String(constrain(int(net06.weather.temp),-999,999))+" C":String("-- C");break;
   case MoonLight:s=String(lunarPercent())+"%";break;
   case DayPercent:s=String(minuteOfDay*100/1440)+"%";break;
   case BerryMinutes:s=two((1440-minuteOfDay)/100)+two((1440-minuteOfDay)%100);break;
   case AnalogClock:
    analogDial98(x,y,a,b,minuteOfDay,color);
    continue;
   case CalendarText:s=calendarLabel(b);break;
   case ClockText:{
    int hour=(b==0||b==3)?stamp.Hour:(stamp.Hour+11)%12+1;
    if(b==3||b==4){lcd093(x,y,hour,stamp.Minute,color);continue;}
    String period=stamp.Hour<12?"AM":"PM";
    s=b==5?period:two(hour)+":"+two(stamp.Minute);
    if(b==2)s+=" "+period;
    break;}
   case Symbol:drawSymbol(x,y,a,b,color);continue;
   case CircleShape:case MoonDisk:
    disk(x,y,q[0]==MoonDisk?a*16:a,b,q[0]==MoonDisk,color,inverse?fg:bg);continue;
   case PowerBar:case DayBar:case WeekBar:case MonthBar:case YearBar:case MoonBar:case HourBar:{
    int filled=barWidth(q[0],a,minuteOfDay);
    if(filled)surface().fillRect(x,y,filled,b,color);
    continue;}
   case AppText:{
    String value;
    int cells=b;
    for(int j=0;j<b;j++){
     if(data[j]==1||data[j]==2){
      value+=String(data[j]==1?count:int(shared103.goal));
      cells++;
     }else value+=char(data[j]);
    }
    rawLabel99(value.c_str(),alignedX99(x,a,cells,value.length()),y,a,inverse);
    continue;}
   case AppCount:s=String(count);break;
   case AppGoal:s=String(int(shared103.goal));break;
   case AppRatio:s=String(count)+"/"+String(int(shared103.goal));break;
   case AppBar:{
    int width=shared103.goal?min(a,a*count/shared103.goal):0;
    if(width)surface().fillRect(x,y,width,b,color);
    continue;}
   case GoalImage:
    if(shared103.goal&&count>=shared103.goal)surface().drawBitmap(x,y,data,a,b,color);
    continue;
   case Counter:s=two(count/100)+two(count%100);break;
   case Rect:surface().fillRect(x,y,a,b,color);continue;
   case LocalizedText:{
    const int start=locale99().pluginText?strlen((const char*)data)+1:0;
    const int len=locale99().pluginText?b-start:strlen((const char*)data);
    char t[34];memcpy(t,data+start,len);t[len]=0;
    rawLabel99(t,alignedX99(x,a,b-1-len,len),y,a,inverse);continue;}
   case Text:{char t[34];memcpy(t,data,b);t[b]=0;
    if(!strcmp((const char*)p+16,"cumbre"))label(t,x,y,a,inverse);
    else rawLabel99(t,x,y,a,inverse);
    continue;}
   case LCDTime:lcd093(x,y,shownHour(),stamp.Minute,color);continue;
   case Time:s=two(shownHour())+":"+two(stamp.Minute);break;
   case Date:s=String(days[stamp.Wday-1])+" "+shortDate99(stamp.Day,stamp.Month);break;
   case Battery:
    s=String(batteryPercent())+"%";
    break;
   case Steps:s=steps<0?String("--"):String(min(steps,99999));break;
   case Period:s=suffix12();break;
   case Goal:s=String(int(daily.goal));break;
   case Progress:
    if(steps>0&&daily.goal)surface().fillRect(x,y,a*min(steps,int(daily.goal))/daily.goal,b,color);
    continue;
   case Bitmap:
    for(int j=0;j<b;j++){
     int start=0;
     for(int k=0;k<=a;k++){
      if(k<a&&(data[j*((a+7)/8)+k/8]&(128>>(k%8))))continue;
      if(start<k)surface().drawFastHLine(x+start,y+j,k-start,color);
      start=k+1;
     }
    }
    continue;
  }
  label(s,alignedX99(x,a,variableCells99(q[0]),s.length()),y,a,inverse);
 }
 return true;
}

// Isolate a slot after three consecutive rendering failures.
static bool checked98(int slot,const uint8_t *p,size_t size,Event reason,int count=0,bool app=false){
 if(renderVerified(p,size,reason,count,app)){
  if(failedSlot98==slot+1)consecutive98=0;
  return true;
 }
 if(failedSlot98!=slot+1){failedSlot98=slot+1;consecutive98=0;}
 if(++consecutive98>=3){
  if(strcmp(manager092::action('D',slot),"OK"))manager092::safe95=true;
  consecutive98=0;
 }
 failed=true;
 return false;
}
}
