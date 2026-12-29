#pragma once
#include "Config.h"
struct Player { char name[8]; uint16_t w,l,d; };
struct Control { uint16_t minutes[2]; byte seconds[2], mode, bonus; };
struct Data {
  Player p[16];
  Control custom;
  byte preset, audio, alertMs, repeats, gap, pitch, warn, tenths;
};
Data data;
const int BANK=384;
static_assert(sizeof(Data)+5<=BANK,"EEPROM partition overflow");
int bank=-1;
byte sequenceNo=0;
// A completed bank always survives an interrupted write to the other bank.
// Bytes 768..1023 belong to the calibration sketch.
uint16_t checksum(int base){
  uint16_t a=1,b=0;
  for(unsigned i=1;i<sizeof(Data)+3;i++){
    a=(a+EEPROM.read(base+i))%255;
    b=(b+a)%255;
  }
  return a|(b<<8);
}
bool valid(int base){
  uint16_t saved;
  EEPROM.get(base+3+sizeof(Data),saved);
  return EEPROM.read(base)==0xC7 && EEPROM.read(base+1)==1 && saved==checksum(base);
}
void save(){
  int base=bank==0?BANK:0;
  EEPROM.update(base,0);
  EEPROM.update(base+1,1);
  EEPROM.update(base+2,++sequenceNo);
  EEPROM.put(base+3,data);
  uint16_t sum=checksum(base);
  EEPROM.put(base+3+sizeof(Data),sum);
  EEPROM.update(base,0xC7);
  bank=base;
}
void loadData(){
  bool a=valid(0), b=valid(BANK);
  if(a||b){
    bank=(b&&(!a||byte(EEPROM.read(BANK+2)-EEPROM.read(2))==1))?BANK:0;
    sequenceNo=EEPROM.read(bank+2);
    EEPROM.get(bank+3,data);
  } else {
    data.custom=Control{{5,5},{0,0},0,0};
    data.preset=5; data.audio=1; data.alertMs=20; data.gap=200;
    data.repeats=3; data.pitch=8; data.tenths=1;
  }
}
