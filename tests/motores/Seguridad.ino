#include <Arduino.h>
extern "C" int test96(int,char *);
extern "C" int count96(void);
void setup(){Serial.begin(115200);}
void loop(){
 if(Serial.read()!='T'){delay(25);return;}
 char line[120];
 Serial.println("SECSTART96");
 for(int i=0;i<count96();i++){
  test96(i,line);Serial.println(line);Serial.flush();delay(5);
 }
 Serial.println("END96");
}
