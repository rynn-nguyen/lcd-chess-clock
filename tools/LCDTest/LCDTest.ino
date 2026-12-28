#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
    Wire.begin();

    delay(500);

    lcd.init();
    lcd.backlight();
    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print("HELLO WORLD");

    lcd.setCursor(0, 1);
    lcd.print("1234567890");
}

void loop() {
}
