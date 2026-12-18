#pragma once
// Built-in module adapters. Only the core handles sleep, global shortcuts,
// rendering transactions and storage of shared settings.
void keyFaces(Key k,int step){
 if(k==Back){goBack();return;}
 if(step){do{ui.pos=cycle(ui.pos,step,faceCount+3*manager092::catalog.length);}while(!listed093(ui.pos));}
 else if(ui.pos>=faceCount){
  if(strcmp(manager092::action('F',(ui.pos-faceCount)/3,(ui.pos-faceCount)%3),"OK")){failed=true;return;}
  ui.go(Home);
 }
 else{if(!manager092::disable()){failed=true;return;}dataOS.face=ui.pos;dirty=true;ui.go(Home);}
}

void drawFaces(){facePreview();}
void keySettings(Key k,int step){
 if(k==Back){goBack();return;}
 if(step)ui.pos=settingId99(cycle(settingPos99(ui.pos),step,20));else changeSetting();
}

void drawSettings(){settingsView();}
void enterSetClock(){
 ui.field=0;
 int v[]={clockOK?tmYearToCalendar(stamp.Year):2026,clockOK?stamp.Month:1,clockOK?stamp.Day:1,clockOK?stamp.Hour:0,clockOK?stamp.Minute:0};
 memcpy(ui.values,v,sizeof(v));
}

void keySetClock(Key k,int step){
 if(k==Back){if(ui.field)--ui.field;else goBack();return;}
 if(step){
  int *v=ui.values,n=ui.field;
  int lo[]={2000,1,1,0,0},sizes[]={100,12,daysIn(v[0],v[1]),24,60};
  v[n]=lo[n]+cycle(v[n]-lo[n],-step,sizes[n]);v[2]=min(v[2],daysIn(v[0],v[1]));
 }else if(++ui.field==5)setClock();
}

void drawSetClock(){
 int* v=ui.values;title("Fecha y hora");mid(fields[ui.field],43);
 mid(two(v[2])+"/"+two(v[1])+"/"+String(v[0]),78,3);
 mid(two(v[3])+":"+two(v[4]),118,4);
 mid(ui.field==4?"OK guardar":"OK siguiente",175);}
void keyPowerPage(Key k,int step){
 if(k==Back){goBack();return;}
 if(k==Accept)goBack();
}

void drawPowerPage(){power05();}
void keyTests(Key k,int step){
 if(k==Back){goBack();return;}
 if(step)ui.pos=cycle(ui.pos,step,2);
 else if(ui.pos==0){keyMask=0;ui.go(KeysPage);}
 else {buzz(cfg.vibe?cfg.vibe:1);testMotor=true;}
}

void drawTests(){testView();}
void keyInfo(Key k,int step){
 if(k==Back){goBack();return;}
 if(step){
  ui.pos=cycle(ui.pos,step,6);
  if(ui.pos==5)fs09::inspect(false);
 }else if(k==Accept&&ui.pos==4)enterRescue95();
 else if(k==Accept&&ui.pos==5)fs09::requested=true;
 else if(k==Accept&&ui.pos==3)batteryToggle081=true;
 else if(k==Accept)goBack();
}

void drawInfo(){diagnostics();}
void keyAlarmPage(Key k,int step){
 alarmKey04(k,-step);
}

void drawAlarmPage(){alarmView04();}
void keyChronoPage(Key k,int step){
 chronoKey04(k);
}

void drawChronoPage(){chronoView04();}
void keyTimerPage(Key k,int step){
 timerKey04(k,-step);
}

void drawTimerPage(){timerView04();
}

void enterCalendarPage(){ui.field=0;}
void keyCalendarPage(Key k,int step){
 if(k==Back){goBack();return;}
 if(!step)ui.field=0;
 else if(clockOK){
  int absolute=(tmYearToCalendar(stamp.Year)-2000)*12+stamp.Month-1;
  ui.field=constrain(ui.field+step,-absolute,1199-absolute);
 }
}

void drawCalendarPage(){calendar05();}
void keyActivityPage(Key k,int step){
 if(k==Back){goBack();return;}
 ui.pos=1-ui.pos;
}

void drawActivityPage(){if(ui.pos)history05();else activity05(false);
}

void keyWeatherPage(Key k,int step){
 if(k==Back){goBack();return;}
 if(step)ui.pos=cycle(ui.pos,step,3);
 else if(!net06.configured)openApp(15,direct);
 else request06=2;
}

void drawWeatherPage(){weatherView06();
}

void enterNetworkPage(){if(!net06.configured)ui.pos=1;}
void keyNetworkPage(Key k,int step){
 if(k==Back){goBack();return;}
 if(step)ui.pos=cycle(ui.pos,step,3);
 else if(ui.pos==2){ui.field=NetworkPage;ui.values[0]=2;ui.go(ClockSeconds);}
 else if(ui.pos||!net06.configured)request06=1;
 else request06=2;
}

void drawNetworkPage(){wifiView06();}
