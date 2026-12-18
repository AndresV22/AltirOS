// Load the SDK artifact and run it against the bundled VM.
#include "Package98.h"
static void check10(const char *path){
 std::ifstream file(path,std::ios::binary);
 std::vector<unsigned char> pkg((std::istreambuf_iterator<char>(file)),{});
 assert(package98::valid(pkg.data(),pkg.size()));
 auto app=package98::part(pkg.data(),pkg.size(),true,0);
 const char *code=(const char*)app.data+40;
 assert(script10::valid(app.data+40,app.size-44,0));
 assert(app.data[34]==8&&app.data[35]==1);
 auto face=package98::part(pkg.data(),pkg.size(),false,0);
 assert(face.data&&face.data[32+4*8]==plugin091::AppRatio);
 for(auto bad:{"import os","while true","display_text(0,0,2,str(clock_day()))","display_pixel(0,0)\nend","var a = state_get()\nstate_set(a)","display_text(0,0,2,'x')\nreturn 1"})
  assert(!script10::valid((const uint8_t*)bad,strlen(bad)+1,0));
 BerrySnapshot98 s{};s.app=1;s.battery=80;s.target=8;s.daily=1;
 BerryFrame98 f{};
 for(int lang:{0,1})for(int key:{0,1,2,3})for(int v:{0,12,63}){
  s.language=lang;s.key=key;s.state=v;
  assert(berryScript10(&s,&f,code));
  assert(f.count==6&&!strcmp(f.draw[0].text,lang?"AGUA":"WATER"));
  int next=v+(key==1&&v<63)-(key==2&&v>0);
  assert(f.draw[2].value==(next>=8?100:next*100/8));
  assert(!strcmp(f.draw[5].text,"8"));
  assert(f.state==next&&std::to_string(next)==f.draw[3].text);
 }
 auto prev=f;
 assert(!berryScript10(&s,&f,"display_pixel(1,1) state_set(64)"));
 assert(!memcmp(&prev,&f,sizeof f));
 assert(berryScript10(&s,&f,code));
}
