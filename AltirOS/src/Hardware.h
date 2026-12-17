#pragma once
int accelId(){
 for(uint8_t addr:{0x18,0x19}){
  Wire.beginTransmission(addr);Wire.write(uint8_t(0x00));
  if(Wire.endTransmission(false)==0 && Wire.requestFrom(addr,uint8_t(1))==1)return Wire.read();
 }
 return -1;
}
String voltage(){
 return String(mv05/1000.0f,2)+" V";
}
int shownHour(){return cfg.h12?(stamp.Hour+11)%12+1:stamp.Hour;}
String suffix12(){return !cfg.h12?"":(stamp.Hour<12?"AM":"PM");}
Adafruit_GFX* target03=&epd;
Adafruit_GFX& surface(){return *target03;}
