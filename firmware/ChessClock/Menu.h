#pragma once
#include "Buttons.h"
#include "Clock.h"

uint32_t messageTime=0;
const __FlashStringHelper *message=nullptr;
void notifyUser(const __FlashStringHelper *msg){message=msg;messageTime=millis();}
void moveMenu(int dir,byte count){cursor=wrap(cursor+dir,count);}
void startName(bool fresh){
  creating=fresh;letter=0;
  if(fresh)draft[0]=0;else strcpy(draft,data.p[person].name);
  go(TYPE_NAME);
}
void editTime(int dir,bool ok){
  // fields: odds, left H/M/S, right H/M/S, mode, bonus, accept
  if(dir){
    if(!field)odds=!odds;
    else if(field<=6){
      byte i=(field-1)/3, unit=(field-1)%3;
      uint16_t &m=edit.minutes[i];
      if(unit==0)m=60*wrap(m/60+dir,10)+m%60;
      if(unit==1)m=60*(m/60)+wrap(m%60+dir,60);
      if(unit==2)edit.seconds[i]=wrap(edit.seconds[i]+dir,60);
    } else if(field==7)edit.mode=wrap(edit.mode+dir,3);
    else if(field==8)edit.bonus=wrap(edit.bonus+dir,100);
  }
  if(!ok)return;
  if(field==9){
    if(!odds){edit.minutes[1]=edit.minutes[0]; edit.seconds[1]=edit.seconds[0];}
    for(byte i=0;i<2;i++)if(!edit.minutes[i]&&!edit.seconds[i]){
      field=1+i*3;notifyUser(F("Time must be >0"));return;
    }
    data.custom=edit;chooseTime(CUSTOM_ID);return;
  }
  field++;
  if(field==4&&!odds)field=7;
  if(field==8&&!edit.mode)field=9;
}
void handle(char e,uint32_t now){
  message=nullptr;
  if(e=='L'||e=='R'){
    if(screen==READY||(screen==PLAY&&turn==(e=='R'))){
      pressSide(e=='R',now);
      if(data.audio==3)beep(1);
    }
    return;
  }
  bool ok=e=='c',back=e=='h';
  int dir=e=='+'?1:e=='-'?-1:0;
  if(data.audio==3&&screen!=FLAG&&screen!=PLAY&&screen!=SOUND&&screen!=OPTIONS)beep(1);
  switch(screen){
    case HOME:
      moveMenu(dir,5);
      if(ok){
        if(cursor<2){
          tracked=cursor;side=0;seats[0]=seats[1]=GUEST;
          if(tracked){go(PICK,GUEST);findChoice(1);}
          else go(TIMES,data.preset);
        } else if(cursor==2)go(PEOPLE,GUEST);
        else if(cursor==3){byRate=false;go(RANKING);}
        else go(OPTIONS);
      }
      break;
    case PICK:
      if(back){if(side){side=0;cursor=seats[0];}else go(HOME,1);}
      else if(dir)findChoice(dir);
      else if(ok){
        seats[side]=cursor;
        if(!side){side=1;cursor=GUEST;findChoice(1);}
        else if(cursor==GUEST&&seats[0]==GUEST)notifyUser(F("Pick a profile"));
        else go(TIMES,data.preset);
      }
      break;
    case TIMES:
      moveMenu(dir,CUSTOM_ID+1);
      if(back){if(session)go(AFTER);else endSession();}
      else if(ok){
        if(cursor==CUSTOM_ID){
          edit=data.custom; field=0;
          odds=edit.minutes[0]!=edit.minutes[1]||edit.seconds[0]!=edit.seconds[1];
          go(CUSTOM);
        }else chooseTime(cursor);
      }
      break;
    case CUSTOM:
      if(back)go(TIMES,CUSTOM_ID);else editTime(dir,ok);
      break;
    case READY:
      if(ok||back)go(AFTER);
      break;
    case PLAY:
      if(ok)go(PAUSE);
      break;
    case PAUSE:
      moveMenu(dir,4);
      if(back)ready();
      else if(ok){
        if(cursor==0){stamp=now;go(PLAY);}
        else if(cursor==1){memcpy(adjusted,leftMs,sizeof(leftMs));field=0;go(CORRECT);}
        else if(cursor==2)go(RESULT,2);
        else go(RESULT,3);
      }
      break;
    case CORRECT:
      if(back)go(PAUSE);
      else if(ok){
        if(++field==6){memcpy(leftMs,adjusted,sizeof(leftMs));go(PAUSE);}
      } else if(dir){
        uint32_t &v=adjusted[field/3];
        uint32_t step=field%3==0?3600000UL:field%3==1?60000UL:1000UL;
        if(dir<0)v=v>step?v-step:1000;
        else v=v+step>MAX_TIME?MAX_TIME:v+step;
      }
      break;
    case FLAG:
      if(ok)go(RESULT,result);
      break;
    case RESULT:
      moveMenu(dir,4);
      if(back)go(leftMs[turn]?PAUSE:FLAG);
      else if(ok){result=cursor;go(CONFIRM);}
      break;
    case CONFIRM:
      if(dir)cursor=!cursor;
      if(back||(ok&&!cursor))go(RESULT,result);
      else if(ok)recordResult(result);
      break;
    case SCORE:
      if(ok||back)go(AFTER);
      break;
    case AFTER:
      moveMenu(dir,5);
      if(ok){
        if(cursor==0){ready();break;}
        if(cursor==1)go(TIMES,data.preset);
        else if(cursor==2){
          byte a=seats[0];seats[0]=seats[1];seats[1]=a;
          uint16_t v=points[0];points[0]=points[1];points[1]=v;
          go(SCORE);
        } else if(cursor==3)go(SCORE);
        else if(cursor==4)endSession();
      }
      break;
    case PEOPLE:
      if(back)go(HOME,2);
      else if(dir)findChoice(dir);
      else if(ok){
        if(cursor==GUEST){
          person=0;while(used(person))person++;
          if(person==16)notifyUser(F("All slots full"));
          else startName(true);
        }else{person=cursor;go(PERSON);}
      }
      break;
    case PERSON:
      moveMenu(dir,5);
      if(back||(ok&&cursor==4))go(PEOPLE,person);
      else if(ok){
        if(!cursor)go(STATS);
        else if(cursor==1)startName(false);
        else{deleting=cursor==3;go(ERASE);}
      }
      break;
    case STATS:
      moveMenu(dir,5);if(ok||back)go(PERSON);
      break;
    case RANKING:
      if(back)go(HOME,3);
      else if(ok)byRate=!byRate;
      else if(dir){
        byte n=0;for(byte i=0;i<16;i++)n+=used(i);
        if(n)moveMenu(dir,n);
      }
      break;
    case TYPE_NAME:
      letter=wrap(letter+dir,LETTERS);
      if(back)go(ACTIONS);
      else if(ok){
        byte n=strlen(draft);
        if(n<7&&(n||alphabet[letter]!=' ')){
          draft[n]=alphabet[letter];draft[n+1]=0;
          if(n==6)go(ACTIONS);
        }else if(n==7)go(ACTIONS);
      }
      break;
    case ACTIONS:
      moveMenu(dir,5);
      if(back)go(TYPE_NAME);
      else if(ok){
        byte n=strlen(draft);
        if(!cursor){
          while(n&&draft[n-1]==' ')draft[--n]=0;
          if(!n){notifyUser(F("Name required"));return;}
          for(byte i=0;i<16;i++)if(i!=person&&!strcmp(draft,data.p[i].name)){
            notifyUser(F("Name taken"));return;
          }
          strcpy(data.p[person].name,draft);save();go(PEOPLE,person);
        }else if(cursor==4)go(PEOPLE,creating?GUEST:person);
        else{
          if(cursor==1&&n)draft[n-1]=0;
          if(cursor==2)draft[0]=0;
          go(TYPE_NAME);
        }
      }
      break;
    case ERASE:
      if(dir)cursor=!cursor;
      if(back&&cursor){
        Player &p=data.p[person];
        p.w=p.l=p.d=0;if(deleting)p.name[0]=0;
        save();go(PEOPLE,deleting?GUEST:person);
      }else if((ok||back)&&!cursor)go(PERSON);
      break;
    case OPTIONS:
      moveMenu(dir,5);
      if(back||(ok&&cursor==4))go(HOME,4);
      else if(ok){
        if(cursor==3)go(SOUND);
        else {
          if(!cursor)data.audio=(data.audio+1)%4;
          else if(cursor==1)data.warn=!data.warn;
          else data.tenths=!data.tenths;
          save();
        }
      }
      break;
    case SOUND:
      if(back){save();go(OPTIONS,3);}
      else if(ok){if(cursor==4)beep(data.repeats);else moveMenu(1,5);}
      else if(cursor==0)data.alertMs=10*(1+wrap(data.alertMs/10-1+dir,20));
      else if(cursor==1)data.gap=10*(1+wrap(data.gap/10-1+dir,25));
      else if(cursor==2)data.repeats=1+wrap(data.repeats-1+dir,8);
      else if(cursor==3)data.pitch=2+wrap(data.pitch-2+dir,39);
      else cursor=0;
      break;
  }
}
#include "Display.h"
