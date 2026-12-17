#pragma once
// Timer only. Check all four active-high buttons during pulses and silence.
inline bool timerButtonDown(){
 for(auto pin:pins)if(digitalRead(pin))return true;
 return false;
}
inline bool playTimerAlert(bool buttonWake){
 pinMode(VIB_MOTOR_PIN,OUTPUT);
 digitalWrite(VIB_MOTOR_PIN,LOW);
 if(buttonWake||timerButtonDown())return true;
 constexpr uint16_t segments[]={65,80,65,500,65,80,65,500,65,80,65};
 for(unsigned i=0;i<sizeof(segments)/sizeof(segments[0]);i++){
  digitalWrite(VIB_MOTOR_PIN,(i%2==0)?HIGH:LOW);
  const uint32_t start=millis();
  while(uint32_t(millis()-start)<segments[i]){
   if(timerButtonDown()){
    digitalWrite(VIB_MOTOR_PIN,LOW);
    return true;
   }
   delay(1);
  }
 }
 digitalWrite(VIB_MOTOR_PIN,LOW);
 return false;
}
