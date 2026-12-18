// AltirOS 0.9.10-alpha.1, Watchy v2.0 (ESP32-PICO-D4). USB upload only.
#include <Arduino.h>
#include <sys/time.h>
#include "src/TimeTools.h"
#include <Wire.h>
#include <GxEPD2_BW.h>
#include <Preferences.h>
#include <TimeLib.h>
#include "src/Display.h"
#include "src/WatchyRTC.h"
#include "src/State.h"
#include "src/Online.h"
#include "src/Manager092.h"
#include "src/Locale99.h"
RTC_DATA_ATTR uint8_t language99=0;
RTC_DATA_ATTR bool sleeping99=false;
uint8_t powerAction99=0,heldMask99=0;

SET_LOOP_TASK_STACK_SIZE(16384);
using namespace altir;
#if !defined(ARDUINO_WATCHY_V20)
#error Select Watchy v2.0
#endif
GxEPD2_BW<WatchyDisplay,WatchyDisplay::HEIGHT> epd{WatchyDisplay{}};
WatchyRTC chip;
tmElements_t stamp;
Preferences storage;
RTC_DATA_ATTR Schedule04 schedule04;
RTC_DATA_ATTR Tools04 tools04;
uint64_t now04;
bool save04=false;
RTC_DATA_ATTR Data dataOS;
RTC_DATA_ATTR Online06 net06;
RTC_DATA_ATTR int64_t adjust06;
uint8_t request06=0;
char pass06[13]={};
RTC_DATA_ATTR Daily05 daily;
RTC_DATA_ATTR Sensor05 sensor05;
bool save05=false,stepsOK=false;
uint32_t today05=0,hour05=0;
int mv05=0,pct05=0;
bool sampleSteps05(uint8_t &addr,uint32_t &steps,bool &restarted);
RTC_DATA_ATTR View ui;
RTC_DATA_ATTR Config03 cfg;
RTC_DATA_ATTR Style08 style08;
bool styleChanged=false;
extern Style08 draft08;
extern bool applied08;
RTC_DATA_ATTR uint8_t origin, keyMask, homeTicks;
RTC_DATA_ATTR bool direct,fromSettings;
bool cfgDirty=false,testMotor=false;
bool clockOK=false,dirty=false,failed=false;
const char* breeds[]={"Gato","Conejo","Dragón"};
const char* faces[]={"Minimal","Terminal","Analógica","Mascota","18 SEP",nullptr,"Principal","Clásica","Resumen","Pixel","Lunar","Actividad","Tarot","Cumbre"};
constexpr int faceCount=sizeof(faces)/sizeof(faces[0]);

