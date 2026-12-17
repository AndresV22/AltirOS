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
void keySettings(Key,int);
void drawSettings();
void enterSetClock();
void keySetClock(Key,int);
void drawSetClock();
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
static const Module09 modules09[]={
 {"Esferas",Faces,nullptr,keyFaces,drawFaces},
 {"Mascota",PetView,nullptr,nullptr,nullptr},
 {"Ajustes",Settings,nullptr,keySettings,drawSettings},
 {"Fecha",SetClock,enterSetClock,keySetClock,drawSetClock},
 {"Astro",MoonPage,nullptr,nullptr,nullptr},
 {"18 SEP",EventPage,nullptr,nullptr,nullptr},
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
 {"Tarot",TarotPage,nullptr,nullptr,nullptr}
};
static_assert(sizeof(modules09)/sizeof(Module09)==appCount05,"Module count");
inline const Module09* module09(Page page){
 for(const auto &m:modules09)if(m.page==page&&m.draw)return &m;
 return nullptr;
}
