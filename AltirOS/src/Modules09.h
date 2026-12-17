#pragma once
// Stable IDs are the index in this table. Never reorder persisted IDs.
struct Module09 {
 const char* name;
 Page page;
 void (*enter)();
 void (*key)(Key,int);
 void (*draw)();
};
void keyFaces(Key,int);
void drawFaces();
void keyPetView(Key,int);
void drawPetView();
void keySettings(Key,int);
void drawSettings();
void enterSetClock();
void keySetClock(Key,int);
void drawSetClock();
void enterMoonPage();
void keyMoonPage(Key,int);
void drawMoonPage();
void keyEventPage(Key,int);
void drawEventPage();
void keyPowerPage(Key,int);
void drawPowerPage();
void keyTests(Key,int);
void drawTests();
void keyInfo(Key,int);
void drawInfo();
void keyAlarmPage(Key,int);
void drawAlarmPage();
void keyChronoPage(Key,int);
void drawChronoPage();
void keyTimerPage(Key,int);
void drawTimerPage();
void enterCalendarPage();
void keyCalendarPage(Key,int);
void drawCalendarPage();
void keyActivityPage(Key,int);
void drawActivityPage();
void keyWeatherPage(Key,int);
void drawWeatherPage();
void enterNetworkPage();
void keyNetworkPage(Key,int);
void drawNetworkPage();
void enterTarotPage();
void keyTarotPage(Key,int);
void drawTarotPage();
static const Module09 modules09[]={
 {"Esferas",Faces,nullptr,keyFaces,drawFaces},
 {"Mascota",PetView,nullptr,keyPetView,drawPetView},
 {"Ajustes",Settings,nullptr,keySettings,drawSettings},
 {"Fecha",SetClock,enterSetClock,keySetClock,drawSetClock},
 {"Astro",MoonPage,enterMoonPage,keyMoonPage,drawMoonPage},
 {"18 SEP",EventPage,nullptr,keyEventPage,drawEventPage},
 {"Batería",PowerPage,nullptr,keyPowerPage,drawPowerPage},
 {"Pruebas",Tests,nullptr,keyTests,drawTests},
 {"Sistema",Info,nullptr,keyInfo,drawInfo},
 {"Alarmas",AlarmPage,nullptr,keyAlarmPage,drawAlarmPage},
 {"Crono",ChronoPage,nullptr,keyChronoPage,drawChronoPage},
 {"Timer",TimerPage,nullptr,keyTimerPage,drawTimerPage},
 {"Calendario",CalendarPage,enterCalendarPage,keyCalendarPage,drawCalendarPage},
 {"Actividad",ActivityPage,nullptr,keyActivityPage,drawActivityPage},
 {"Clima",WeatherPage,nullptr,keyWeatherPage,drawWeatherPage},
 {"WiFi",NetworkPage,enterNetworkPage,keyNetworkPage,drawNetworkPage},
 {"Tarot",TarotPage,enterTarotPage,keyTarotPage,drawTarotPage}
};
static_assert(sizeof(modules09)/sizeof(Module09)==appCount05,"Module count");
inline const Module09* module09(Page page){
 for(const auto &m:modules09)if(m.page==page)return &m;
 return nullptr;
}
