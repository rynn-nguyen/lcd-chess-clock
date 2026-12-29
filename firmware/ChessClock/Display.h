#pragma once
LiquidCrystal_I2C lcd(LCD_ADDRESS,16,2);
char lines[2][17],previous[2][17];
void put(byte y,const char* s,int x=-1){
  int n=strlen(s);if(x<0)x=n<16?(16-n)/2:0;
  for(int i=0;i<n&&x+i<16;i++)lines[y][x+i]=s[i];
}
void put(byte y,const __FlashStringHelper *s,int x=-1){
  char b[17];strncpy_P(b,(PGM_P)s,16);b[16]=0;put(y,b,x);
}
void numberAt(byte y,uint32_t v,int x=-1){
  char b[12];ultoa(v,b,10);put(y,b,x);
}
const char* nameOf(byte i){
  if(used(seats[i]))return data.p[seats[i]].name;
  if(tracked)return "GUEST";
  if(screen==SCORE)return i?"RIGHT":"LEFT";
  return white==i?"WHITE":"BLACK";
}
void names(byte y){
  for(byte i=0;i<2;i++)put(y,nameOf(i),9*i+(7-strlen(nameOf(i)))/2);
}
void clockText(uint32_t v,char *b,bool full,bool blink){
  uint32_t s=(v+999)/1000;
  char sep=blink?' ':':';
  if(!full&&data.tenths&&v&&v<10000){
    int t=(v+99)/100;
    sprintf(b,"%02d%c%d",t/10,blink?' ':'.',t%10);
  }else if(full||s>=3600){
    sprintf(b,"%u%c%02u%c%02u",unsigned(s/3600),sep,unsigned(s/60%60),sep,unsigned(s%60));
  }else sprintf(b,"%02u%c%02u",unsigned(s/60),sep,unsigned(s%60));
}
void timesRow(){
  bool flash=millis()%1000>=500;
  for(byte i=0;i<2;i++){
    if(screen==FLAG&&turn==i&&flash)continue;
    char b[14];clockText(leftMs[i],b,false,screen==PLAY&&turn==i&&flash);
    put(0,b,i*9+(7-strlen(b))/2);
  }
  lines[0][7]='|';
}
void showRate(const Player &p,int x=-1){
  char b[10];unsigned v=rate(p);
  if(!games(p))put(1,F("--"),x);
  else {sprintf(b,"%u.%u%%",v/10,v%10);put(1,b,x);}
}
void winner(byte row,byte i){put(row,nameOf(i),2);put(row,F("WON"),10);}
void render(){
  memset(lines,' ',sizeof(lines)); lines[0][16]=lines[1][16]=0;
  char buf[22];
  switch(screen){
    case HOME:
      put(0,F(TITLE));
      put(1,cursor==0?F("Quick Play"):cursor==1?F("Tracked Game"):cursor==2?F("Players"):cursor==3?F("Statistics"):F("Settings"));break;
    case PEOPLE:case PICK:
      put(0,screen==PEOPLE?F("Players"):side?F("Right player"):F("Left player"));
      if(cursor==GUEST)put(1,screen==PEOPLE?F("New Player"):F("Guest"));
      else put(1,data.p[cursor].name);
      break;
    case TIMES:
      put(0,cursor<3?F("Bullet"):cursor<7?F("Blitz"):cursor<11?F("Rapid"):cursor<13?F("Classical"):F("Time control"));
      if(cursor==CUSTOM_ID)put(1,F("Custom"));
      else{sprintf(buf,"%d + %d",presetMin[cursor],presetInc[cursor]);put(1,buf);}
      break;
    case CUSTOM:case CORRECT:
      if(screen==CUSTOM&&!field){put(0,F("Time odds?"));put(1,odds?F("Yes"):F("No"));}
      else if(screen==CUSTOM&&field>=7){
        if(field==7){put(0,F("Timing mode"));put(1,!edit.mode?F("None"):edit.mode==1?F("Fischer"):F("Simple delay"));}
        if(field==8){put(0,F("Bonus seconds"));numberAt(1,edit.bonus);}
        if(field==9){put(0,F("Custom time"));put(1,F("Confirm & play"));}
      }else{
        byte f=screen==CUSTOM?field-1:field,i=f/3;
        put(0,screen==CUSTOM&&!odds?F("Both clocks"):i?F("Right clock"):F("Left clock"));
        uint32_t v=screen==CUSTOM?60000UL*edit.minutes[i]+1000UL*edit.seconds[i]:adjusted[i];
        clockText(v,buf,true,false);
        put(1,buf,5);put(1,F(">"),4);
        if(millis()%800>500)memset(lines[1]+5+(f%3==0?0:f%3==1?2:5),' ',f%3?2:1);
      }
      break;
    case READY:timesRow();put(1,F("Press to start"));break;
    case PLAY:timesRow();names(1);break;
    case PAUSE:
      timesRow();put(1,!cursor?F("Paused: Resume"):cursor==1?F("Edit time"):cursor==2?F("End game"):F("Discard game"));break;
    case FLAG:timesRow();winner(1,result);break;
    case RESULT:
      put(0,F("Game result"));
      if(cursor<2)winner(1,cursor);else put(1,cursor==2?F("Draw"):F("Discard game"));break;
    case CONFIRM:
      if(result<2)winner(0,result);else put(0,result==2?F("Draw"):F("Discard game?"));
      put(1,cursor?(result==3?F("Yes, discard"):F("Yes, record")):F("No, go back"));break;
    case SCORE:
      names(0);
      for(byte i=0;i<2;i++){
        sprintf(buf,"%u.%d",unsigned(points[i]/2),5*(points[i]%2));
        put(1,buf,9*i+(7-strlen(buf))/2);
      }break;
    case AFTER:
      put(0,F("Session"));
      put(1,!cursor?F("Play again"):cursor==1?F("Change time"):cursor==2?F("Swap sides"):cursor==3?F("Score"):F("End session"));break;
    case PERSON:
      put(0,data.p[person].name);
      put(1,!cursor?F("Statistics"):cursor==1?F("Rename"):cursor==2?F("Reset stats"):cursor==3?F("Delete player"):F("Back"));break;
    case TYPE_NAME:
      put(0,F("Name:"),0);put(0,draft,6);
      for(int i=-3;i<=3;i++)lines[1][7+i*2]=alphabet[wrap(letter+i,LETTERS)];
      lines[1][6]='[';lines[1][8]=']';break;
    case ACTIONS:
      put(0,draft);put(1,!cursor?F("Save"):cursor==1?F("Backspace"):cursor==2?F("Clear"):cursor==3?F("Continue"):F("Cancel"));break;
    case ERASE:
      put(0,deleting?F("Delete"):F("Reset"),0);put(0,data.p[person].name,7);
      put(1,cursor?F("Yes: hold 2s"):F("No"));break;
    case STATS:{
      Player &p=data.p[person];put(0,p.name);
      put(1,!cursor?F("Wins"):cursor==1?F("Losses"):cursor==2?F("Draws"):cursor==3?F("Games"):F("Win rate"),0);
      if(cursor==4)showRate(p,9);
      else numberAt(1,!cursor?p.w:cursor==1?p.l:cursor==2?p.d:games(p),9);
      break;}
    case RANKING:{
      int i=ranked(cursor);
      put(0,byRate?F("By win rate"):F("By wins"));
      if(i<0)put(1,F("No profiles"));
      else{numberAt(1,cursor+1,0);put(1,data.p[i].name,3);
        if(byRate)showRate(data.p[i],10);else numberAt(1,data.p[i].w,11);}
      break;}
    case OPTIONS:
      put(0,!cursor?F("Sound mode"):cursor==1?F("10 sec warning"):cursor==2?F("Show tenths"):F("Settings"));
      if(!cursor)put(1,!data.audio?F("Silent"):data.audio==1?F("Game end"):data.audio==2?F("Alerts"):F("Full"));
      else if(cursor<3)put(1,(cursor==1?data.warn:data.tenths)?F("On"):F("Off"));
      else put(1,cursor==3?F("Alert pattern"):F("Back"));break;
    case SOUND:
      put(0,!cursor?F("Duration ms"):cursor==1?F("Gap ms"):cursor==2?F("Repeats"):cursor==3?F("Passive Hz"):F("Center: preview"));
      if(cursor==4)put(1,DRIVER?F("Hold to save"):F("Driver disabled"));
      else numberAt(1,!cursor?data.alertMs:cursor==1?data.gap:cursor==2?data.repeats:data.pitch*100);
      break;
  }
  if(message&&uint32_t(millis()-messageTime)<1100){memset(lines[1],' ',16);put(1,message);}
  else message=nullptr;
  // Redraw only changed runs.
  for(byte y=0;y<2;y++){
    bool run=false;
    for(byte x=0;x<16;x++){
      if(lines[y][x]==previous[y][x]){run=false;continue;}
      if(!run)lcd.setCursor(x,y);
      run=true;lcd.write(byte(lines[y][x]));previous[y][x]=lines[y][x];
    }
  }
}
