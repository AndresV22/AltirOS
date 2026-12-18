#pragma once
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
 int hour,minute,day,month,battery,steps,goal,temperature,moon,event;
 uint8_t alarm,chrono,timer,chime,weather,app,page,key,language,state,target,daily;
} BerrySnapshot98;
typedef struct {uint8_t kind,x,y,a,b,value;char text[34];} BerryDraw98;
typedef struct {
 char rows[2][13];
 uint8_t mask,count,pulse,state;
 BerryDraw98 draw[8];
} BerryFrame98;
int berryScript10(const BerrySnapshot98 *snapshot,BerryFrame98 *frame,const char *script);
// Runs the reviewed example and returns its complete frame on success.
int berryFrame98(const BerrySnapshot98 *snapshot,BerryFrame98 *frame);
#ifdef __cplusplus
}
#endif
