// Open this file in Arduino IDE. Implementation is in the adjacent tabs.
#include "Menu.h"

void setup() {
  beginButtons();
  beginSound();
  loadData();
  lcd.init();
  lcd.backlight();
  lcd.clear();
  render();
}

void loop() {
  uint32_t now = millis();
  updateSound(now);
  tick(now);
  char event = pollButtons(now);
  if (event) handle(event, now);
  static uint32_t lastRender;
  if (event || uint32_t(now-lastRender)>=40) {
    render();
    lastRender=now;
  }
}
