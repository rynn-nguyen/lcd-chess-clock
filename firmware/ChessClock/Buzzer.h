#pragma once
#include "Storage.h"
bool sounding=false;
byte pending=0;
uint32_t soundTime;
void beginSound(){ if(DRIVER) pinMode(SOUND_PIN,OUTPUT); }
void outputSound(bool on){
  sounding=on;
  if(DRIVER==1){
    if(on) tone(SOUND_PIN,100U*data.pitch); else noTone(SOUND_PIN);
  } else if(DRIVER==2) digitalWrite(SOUND_PIN,on);
}
void beep(byte count){
  if(!DRIVER)return;
  pending=count-1; outputSound(true); soundTime=millis();
}
void updateSound(uint32_t now){
  if(sounding&&now-soundTime>=data.alertMs){
    outputSound(false); soundTime=now;
  } else if(!sounding&&pending&&now-soundTime>=data.gap){
    pending--; outputSound(true); soundTime=now;
  }
}
