#pragma once
#include "Storage.h"
byte seats[2]={GUEST,GUEST}, person=0, side=0, letter=0;
uint16_t points[2]={0,0}; // half points
bool tracked=false, creating=false, deleting=false, byRate=false;
char draft[8]={};
const char alphabet[]="ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789 ";
const byte LETTERS=sizeof(alphabet)-1;
bool used(byte i){ return i<16 && data.p[i].name[0]; }
uint32_t games(const Player &p){ return uint32_t(p.w)+p.l+p.d; }
uint16_t rate(const Player &p){
  uint32_t n=games(p);
  return n?(1000UL*p.w+n/2)/n:0;
}
// Find the player at a given rank. Slot number breaks ties.
int ranked(byte rank){
  for(byte i=0;i<16;i++) if(used(i)){
    byte above=0;
    for(byte j=0;j<16;j++) if(used(j)){
      uint16_t a=byRate?rate(data.p[i]):data.p[i].w;
      uint16_t b=byRate?rate(data.p[j]):data.p[j].w;
      if(b>a||(a==b&&j<i))above++;
    }
    if(above==rank)return i;
  }
  return -1;
}
void findChoice(int dir){
  do { cursor=wrap(cursor+dir,17); }
  while(cursor!=GUEST&&(!used(cursor)||(screen==PICK&&side&&cursor==seats[0])));
}
void incrementStat(uint16_t &v){ if(v<65535)v++; }
void recordResult(byte choice){
  // 0 left, 1 right, 2 draw, 3 discard
  if(choice<3){
    for(byte i=0;i<2;i++){
      points[i]+=choice==2?1:(choice==i?2:0);
      if(seats[i]==GUEST)continue;
      Player &p=data.p[seats[i]];
      if(choice==2)incrementStat(p.d);
      else if(choice==i)incrementStat(p.w);
      else incrementStat(p.l);
    }
    if(tracked)save();
  }
  go(SCORE);
}
