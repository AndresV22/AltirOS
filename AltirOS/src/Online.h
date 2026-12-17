#pragma once
#include <stdint.h>
#include <math.h>
struct Location06 {
 float lat,lon;
 int8_t utcHours;
 char city[17];
 // Out-of-range marker reserved for a name awaiting its first lookup.
 bool pending()const{return lat==0 && lon==181 && city[0] && !city[16] && utcHours>=-12 && utcHours<=14;}
 bool valid()const{
  return isfinite(lat)&&isfinite(lon)&&fabs(lat)<=90&&fabs(lon)<=180&&utcHours>=-12&&utcHours<=14&&city[0]&&!city[16];
 }
};
struct Day08 {int8_t lo,hi;uint8_t rain,code;};
struct Forecast06 {
 int16_t temp,feels,wind;
 uint8_t humidity,code;
 int32_t offset;
 uint32_t updated;
 Day08 days[3];
 bool hasDays,range;int8_t low,high;
};
enum Result06:uint8_t {NoProfile,Ready06,Joined06,TimeOnly06,TimeFailed06,JoinFailed06,PortalFailed06,StorageFailed06,Busy06,ClockFailed06,CityUnknown071,CityOffline071,CitySave071};
struct Online06 {
 Location06 place;
 Forecast06 weather;
 Result06 result;
 bool configured;
};
void load06(Online06 &net);
bool startPortal06(char *pass);
void stopPortal06(Online06 &net);
uint32_t sync06(Online06 &net);
