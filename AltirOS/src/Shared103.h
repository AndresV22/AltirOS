#pragma once
// A package owns its goal and rollover date. The existing slot owns its counter.
struct Shared103 {
 uint32_t day;
 uint8_t goal,daily;
};
inline bool storeShared103(int slot,const Shared103 &settings){
 Preferences prefs;
 if(!prefs.begin("altir103",false))return false;
 const char *id=manager092::catalog.slots[slot].id;
 bool ok=prefs.putBytes(id,&settings,sizeof settings)==sizeof settings;
 prefs.end();
 return ok;
}
// Return true only when an open app must discard yesterday's draft.
inline bool loadShared103(int slot,const uint8_t *raw,Shared103 &settings){
 const auto &entry=manager092::catalog.slots[slot];
 if(!entry.multi()||entry.apps()!=1)return false;
 auto app=package98::part(raw,entry.size,true,0).data;
 if(!app||app[32]!=plugin091::ScriptApp||!app[34])return false;
 settings={dataOS.day,app[34],app[35]};
 Preferences prefs;
 if(!prefs.begin("altir103",false))return false;
 Shared103 saved{};
 bool present=prefs.getBytesLength(entry.id)==sizeof saved&&
  prefs.getBytes(entry.id,&saved,sizeof saved)==sizeof saved&&saved.goal&&saved.goal<=63&&saved.daily<=1;
 prefs.end();
 if(present)settings=saved;
 if(!clockOK||!dataOS.day)return false;
 if(!present){storeShared103(slot,settings);return false;}
 if(!settings.daily||settings.day>=dataOS.day)return false;
 if(strcmp(manager092::action('P',slot,0),"OK"))return false;
 settings.day=dataOS.day;
 storeShared103(slot,settings);
 return true;
}
