#pragma once
#include "Config.h"
struct Key { bool raw,down,held; uint32_t changed,pressed,repeat; };
Key keys[5];
void beginButtons(){
  for(byte i=0;i<5;i++){
    pinMode(pins[i],INPUT_PULLUP);
    keys[i].down=keys[i].raw=!digitalRead(pins[i]);
    keys[i].held=keys[i].down;
  }
}
// Center pauses on press. In menus a short press fires on release.
// Ignore buttons already down at boot, and suppress opposing rocker edges.
char pollButtons(uint32_t now){
  char out=0;
  for(byte i=0;i<5;i++){
    Key &k=keys[i];
    bool raw=!digitalRead(pins[i]);
    if(raw!=k.raw){ k.changed=now; k.raw=raw; }
    if(raw!=k.down && now-k.changed>=20){
      k.down=raw;
      if(raw){
        k.pressed=k.repeat=now; k.held=false;
        if(i==3){
          if(screen==PLAY){ k.held=true; out='c'; }
        } else if(!out) out="LR-c+"[i];
      } else if(i==3&&!k.held) out='c';
    }
    if(!k.down||!k.raw) continue;
    if(i==3&&!k.held&&now-k.pressed>=((screen==ERASE||screen==PAUSE)?2000UL:800UL)){
      out='h'; k.held=true;
    }
    if((i==2||i==4)&&now-k.pressed>=400&&now-k.repeat>=(now-k.pressed>1500?65UL:150UL)){
      k.repeat=now;
      if(!out) out=i==2?'-':'+';
    }
  }
  if((out=='L'||out=='R')&&keys[0].raw&&keys[1].raw) return 0;
  return out;
}
