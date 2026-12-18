// Temporary access point, WiFi profile, and time and weather sync.
#include "PortalPolicy98.h"
#include "Checks99.h"
#include "Locale99.h"
#include "PortalEN99.h"
#include <Arduino.h>
#include "config.h"
#include <WiFi.h>
#include <esp_http_server.h>
#include <DNSServer.h>
#include <Preferences.h>
#include <esp_random.h>
#include <esp_sntp.h>
#include <sys/time.h>
#include <esp_http_client.h>
#include <esp_crt_bundle.h>
#include <cJSON.h>
#include "Online.h"
#include "Audit081.h"
#include "Style.h"
#include "Studio.h"
Style08 draft08;
bool applied08=false;

struct Profile06 {
 Location06 place;
 char ssid[33],password[64];
};
static bool readProfile(Profile06 &p){
 Preferences n;
 if(!n.begin("altir02",true))return false;
 bool ok=n.getBytesLength("profile06")==sizeof(p)&&n.getBytes("profile06",&p,sizeof(p))==sizeof(p);
 n.end();
 return ok&&(p.place.valid()||p.place.pending())&&p.ssid[0]&&!p.ssid[32]&&!p.password[63];
}
void load06(Online06 &net){
 net=Online06{};
 Profile06 p{};
 if(!readProfile(p))return;
 net.place=p.place;net.configured=true;net.result=Ready06;
 Preferences n;
 if(n.begin("altir02",true)){
  Forecast06 f{};
  if(net.place.valid()&&n.getBytesLength("weather92")==sizeof(f)&&n.getBytes("weather92",&f,sizeof(f))==sizeof(f)&&f.humidity<=100&&f.code<=99)net.weather=f;
  n.end();
 }
}
static void radioOff(){
 WiFi.disconnect(false,false);
 WiFi.mode(WIFI_OFF);
}
static const char form06[] PROGMEM=R"html(<!doctype html><html lang="es"><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1">
<title>AltirOS · Conexión</title><style>
*{box-sizing:border-box}body{background:#eef3ef;color:#15342b;font:16px system-ui;margin:24px auto;max-width:450px;padding:0 16px}
form{padding:18px;background:white;border-radius:16px}label{font-weight:600;display:block;margin-bottom:14px}
input,button{margin-top:5px;padding:11px;font:inherit;border:1px solid #bdcfc7;border-radius:8px;width:100%}
button{background:#116451;color:white;font-weight:bold}small,p{line-height:1.45}small{color:#4e645c}
</style><h2>AltirOS · Conexión</h2>
<p><a href="/plugins">Gestionar plugins →</a></p><p><a href="/estilo">Personalizar esferas, Tarot, atajos y menú →</a></p><form method="post" action="http://192.168.4.1/guardar" autocomplete="off"><p id="state" role="status">Leyendo el reloj…</p><fieldset disabled style="border:0;padding:0;margin:0;min-width:0">
<label>Ciudad de Chile<input name="city" list="cities" maxlength="16" placeholder="Escribe tu ciudad" required></label>
<datalist id="cities"><option value="Antofagasta"></option><option value="Arica"></option><option value="Castro"></option><option value="Chillán"></option><option value="Concepción"></option><option value="Copiapó"></option><option value="Coquimbo"></option><option value="Coyhaique"></option><option value="Curarrehue"></option><option value="Iquique"></option><option value="La Serena"></option><option value="Lican Ray"></option><option value="Loncoche"></option><option value="Osorno"></option><option value="Panguipulli"></option><option value="Puerto Montt"></option><option value="Pucón"></option><option value="Punta Arenas"></option><option value="Rancagua"></option><option value="Santiago"></option><option value="Talca"></option><option value="Temuco"></option><option value="Valdivia"></option><option value="Valparaíso"></option><option value="Villarrica"></option><option value="Viña del Mar"></option></datalist>
<small>Escribe el nombre completo o elige una sugerencia. Las demás ciudades de Chile se buscan al sincronizar. Máximo 16 bytes.</small>
<details style="margin:16px 0"><summary>Coordenadas y zona horaria</summary>
<p>Solo para precisar un lugar o usar otra ciudad fuera de Chile. Las coordenadas tienen prioridad.</p>
<label>Latitud<input name="lat" type="number" min="-90" max="90" step="any"></label>
<label>Longitud<input name="lon" type="number" min="-180" max="180" step="any"></label>
<label>UTC de respaldo<input name="utc" type="number" min="-12" max="14" placeholder="Conservar o usar −3"></label></details>
<hr><p>Si mantienes la misma red, deja la contraseña vacía para conservarla. Para cambiar de red escribe su contraseña.</p>
<label>Red de 2,4 GHz<input name="ssid" maxlength="32"></label>
<label>Contraseña WiFi<input name="pw" type="password" minlength="8" maxlength="63" autocomplete="new-password"></label>
<small>El reloj envía las coordenadas a Open-Meteo y el nombre si necesita buscarlo. La contraseña queda en el reloj.</small>
<button>Guardar en el reloj</button></fieldset></form>
<script>
const form=document.querySelector('form'),fields=form.elements,status06=document.getElementById('state');
window.addEventListener('pageshow',async()=>{
 const group=form.querySelector('fieldset');
 group.disabled=true;
 try{
  const response=await fetch('/perfil',{cache:'no-store'});
  if(!response.ok)throw Error();
  const p=await response.json();
  for(const key of ['city','lat','lon','utc','ssid'])fields[key].value=p[key]??'';
  fields.pw.value='';fields.pw.placeholder=p.ssid?'Guardada en el reloj':'Escribe la contraseña';
  const coord=n=>n==null?'':String(Number(n.toFixed(6)));
  fields.lat.value=coord(p.lat);fields.lon.value=coord(p.lon);
  form.onsubmit=()=>{
   for(const k of ['lat','lon'])if(p[k]!=null&&fields[k].value===coord(p[k]))fields[k].value=p[k];
  };
  form.querySelector('details').open=p.lat!=null;
  status06.textContent=p.ssid?'Configuración guardada en el reloj':'Configura tu primera conexión';
  const update=()=>{
   const changed=fields.ssid.value!==p.ssid;
   fields.pw.required=changed||!p.ssid;
   fields.pw.placeholder=fields.pw.required?'Escribe la contraseña':'Guardada en el reloj';
  };
  fields.ssid.oninput=update;fields.ssid.required=true;update();
  let manual=false;
  fields.lat.oninput=fields.lon.oninput=()=>{manual=true};
  fields.city.oninput=()=>{
   if(manual)return;
   const same=fields.city.value.trim()===p.city;
   fields.lat.value=same?coord(p.lat):'';
   fields.lon.value=same?coord(p.lon):'';
  };
  group.disabled=false;
 }catch{status06.textContent='No se pudo leer el reloj. Recarga la página.'}
});
</script></html>)html";
static httpd_handle_t portal06=nullptr;
static DNSServer *dns06=nullptr;
static bool saved06=false;

static bool number06(String s,float &v){
 char *end=nullptr;
 v=strtof(s.c_str(),&end);
 return end!=s.c_str()&&!*end&&isfinite(v);
}
static int hex06(char ch){
 if(ch>='0'&&ch<='9')return ch-'0';
 if(ch>='A'&&ch<='F')return ch-'A'+10;
 if(ch>='a'&&ch<='f')return ch-'a'+10;
 return -1;
}
// application/x-www-form-urlencoded. Split fields before decoding so that
// literal +, &, = and % in the router password survive a round trip.
static bool field06(const char *body,const char *name,String &out){
 const size_t len=strlen(name);
 for(const char *p=body;*p;){
  const char *end=strchr(p,'&');
  if(!end)end=p+strlen(p);
  if(size_t(end-p)>len&&p[len]=='='&&!strncmp(p,name,len)){
   out="";
   for(p+=len+1;p<end;p++){
    char c=*p;
    if(c=='+')c=' ';
    else if(c=='%'){
     if(end-p<3)return false;
     int a=hex06(p[1]),b=hex06(p[2]);
     if(a<0||b<0)return false;
     c=char(16*a+b);p+=2;
    }
    if(!c||!out.concat(c))return false;
   }
   return true;
  }
  if(!*end)break;
  p=end+1;
 }
 return false;
}
// Approximate city centres. Fold Spanish accents for typed names and exact API matches.
static String folded071(const char *name){
 String k(name);
 k.trim();k.toLowerCase();
 const char *from[]={"á","é","í","ó","ú","ü","ñ","Á","É","Í","Ó","Ú","Ü","Ñ"};
 const char *to[]={"a","e","i","o","u","u","n"};
 for(int i=0;i<14;i++)k.replace(from[i],to[i%7]);
 return k;
}
static bool local071(Location06 &place){
 static const struct {const char *name;float lat,lon;} cities[]={
 {"Antofagasta",-23.65f,-70.40f},
 {"Arica",-18.48f,-70.31f},
 {"Castro",-42.48f,-73.76f},
 {"Chillán",-36.61f,-72.10f},
 {"Concepción",-36.83f,-73.05f},
 {"Copiapó",-27.37f,-70.33f},
 {"Coquimbo",-29.95f,-71.34f},
 {"Coyhaique",-45.57f,-72.07f},
 {"Curarrehue",-39.36f,-71.59f},
 {"Iquique",-20.22f,-70.14f},
 {"La Serena",-29.90f,-71.25f},
 {"Lican Ray",-39.49f,-72.16f},
 {"Loncoche",-39.37f,-72.63f},
 {"Osorno",-40.57f,-73.14f},
 {"Panguipulli",-39.64f,-72.33f},
 {"Puerto Montt",-41.47f,-72.94f},
 {"Pucón",-39.28f,-71.97f},
 {"Punta Arenas",-53.16f,-70.91f},
 {"Rancagua",-34.17f,-70.74f},
 {"Santiago",-33.45f,-70.66f},
 {"Talca",-35.43f,-71.66f},
 {"Temuco",-38.74f,-72.59f},
 {"Valdivia",-39.82f,-73.24f},
 {"Valparaíso",-33.05f,-71.62f},
 {"Villarrica",-39.2800f,-72.2178f},
 {"Viña del Mar",-33.02f,-71.55f},
 };
 String name=folded071(place.city);
 for(auto &c:cities)if(name==folded071(c.name)){
  strcpy(place.city,c.name);place.lat=c.lat;place.lon=c.lon;return true;
 }
 return false;
}
static bool profile06(const char *body,Profile06 &p){
 String name,key,city,lat,lon,zone;
 if(!field06(body,"ssid",name)||!field06(body,"pw",key)||!field06(body,"city",city)||
    !field06(body,"lat",lat)||!field06(body,"lon",lon)||!field06(body,"utc",zone))return false;
 city.trim();
 if(!city.length()||city.length()>16)return false;
 for(unsigned i=0;i<city.length();i++)if(uint8_t(city[i])<32)return false;
 Profile06 old{};
 bool known=readProfile(old);
 if(known&&!key.length()&&(!name.length()||name==old.ssid))p=old;
 else{
  if(!name.length()||name.length()>32||key.length()<8||key.length()>63)return false;
  name.toCharArray(p.ssid,sizeof(p.ssid));key.toCharArray(p.password,sizeof(p.password));
 }
 float utc=known?old.place.utcHours:-3;
 if(zone.length()&&(!number06(zone,utc)||utc< -12||utc>14||utc!=int(utc)))return false;
 p.place.utcHours=int(utc);
 city.toCharArray(p.place.city,sizeof(p.place.city));
 if(lat.length()||lon.length())return number06(lat,p.place.lat)&&number06(lon,p.place.lon)&&p.place.valid();
 if(!local071(p.place)){p.place.lat=0;p.place.lon=181;}
 return p.place.valid()||p.place.pending();
}
static esp_err_t reply06(httpd_req_t *r,const char *status,const char *type,const char *message){
 httpd_resp_set_status(r,status);
 httpd_resp_set_type(r,type);
 httpd_resp_set_hdr(r,"Cache-Control","no-store");
 httpd_resp_set_hdr(r,"Connection","close");
 httpd_resp_set_hdr(r,"X-Frame-Options","DENY");
 String localized;
 if(!language99&&!strncmp(type,"text/plain",10)&&strcmp(message,"OK")&&strcmp(r->uri,"/datos")){
  localized=tr99(message);message=localized.c_str();
 }
 esp_err_t result=httpd_resp_sendstr(r,message);
 if(result==ESP_OK)httpd_sess_trigger_close(r->handle,httpd_req_to_sockfd(r));
 return result;
}
static const char plain06[]="text/plain; charset=utf-8";
// Reject writes with missing or truncated headers.
static bool localWrite98(httpd_req_t *r){
 char host[32],origin[48];
 return httpd_req_get_hdr_value_str(r,"Host",host,sizeof host)==ESP_OK&&
        httpd_req_get_hdr_value_str(r,"Origin",origin,sizeof origin)==ESP_OK&&
        portal98::writable(host,origin);
}
#include "Portal092.h"
static esp_err_t get06(httpd_req_t *r){
 if(!strcmp(r->uri,"/favicon.ico"))return reply06(r,"204 No Content",plain06,"");
 char host[80]={};
 httpd_req_get_hdr_value_str(r,"Host",host,sizeof(host));
 bool local=portal98::local(host);
 if(local&&!strcmp(r->uri,"/perfil")){
  Profile06 p{};
  if(!readProfile(p))return reply06(r,"200 OK","application/json","{}");
  // Serialize only public fields. Passwords never leave the device.
  cJSON *obj=cJSON_CreateObject();
  bool ok=obj&&cJSON_AddStringToObject(obj,"city",p.place.city)&&
   cJSON_AddStringToObject(obj,"ssid",p.ssid)&&cJSON_AddNumberToObject(obj,"utc",p.place.utcHours);
  if(ok&&p.place.valid())ok=cJSON_AddNumberToObject(obj,"lat",p.place.lat)&&cJSON_AddNumberToObject(obj,"lon",p.place.lon);
  char json[512];
  ok=ok&&cJSON_PrintPreallocated(obj,json,sizeof(json),false);
  cJSON_Delete(obj);
  return ok?reply06(r,"200 OK","application/json",json):reply06(r,"500 Internal Server Error",plain06,"Error de lectura.");
 }
 if(local&&!strcmp(r->uri,"/plugins"))return reply06(r,"200 OK","text/html; charset=utf-8",language99?page092:page092EN);
 if(local&&!strcmp(r->uri,"/catalogo"))return catalog092(r);
 if(local&&!strcmp(r->uri,"/estilo"))return reply06(r,"200 OK","text/html; charset=utf-8",language99?studioHtml:studioHtmlEN);
 if(local&&!strcmp(r->uri,"/datos")){
  char token[32]={};
  for(int i=0;i<31;i++)token[i]=65+reinterpret_cast<const uint8_t*>(&draft08)[i];
  return reply06(r,"200 OK",plain06,token);
 }
 if(!local||(strcmp(r->uri,"/")&&strncmp(r->uri,"/?",2))){
  httpd_resp_set_hdr(r,"Location","http://192.168.4.1/");
  return reply06(r,"302 Found",plain06,"http://192.168.4.1/");
 }
 return reply06(r,"200 OK","text/html; charset=utf-8",language99?form06:form06EN);
}
static esp_err_t post06(httpd_req_t *r){
 if(!localWrite98(r))
  return reply06(r,"403 Forbidden",plain06,"Abre http://192.168.4.1/ para configurar.");
 char body[1024];
 if(!r->content_len||r->content_len>=sizeof(body))return reply06(r,"400 Bad Request",plain06,"Formulario no válido.");
 size_t used=0;uint32_t start=millis();
 while(used<r->content_len){
  int n=httpd_req_recv(r,body+used,r->content_len-used);
  if(n<=0||millis()-start>4000)return ESP_FAIL;
  used+=n;
 }
 if(memchr(body,0,used))return reply06(r,"400 Bad Request",plain06,"Formulario no válido.");
 body[used]=0;
 if(used==38&&!strncmp(body,"design=",7)){
  Style08 next{};
  for(int i=0;i<31;i++)reinterpret_cast<uint8_t*>(&next)[i]=body[i+7]-65;
  if(!next.valid())return reply06(r,"400 Bad Request",plain06,"Diseño inválido.");
  draft08=next;applied08=true;
  return reply06(r,"200 OK",plain06,"Recibido. Cierra la red con Atrás en el reloj para aplicar y guardar.");
 }
 Profile06 p{};
 if(!profile06(body,p))return reply06(r,"400 Bad Request",plain06,"Revisa la ciudad (hasta 16 bytes), ambos campos de red y el par de coordenadas. Vuelve e intenta otra vez.");
 Profile06 prev{};
 bool known=readProfile(prev);
 bool moved=!known||strcmp(prev.place.city,p.place.city)||prev.place.lat!=p.place.lat||prev.place.lon!=p.place.lon||prev.place.utcHours!=p.place.utcHours;
 Preferences prefs;
 bool ok=false;
 if(prefs.begin("altir02",false)){
  ok=checks99::saveProfile(prefs,p,moved);
  prefs.end();
 }
 if(!ok)return reply06(r,"500 Internal Server Error",plain06,"No se pudo guardar. Vuelve e intenta otra vez.");
 saved06=true;
 return reply06(r,"200 OK",plain06,"Guardado. Pulsa Atrás en el reloj para cerrar la red y luego elige Sincronizar.");
}
// Called only after the WiFi radio starts. No shared or persistent AP secret.
static void portalKey06(char *pass){
 constexpr char alphabet[]="ABCDEFGHJKLMNPQRSTUVWXYZ23456789";
 static_assert(sizeof(alphabet)==33,"32 symbols required");
 for(int i=0;i<12;i++)pass[i]=alphabet[esp_random()&31];
 pass[12]=0;
}
void stopPortal06(Online06 &net){
 if(portal06){httpd_stop(portal06);portal06=nullptr;}
 if(dns06){dns06->stop();delete dns06;dns06=nullptr;}
 WiFi.softAPdisconnect(true);WiFi.mode(WIFI_OFF);
 // Only read the profile after the HTTP task has stopped.
 if(saved06)load06(net);
}
bool startPortal06(char *pass){
 saved06=false;
 WiFi.persistent(false);
 IPAddress ip(192,168,4,1);
 if(!WiFi.mode(WIFI_AP)){WiFi.mode(WIFI_OFF);return false;}
 portalKey06(pass);
 if(!WiFi.softAPConfig(ip,ip,IPAddress(255,255,255,0))||
    !WiFi.softAP("AltirOS",pass,1,0,1)){
  WiFi.mode(WIFI_OFF);return false;
 }
 httpd_config_t cfg=HTTPD_DEFAULT_CONFIG();
 cfg.uri_match_fn=httpd_uri_match_wildcard;
 cfg.max_req_hdr_len=4096;cfg.stack_size=8192;cfg.max_open_sockets=5;cfg.lru_purge_enable=true;
 cfg.recv_wait_timeout=2;cfg.send_wait_timeout=2;
 httpd_uri_t get={},post={},upload={};upload.uri="/plugins";upload.method=HTTP_POST;upload.handler=upload092;
 get.uri="/*";get.method=HTTP_GET;get.handler=get06;
 post.uri="/guardar";post.method=HTTP_POST;post.handler=post06;
 if(httpd_start(&portal06,&cfg)!=ESP_OK||
    httpd_register_uri_handler(portal06,&upload)!=ESP_OK||
    httpd_register_uri_handler(portal06,&post)!=ESP_OK||
    httpd_register_uri_handler(portal06,&get)!=ESP_OK){
  if(portal06){httpd_stop(portal06);portal06=nullptr;}
  WiFi.mode(WIFI_OFF);return false;
 }
 // Address the form directly even if the phone ignores captive portal discovery.
 dns06=new DNSServer();
 dns06->setTTL(0);
 dns06->start(53,"*",ip);
 return true;
}
static esp_err_t receive06(esp_http_client_event_t *event){
 if(event->event_id==HTTP_EVENT_ON_DATA){
  auto &s=*static_cast<String*>(event->user_data);
  if(event->data_len<0||s.length()+event->data_len>4096||!s.concat((const char*)event->data,event->data_len))return ESP_FAIL;
 }
 return ESP_OK;
}
static bool parse06(const char *data,Forecast06 &f){
 cJSON *root=cJSON_Parse(data);
 if(!root)return false;
 auto cur=cJSON_GetObjectItemCaseSensitive(root,"current");
 auto read=[](cJSON *node,const char *key,double lo,double hi,int &v){
  auto a=cJSON_GetObjectItemCaseSensitive(node,key);
  if(!cJSON_IsNumber(a)||!isfinite(a->valuedouble)||a->valuedouble<lo||a->valuedouble>hi)return false;
  v=lround(a->valuedouble);return true;
 };
 int temp,feel,wind,humidity,code,offset;
 bool ok=read(cur,"temperature_2m",-100,70,temp)&&read(cur,"apparent_temperature",-130,100,feel)&&
  read(cur,"wind_speed_10m",0,500,wind)&&read(cur,"relative_humidity_2m",0,100,humidity)&&
  read(cur,"weather_code",0,99,code)&&read(root,"utc_offset_seconds",-43200,50400,offset);
 if(ok){
  auto daily=cJSON_GetObjectItemCaseSensitive(root,"daily");
  auto item=[&](const char* key,int index,int low,int high,int &value){
   auto arr=cJSON_GetObjectItemCaseSensitive(daily,key);
   auto a=cJSON_GetArrayItem(arr,index);
   if(!cJSON_IsArray(arr)||!cJSON_IsNumber(a)||!isfinite(a->valuedouble)||a->valuedouble<low||a->valuedouble>high)return false;
   value=lround(a->valuedouble);return true;
  };
  int low,high;
  f.range=item("temperature_2m_min",0,-100,70,low)&&item("temperature_2m_max",0,-100,70,high)&&low<=high;
  if(f.range){f.low=low;f.high=high;}
  f.hasDays=true;
  for(int i=1;i<=3;i++){
   int lo,hi,rain,w;
   if(!item("temperature_2m_min",i,-100,70,lo)||!item("temperature_2m_max",i,-100,70,hi)||hi<lo||
      !item("precipitation_probability_max",i,0,100,rain)||!item("weather_code",i,0,99,w)){f.hasDays=false;break;}
   f.days[i-1]={int8_t(lo),int8_t(hi),uint8_t(rain),uint8_t(w)};
  }
  f.temp=temp;f.feels=feel;f.wind=wind;f.humidity=humidity;f.code=code;f.offset=offset;}
 cJSON_Delete(root);return ok;
}
static bool request071(const String &url,String &body){
 Scope081 https(1);
 if(!body.reserve(1536))return false;
 esp_http_client_config_t cfg{};
 cfg.url=url.c_str();cfg.crt_bundle_attach=esp_crt_bundle_attach;cfg.disable_auto_redirect=true;
 cfg.timeout_ms=5500;cfg.event_handler=receive06;cfg.user_data=&body;
 auto client=esp_http_client_init(&cfg);
 if(!client)return false;
 bool ok=esp_http_client_perform(client)==ESP_OK&&esp_http_client_get_status_code(client)==200;
 esp_http_client_cleanup(client);
 return ok;
}
static bool locate071(const char *body,Location06 &place){
 cJSON *root=cJSON_Parse(body);
 if(!root)return false;
 auto rows=cJSON_GetObjectItemCaseSensitive(root,"results");
 cJSON *row=nullptr;
 int found=0;
 Location06 candidate=place;
 String name=folded071(place.city);
 cJSON_ArrayForEach(row,rows){
  auto str=[&](const char *key){return cJSON_GetStringValue(cJSON_GetObjectItemCaseSensitive(row,key));};
  auto country=str("country_code"),city=str("name"),type=str("feature_code");
  if(!country||strcmp(country,"CL")||!city||!type||strncmp(type,"PPL",3)||folded071(city)!=name)continue;
  auto lat=cJSON_GetObjectItemCaseSensitive(row,"latitude"),lon=cJSON_GetObjectItemCaseSensitive(row,"longitude");
  if(!cJSON_IsNumber(lat)||!cJSON_IsNumber(lon))continue;
  candidate.lat=lat->valuedouble;candidate.lon=lon->valuedouble;
  if(!candidate.valid())continue;
  found++;if(found==1)place=candidate;
 }
 cJSON_Delete(root);return found==1;
}
static Result06 resolve071(Profile06 &p){
 String url="https://geocoding-api.open-meteo.com/v1/search?countryCode=CL&language=es&count=5&name=";
 for(const unsigned char *q=(const unsigned char*)p.place.city;*q;q++){
  char escaped[4];snprintf(escaped,sizeof(escaped),"%%%02X",unsigned(*q));url+=escaped;
 }
 String body;
 if(!request071(url,body))return CityOffline071;
 if(!locate071(body.c_str(),p.place))return CityUnknown071;
 Preferences n;
 if(!n.begin("altir02",false))return CitySave071;
 bool ok=checks99::saveProfile(n,p,true);
 n.end();return ok?Ready06:CitySave071;
}
static bool fetch06(const Location06 &p,Forecast06 &f){
 String url=String("https://api.open-meteo.com/v1/forecast?latitude=")+String(p.lat,4)+"&longitude="+String(p.lon,4)+
  "&timezone=auto&forecast_days=4&daily=temperature_2m_min,temperature_2m_max,precipitation_probability_max,weather_code&current=temperature_2m,apparent_temperature,wind_speed_10m,relative_humidity_2m,weather_code";
 String body;
 return request071(url,body)&&parse06(body.c_str(),f);
}
uint32_t sync06(Online06 &net){
 Profile06 p{};
 if(!readProfile(p)){net.result=NoProfile;return 0;}
 WiFi.persistent(false);
 if(!WiFi.mode(WIFI_STA)){net.result=JoinFailed06;WiFi.mode(WIFI_OFF);return 0;}
 WiFi.setAutoReconnect(false);
 WiFi.begin(p.ssid,p.password);
 uint32_t start=millis();
 while(WiFi.status()!=WL_CONNECTED&&millis()-start<12000)delay(80);
 if(WiFi.status()!=WL_CONNECTED){net.result=JoinFailed06;radioOff();return 0;}
 sntp_set_sync_status(SNTP_SYNC_STATUS_RESET);
 configTime(0,0,"pool.ntp.org","time.google.com");
 start=millis();bool synced=false;
 while(millis()-start<8500){
  if(sntp_get_sync_status()==SNTP_SYNC_STATUS_COMPLETED){synced=true;break;}
  delay(80);
 }
 esp_sntp_stop();
 if(!synced||time(nullptr)<1704067200){net.result=TimeFailed06;radioOff();return 0;}
 if(p.place.pending()){
  net.result=resolve071(p);
  if(net.result!=Ready06){radioOff();return 0;}
  net.place=p.place;
 }
 Forecast06 f{};
 bool fresh=fetch06(p.place,f);
 radioOff();
 int32_t offset=fresh?f.offset:p.place.utcHours*3600;
 uint32_t local=uint32_t(time(nullptr)+offset);
 net.result=fresh?Joined06:TimeOnly06;
 // Keep the same offset as the RTC even when only NTP succeeded.
 if(!fresh && net.weather.updated && net.weather.offset!=offset){
  net.weather.offset=offset;
  Preferences cached;
  if(cached.begin("altir02",false)){
   if(cached.putBytes("weather92",&net.weather,sizeof(net.weather))!=sizeof(net.weather))net.result=StorageFailed06;
   cached.end();
  }else net.result=StorageFailed06;
 }
 if(fresh){
  f.updated=local;net.weather=f;
  Preferences n;
  if(n.begin("altir02",false)){
   if(n.putBytes("weather92",&f,sizeof(f))!=sizeof(f))net.result=StorageFailed06;
   n.end();
  }else net.result=StorageFailed06;
 }
 // The physical RTC takes whole seconds. Write close to the next UTC tick
 // after network cleanup and cache writes, not a truncated timestamp from before them.
 timeval current{};
 gettimeofday(&current,nullptr);
 if(current.tv_usec>10000)delay((1000000-current.tv_usec+999)/1000);
 return uint32_t(time(nullptr)+offset);
}
