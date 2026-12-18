#pragma once
// The Watchy RTC stores years relative to 1970. Supported dates span 2000–2099.
namespace checks99 {
inline int monthDays(int year,int month){
 static constexpr int lengths[]={31,28,31,30,31,30,31,31,30,31,30,31};
 if(month<1||month>12)return 0;
 return lengths[month-1]+(month==2&&year%4==0);
}
template<class Time> bool validClock(const Time &v){
 return v.Year>=30&&v.Year<=129&&v.Day>0&&v.Day<=monthDays(1970+v.Year,v.Month)
     &&v.Hour<24&&v.Minute<60&&v.Second<60;
}
// Invalidate first so an interrupted move cannot pair a new city with old weather.
template<class Store,class Profile> bool saveProfile(Store &store,const Profile &profile,bool moved){
 if(moved&&store.isKey("weather92")&&!store.remove("weather92"))return false;
 return store.putBytes("profile06",&profile,sizeof(profile))==sizeof(profile);
}
}
