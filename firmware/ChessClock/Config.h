#pragma once
#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <EEPROM.h>
#include <string.h>
#include <stdio.h>

const byte LCD_ADDRESS=0x27;
const byte pins[]={2,3,4,5,6}; // left, right, minus, center, plus
const byte SOUND_PIN=7;
const byte DRIVER=0; // 0 disconnected, 1 passive, 2 active. Active-high driver.
#define TITLE "Rynn's Clock"
const byte GUEST=16;
enum Screen { HOME, PICK, TIMES, CUSTOM, READY, PLAY, PAUSE, CORRECT,
  FLAG, RESULT, CONFIRM, SCORE, AFTER, PEOPLE, PERSON, TYPE_NAME,
  ACTIONS, ERASE, STATS, RANKING, OPTIONS, SOUND };
Screen screen=HOME;
byte cursor=0;
void go(Screen next,byte pos=0){ screen=next; cursor=pos; }
int wrap(int n,int count){ return (n+count)%count; }