const char* const* days=daysEN;
const char* const* months=monthsEN;
// Rebind the flash tables after each wake instead of persisting pointers.
void setLanguage99(uint8_t code){
 language99=validLanguage99(code);
 days=locale99().days;
 months=locale99().months;
}
const char* actions[]={"Alimentar","Limpiar","Nombre","Cambiar raza"};
const char* fields[]={"Año","Mes","Día","Hora","Minuto"};
const uint8_t pins[]={UP_BTN_PIN,DOWN_BTN_PIN,MENU_BTN_PIN,BACK_BTN_PIN};
uint16_t fg,bg;
uint32_t pressTime;
#include "src/Checks99.h"
int daysIn(int y,int m){return checks99::monthDays(y,m);}
#include "src/Bundles94.h"
// Publish only complete, validated RTC samples. Recompute weekday from the date.
bool sampleClock99(){
 if(chip.rtcType!=PCF8563&&chip.rtcType!=DS3231)return false;
 tmElements_t candidate{};
 chip.read(candidate);
 if(!checks99::validClock(candidate))return false;
 breakTime(makeTime(candidate),stamp);
 return true;
}
void readClock(){
 clockOK=sampleClock99();
 if(clockOK){time_t t=makeTime(stamp);if(slot94(1)>=0){if(dataOS.advance(t/86400))dirty=true;}else if(dataOS.day!=t/86400){dataOS.day=t/86400;dirty=true;}}
}
void setClock(){
 int *v=ui.values;
 tmElements_t t={};t.Year=CalendarYrToTm(v[0]);t.Month=v[1];t.Day=v[2];t.Hour=v[3];t.Minute=v[4];
 if(chip.rtcType==DS3231||chip.rtcType==PCF8563){
  chip.set(t);dataOS.day=makeTime(t)/86400;dirty=true;readClock();
 }
 ui.go(Home);
}
#include "src/Audit081.h"
RTC_DATA_ATTR Audit081 audit081;
bool batteryToggle081=false;
#include "src/TimerAlert.h"
#include "src/Navigation.h"
#include "src/Hardware.h"
#include "src/Views.h"
uint64_t elapsedClock04(){
 timeval tv{};gettimeofday(&tv,nullptr);
 return uint64_t(int64_t(tv.tv_sec)*1000+tv.tv_usec/1000+adjust06);
}
uint32_t civil04(){return clockOK?makeTime(stamp)/60:0;}
// Portal HTTP and DNS run on their own tasks. Keep time services alive
// without refreshing e-paper or returning to Home while the user is typing.
// Keep the access point open while handling alerts.
void waitForPortal072(){
 uint32_t poll=millis(),lastRead081=poll-1000,held=0;
 bool armed=false;Key candidate=Back;
 while(true){
  uint32_t ms=millis();
  bool back=digitalRead(BACK_BTN_PIN),up=digitalRead(UP_BTN_PIN);
  if(!back&&!up){armed=true;held=0;}
  else if(armed){
   Key button=back?Back:Up;
   if(!held||candidate!=button){candidate=button;held=ms;}
   if(ms-held>=25){
    armed=false;held=0;
    int prev=ui.pos;input(button);
    if(ui.page!=PortalPage)break;
    if(prev!=ui.pos){
     epd.epd2.initWatchy();epd.epd2.setBusyCallback(nullptr);
     epd.setFullWindow();epd.epd2.asyncPowerOn();paint();
     epd.display(!ui.pos);epd.hibernate();
    }
   }
  }
  if(ms-poll>=250){
   poll=ms;
   now04=elapsedClock04();
   if(ms-lastRead081>=1000){clockOK=sampleClock99();lastRead081=ms;}
   uint8_t signal=due04(civil04(),stamp.Hour,stamp.Minute,stamp.Wday);
   if(signal==3){for(int i=0;i<3;i++){if(i)delay(140);buzz(3);}}
   else if(signal==2){if(playTimerAlert(false))armed=false;}
   else if(signal)buzz(signal);
   if(save04){
    if(storage.begin("altir02",false)){
     failed|=storage.putBytes("schedule04",&schedule04,sizeof(schedule04))!=sizeof(schedule04);
     storage.end();
    }else failed=true;
    save04=false;
   }
  }
  delay(8);
 }
}
// The marker stays armed only if a wake cycle ends abnormally.
RTC_NOINIT_ATTR uint32_t guard95;
static bool bootSafe95(){
 const auto reason=esp_reset_reason();
 bool crash=reason==ESP_RST_PANIC||reason==ESP_RST_TASK_WDT||reason==ESP_RST_INT_WDT||reason==ESP_RST_WDT;
 unsigned strikes=crash&&(guard95&0xffffff00u)==0xa195a500u?(guard95&255)+1:0;
 guard95=0xa195a500u|min(strikes,3u);
 pinMode(BACK_BTN_PIN,INPUT);pinMode(MENU_BTN_PIN,INPUT);
 bool manual=digitalRead(BACK_BTN_PIN)&&digitalRead(MENU_BTN_PIN);
 if(manual){delay(100);manual=digitalRead(BACK_BTN_PIN)&&digitalRead(MENU_BTN_PIN);}
 return manual||strikes>=3;
}
// Handle one wake event, decide whether to redraw, then sleep.
void setup(){
 Wire.begin(SDA,SCL);chip.init();
 auto why=esp_sleep_get_wakeup_cause();
 const bool waking99=sleeping99&&why==ESP_SLEEP_WAKEUP_EXT1;
 sleeping99=false;
 const bool first=waking99||(why!=ESP_SLEEP_WAKEUP_EXT1&&why!=ESP_SLEEP_WAKEUP_TIMER);
 if(first)manager092::safe95=bootSafe95();
 else guard95=0xa195a500u;
 manager092::load(first);
 if(!manager092::healthy())manager092::safe95=true;
 if(first){
  if(!manager092::safe95)manager092::provision();
  style08.reset();audit081=Audit081{};adjust06=0;load06(net06);
  daily.init();sensor05=Sensor05{};
  schedule04.init();tools04=Tools04{};
  language99=0;ui=View{};dataOS.init();cfg=Config03{false,0,2,{0,1,8}};direct=true;
  if(storage.begin("altir02",false)){
   if(storage.getBytesLength("run081")==sizeof(Run081)){
    Run081 savedRun{};
    if(storage.getBytes("run081",&savedRun,sizeof(savedRun))==sizeof(savedRun)&&savedRun.phase==2)audit081.run=savedRun;
   }
   if(storage.isKey("apKey061"))storage.remove("apKey061");
   Style08 restored{};
   if(storage.getBytesLength("look08")==sizeof(restored)&&storage.getBytes("look08",&restored,sizeof(restored))==sizeof(restored)&&restored.valid())style08=restored;
   Daily05 loaded05{};
   if(storage.getBytesLength("daily05")==sizeof(loaded05)&&storage.getBytes("daily05",&loaded05,sizeof(loaded05))==sizeof(loaded05)&&loaded05.valid())daily=loaded05;
   Data saved={};
   if(storage.getBytesLength("state")==sizeof(saved)&&storage.getBytes("state",&saved,sizeof(saved))==sizeof(saved)&&saved.version==dataOS.version&&saved.active<3&&saved.face<faceCount){
    dataOS=saved;dataOS.normalizePets99();if(dataOS.face==5||dataOS.face==13)dataOS.face=0;

   }
   Schedule04 saved04{};
   if(storage.getBytesLength("schedule04")==sizeof(saved04)&&storage.getBytes("schedule04",&saved04,sizeof(saved04))==sizeof(saved04)&&saved04.valid())schedule04=saved04;
   schedule04.normalize98();
   language99=readLanguage99(storage);
   Config03 loaded{};
   if(storage.getBytesLength("prefs03")==sizeof(loaded)&&storage.getBytes("prefs03",&loaded,sizeof(loaded))==sizeof(loaded)&&loaded.valid())cfg=loaded;
   storage.end();
  }else failed=true;
  if(manager092::healthy())normalize94();
  if(manager092::safe95)enterRescue95();
 }
 setLanguage99(language99);
 readClock();pressTime=millis();
 for(auto pin:pins)pinMode(pin,INPUT);
 now04=elapsedClock04();
 const bool button=!waking99&&why==ESP_SLEEP_WAKEUP_EXT1;
 if(first||button)tools04.homeAt=now04+120000;
 uint32_t civil=civil04();
 if(first)tools04.lastMinute=civil;
 uint8_t signal04=due04(civil,stamp.Hour,stamp.Minute,stamp.Wday);
 bool minuteWake=!first&&!button&&ui.page==Home&&(!clockOK||tools04.paintedMinute!=civil);
 bool idle=!first&&!button&&ui.page!=Home&&ui.page!=NetworkPage&&now04>=tools04.homeAt;
 if(idle)ui.go(Home);
 plugin091::event=minuteWake?plugin091::Minute:button?plugin091::Button:plugin091::Open;
 bool redraw=first||button||minuteWake||idle||(ui.page==TimerPage&&tools04.done&&signal04>=2);
 bool silenced=false;
 if(signal04==3){for(int i=0;i<3;i++){if(i)delay(140);buzz(3);}}
 else if(signal04==2)silenced=playTimerAlert(button);
 else if(signal04)buzz(signal04);
 if(silenced){
  // Consume the entire press, including a held OK, so it cannot restart Timer.
  tools04.homeAt=elapsedClock04()+120000;
  redraw=true;
  delay(25);
 }else if(button){
  uint64_t bits=esp_sleep_get_ext1_wakeup_status();
  Key k=(bits&UP_BTN_MASK)?Up:(bits&DOWN_BTN_MASK)?Down:(bits&MENU_BTN_MASK)?Accept:Back;
  if(ui.page!=KeysPage&&(k==Up||k==Down||k==Back)){
   // Allow the three physical switches to settle in either order.
   uint32_t chordStart=millis();
   while(millis()-chordStart<200&&digitalRead(pins[k-1])&&
         !(digitalRead(UP_BTN_PIN)&&digitalRead(DOWN_BTN_PIN)))delay(8);
   uint32_t start=millis();
   bool triple=false;
   while(digitalRead(UP_BTN_PIN)&&digitalRead(DOWN_BTN_PIN)){
    bool back=digitalRead(BACK_BTN_PIN);
    if(triple&&!back){k=None;break;}
    if(back&&!triple){triple=true;start=millis();}
    if(millis()-start>=3000){k=triple?PowerChord99:Both;break;}
    delay(12);
   }
   if(triple&&k!=PowerChord99)k=None;
  }
  if((k==Accept||k==Back)&&ui.page!=KeysPage){
   int pin=k==Accept?MENU_BTN_PIN:BACK_BTN_PIN;
   while(digitalRead(pin)&&millis()-pressTime<650)delay(10);
   if(digitalRead(pin))k=k==Accept?HoldOK:HoldBack;

  }
  bool feedback=k==Accept&&ui.page!=Settings&&ui.page!=Tests&&ui.page!=KeysPage;
  if(ui.page!=ChronoPage)now04=elapsedClock04();
  bool external=ui.page==External94;
  if(k!=None)input(k);
  if(external&&ui.page==External94)plugin091::appKey98=k;
  if(feedback&&(!external||ui.page!=External94))buzz(cfg.vibe);
 }
 if(restart95){guard95=0;ESP.restart();return;}
 if(fs09::requested){
  bool prepare=fs09::report.status==fs09::Blank;
  if(prepare){
   epd.epd2.initWatchy();epd.setFullWindow();epd.epd2.asyncPowerOn();
   fg=GxEPD_BLACK;bg=GxEPD_WHITE;epd.fillScreen(bg);mid("Preparando...",75);mid("Espera un momento",110,1);
   epd.display(true);epd.hibernate();
  }
  fs09::inspect(prepare||fs09::report.status==fs09::Ready);
  if(!manager092::safe95)manager092::provision();
  tools04.homeAt=elapsedClock04()+120000;
 }
 if(request06){
  // Avoid delaying an imminent alarm or timer while the radio is busy.
  const uint32_t guard=45000;
  bool busy=tools04.nextWake(now04,now04+guard+1,schedule04.duration)<=guard;
  if(clockOK){
   for(unsigned sec=60-stamp.Second;sec<=guard/1000+5;sec+=60){
    tmElements_t upcoming={};breakTime(makeTime(stamp)+sec,upcoming);
    for(auto &a:schedule04.alarms)busy|=a.matches(upcoming.Hour,upcoming.Minute,upcoming.Wday);
   }
  }
  if(busy&&request06==2)net06.result=Busy06;
  else if(request06==1){
   begin081(0);draft08=style08;draft08.face=dataOS.face;memcpy(draft08.links,cfg.links,3);applied08=false;
   if(startPortal06(pass06))ui.go(PortalPage);
   else{end081(0);net06.result=PortalFailed06;}
  }else{
   // Render before any blocking WiFi, SNTP or HTTPS call.
   ui.field=ui.page;ui.values[0]=ui.pos;ui.go(SyncWait);
   epd.epd2.initWatchy();epd.setFullWindow();epd.epd2.asyncPowerOn();
   paint();epd.display(true);epd.hibernate();
   uint64_t before=elapsedClock04();uint32_t start=millis();
   uint32_t civilTime=sync06(net06);
   // SNTP moves gettimeofday. Preserve elapsed timers with the boot millisecond clock.
   adjust06+=int64_t(before)+uint32_t(millis()-start)-int64_t(elapsedClock04());
   bool wroteRTC=false;
   if(civilTime&&(chip.rtcType==PCF8563||chip.rtcType==DS3231)){
    tmElements_t local={};breakTime(civilTime,local);
    if(local.Year>=54&&local.Year<=129){
     chip.set(local);wroteRTC=true;
     // A manual correction must not age the pet for skipped dates.
     dataOS.day=civilTime/86400;dirty=true;
    }
   }
   readClock();
   if(civilTime){
    uint32_t check=clockOK?uint32_t(makeTime(stamp)):0;
    if(!wroteRTC||!clockOK||check<civilTime||check-civilTime>2)net06.result=ClockFailed06;
   }
   ui.go(SyncResult);
   tools04.homeAt=elapsedClock04()+120000;
  }
 }
 // Sample only on existing wakes. The motor is off before reading battery voltage.
 uint32_t sum=0;
 for(int i=0;i<8;i++)sum+=analogReadMilliVolts(BATT_ADC_PIN);
 mv05=sum/4;pct05=constrain((mv05-3300)/9,0,100);
 if(clockOK){
  hour05=civil04()/60;today05=hour05/24;
  bool restart=false;
  uint32_t raw=0;
  stepsOK=sampleSteps05(sensor05.address,raw,restart);
  if(stepsOK){
   if(sensor05.day!=today05)save05=true;
   sensor05.update(daily,today05,raw,restart);
  }
  if(mv05>2500&&daily.record(hour05,pct05))save05=true;
 }
 if(!daily.low||pct05>=daily.low+5)sensor05.notified=false;
 if(daily.low&&pct05<=daily.low&&mv05>2500&&!sensor05.notified&&!signal04){
  sensor05.notified=true;buzz(3);
 }
 auto &run=audit081.run;
 bool saveRun=false;
 if(mv05>2500&&mv05<4600){
  bool wasRunning=run.phase==1;
  run.sample(elapsedClock04(),mv05,pct05,batteryToggle081);
  saveRun=wasRunning&&run.phase==2;
 }
 auto persist95=[&](){
  if(dirty||cfgDirty||save04||save05||styleChanged||saveRun){
   if(storage.begin("altir02",false)){
    if(dirty){
     failed|=storage.putBytes("state",&dataOS,sizeof(dataOS))!=sizeof(dataOS);
    }
    if(saveRun)failed|=storage.putBytes("run081",&run,sizeof(run))!=sizeof(run);
    if(styleChanged)failed|=storage.putBytes("look08",&style08,sizeof(style08))!=sizeof(style08);
    if(save05)failed|=storage.putBytes("daily05",&daily,sizeof(daily))!=sizeof(daily);
    if(save04)failed|=storage.putBytes("schedule04",&schedule04,sizeof(schedule04))!=sizeof(schedule04);

    if(cfgDirty)failed|=storage.putBytes("prefs03",&cfg,sizeof(cfg))!=sizeof(cfg);
    storage.end();}
   else failed=true;
  }
 };
 bool savedDefaults=ui.page==Rescue95&&ui.pos==Defaults95&&ui.field==3;
 if(savedDefaults){
  persist95();
  if(failed)ui.field=4;
 }
 bool full=first;
 if(minuteWake&&++homeTicks>=rates[cfg.rate])full=true;
 if(full)homeTicks=0;
 if(redraw){
 tools04.paintedMinute=civil04();
 epd.epd2.initWatchy();
 if(ui.page==PortalPage)epd.epd2.setBusyCallback(nullptr);
 epd.setFullWindow();epd.epd2.asyncPowerOn();paint();epd.display(!full);epd.hibernate();
 }
 if(request06==1&&ui.page==PortalPage){
  waitForPortal072();
  stopPortal06(net06);end081(0);
  if(applied08){
   if(dataOS.face!=draft08.face&&!manager092::disable())failed=true;
   style08=draft08;dataOS.face=style08.face;style08.face=0;memcpy(cfg.links,style08.links,3);
   styleChanged=true;dirty=cfgDirty=true;
  }
  if(manager092::healthy())normalize94();
  memset(pass06,0,sizeof(pass06));
  if(tools04.ring)ui.go(NoticePage);else ui.go(NetworkPage,net06.configured?0:1);
  pressTime=millis();tools04.homeAt=elapsedClock04()+120000;
  epd.epd2.initWatchy();epd.setFullWindow();epd.epd2.asyncPowerOn();paint();epd.display(true);epd.hibernate();
 }
 if(!savedDefaults)persist95();
 if(powerAction99){
  uint32_t start=millis();
  while(digitalRead(MENU_BTN_PIN)&&millis()-start<5000)delay(10);
  if(!digitalRead(MENU_BTN_PIN)&&!failed){
   if(powerAction99==1){guard95=0;ESP.restart();return;}
   // Software off: only OK wakes the board. No minute or alarm timer.
   if(esp_sleep_enable_ext1_wakeup(MENU_BTN_MASK,ESP_EXT1_WAKEUP_ANY_HIGH)==ESP_OK){
    sleeping99=true;guard95=0;esp_deep_sleep_start();
   }
  }
  powerAction99=0;ui.go(Home);
  epd.epd2.initWatchy();epd.setFullWindow();epd.epd2.asyncPowerOn();paint();epd.display(true);epd.hibernate();
 }
 uint64_t mask=BTN_PIN_MASK;
 for(auto pin:pins){
  while(digitalRead(pin)&&millis()-pressTime<6000){
   if((heldMask99&8)&&pin==BACK_BTN_PIN&&millis()-pressTime>=650)ui.go(Tests,0);
   delay(10);
  }

  if(digitalRead(pin))mask&=~(1ULL<<pin);
 }
 if(heldMask99){
  heldMask99=0;
  epd.epd2.initWatchy();epd.setFullWindow();epd.epd2.asyncPowerOn();paint();epd.display(true);epd.hibernate();
 }
 if(mask)esp_sleep_enable_ext1_wakeup(mask,ESP_EXT1_WAKEUP_ANY_HIGH);
 // Recheck the RTC after a long key press or display refresh.
 uint64_t t=elapsedClock04();
 uint64_t deadline=(ui.page==Home||ui.page==NetworkPage)?t+60000:tools04.homeAt;
 if(clockOK&&sampleClock99()){
  bool check=ui.page==Home||schedule04.chime||(stamp.Hour==23&&stamp.Minute>=58)||civil04()/1440!=today05;
  for(auto &a:schedule04.alarms)check|=a.enabled;
  if(check&&stamp.Second<60){
   uint64_t next=civil04()!=tools04.lastMinute?t+1:t+(60-stamp.Second)*1000ULL;
   if(ui.page==Home||next<deadline)deadline=next;
  }
 }
 uint64_t waitMs=tools04.nextWake(t,deadline,schedule04.duration);
 esp_sleep_enable_timer_wakeup(waitMs*1000ULL);guard95=0;esp_deep_sleep_start();
}
void loop(){}
