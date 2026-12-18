#pragma once
#include "State.h"
// Fixed ABI. Exchange only copies of permitted data.
struct Packet94 {
 altir::View view;
 altir::Data data;
 int key,face,card,current,hour,minute,realHour,battery,remaining,ink;
 char time[8],day[32],date[40],shortDate[8],city[20]; int configured,saved,zone; unsigned local; double lat,lon;
};
