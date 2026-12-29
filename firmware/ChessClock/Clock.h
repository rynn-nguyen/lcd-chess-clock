#pragma once
#include "Profiles.h"
#include "Buzzer.h"
const byte presetMin[]={1,1,2,3,3,5,5,10,10,15,30,60,90};
const byte presetInc[]={0,1,1,0,2,0,3,0,5,10,0,0,30};
const byte CUSTOM_ID=sizeof(presetMin);
Control control,edit;
uint32_t leftMs[2],adjusted[2],stamp,delayLeft;
const uint32_t MAX_TIME=35999000UL;
byte turn=0,white=0,result=0,field=0;
bool odds=false,session=false;
uint32_t bonusMs(){return 1000UL*control.bonus;}
void ready(){
  for(byte i=0;i<2;i++)
    leftMs[i]=60000UL*control.minutes[i]+1000UL*control.seconds[i];
  delayLeft=0;
  go(READY);
}
void startTurn(byte which,uint32_t now){
  turn=which; stamp=now;
  delayLeft=control.mode==2?bonusMs():0;
  go(PLAY);
}
void tick(uint32_t now){
  if(screen!=PLAY)return;
  uint32_t elapsed=now-stamp;
  stamp=now;
  if(elapsed<=delayLeft){delayLeft-=elapsed;return;}
  elapsed-=delayLeft;delayLeft=0;
  uint32_t &v=leftMs[turn];
  if(elapsed>=v){
    v=0; result=1-turn; go(FLAG);
    if(data.audio)beep(data.repeats);
  } else {
    if(v>10000 && v-elapsed<=10000 && data.warn && data.audio>=2)beep(1);
    v-=elapsed;
  }
}
void pressSide(byte i,uint32_t now){
  if(screen==READY){white=1-i;startTurn(white,now);}
  else if(screen==PLAY&&i==turn){
    if(control.mode==1){
      leftMs[i]+=bonusMs();
      if(leftMs[i]>MAX_TIME)leftMs[i]=MAX_TIME;
    }
    startTurn(1-i,now);
  }
}
void chooseTime(byte preset){
  data.preset=preset;
  if(preset==CUSTOM_ID)control=data.custom;
  else control=Control{{presetMin[preset],presetMin[preset]},{0,0},1,presetInc[preset]};
  save(); session=true;ready();
}
void endSession(){session=false;points[0]=points[1]=0;go(HOME);}
