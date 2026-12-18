#pragma once
// Local portal rules independent of WiFi and the HTTP server.
#include <cstring>
namespace portal98 {
inline bool local(const char *host){
 return host&&(!strcmp(host,"192.168.4.1")||!strcmp(host,"192.168.4.1:80"));
}
// Accept writes only from pages served by the watch.
inline bool writable(const char *host,const char *origin){
 return local(host)&&origin&&!strcmp(origin,"http://192.168.4.1");
}
}
