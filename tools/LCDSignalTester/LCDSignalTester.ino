// =============================================
// In-Circuit LCD Connection Diagnostic
// PCF8574 Backpack + Arduino Uno
// =============================================

#include <Wire.h>

const byte ADDRESS = 0x27;
const byte PROBE = 2;
const byte BACKLIGHT = 0x08;

const byte outputBits[] = {
  0, 1, 2, 4, 5, 6, 7
};

const byte lcdPins[] = {
  4, 5, 6, 11, 12, 13, 14
};

const char* names[] = {
  "RS", "RW", "E", "D4", "D5", "D6", "D7"
};

int selected = -1;

unsigned long tests = 0;
unsigned long highFailures = 0;
unsigned long lowFailures = 0;
unsigned long i2cFailures = 0;

unsigned long lastReport = 0;

// Write directly to PCF8574

bool writeBackpack(byte value) {

  Wire.beginTransmission(ADDRESS);
  Wire.write(value);

  return Wire.endTransmission() == 0;
}

// Reset accumulated statistics

void resetStats() {

  tests = 0;
  highFailures = 0;
  lowFailures = 0;
  i2cFailures = 0;

  lastReport = millis();
}

// Test selected signal

void testSignal() {

  byte mask = 1 << outputBits[selected];

  // All signals LOW, backlight enabled
  if (!writeBackpack(BACKLIGHT)) {
    i2cFailures++;
    return;
  }

  delay(2);

  bool lowReading = digitalRead(PROBE);

  // Raise only the selected signal
  if (!writeBackpack(BACKLIGHT | mask)) {
    i2cFailures++;
    return;
  }

  delay(2);

  bool highReading = digitalRead(PROBE);

  // Restore idle state
  if (!writeBackpack(BACKLIGHT)) {
    i2cFailures++;
    return;
  }

  tests++;

  if (lowReading != LOW) {
    lowFailures++;
  }

  if (highReading != HIGH) {
    highFailures++;
  }
}

// Report results

void report() {

  Serial.println(F("---------------------"));

  Serial.print(F("Signal: "));
  Serial.println(names[selected]);

  Serial.print(F("LCD pin: "));
  Serial.println(lcdPins[selected]);

  Serial.print(F("Completed tests: "));
  Serial.println(tests);

  Serial.print(F("LOW failures: "));
  Serial.println(lowFailures);

  Serial.print(F("HIGH failures: "));
  Serial.println(highFailures);

  Serial.print(F("I2C failures: "));
  Serial.println(i2cFailures);

  if (tests == 0 || i2cFailures > 0) {

    Serial.println(F("RESULT: CHECK I2C"));
  }

  else if (lowFailures == 0 &&
           highFailures == 0) {

    Serial.println(F("RESULT: PASS"));
  }

  else {

    Serial.println(F("RESULT: FAIL"));
  }
}

void setup() {

  Serial.begin(9600);

  Wire.begin();

  #if defined(WIRE_HAS_TIMEOUT)
    Wire.setWireTimeout(25000, true);
  #endif

  pinMode(PROBE, INPUT_PULLUP);

  writeBackpack(BACKLIGHT);

  Serial.println(F("LCD CONNECTION TESTER"));

  Serial.println(F("1 - RS - LCD pin 4"));
  Serial.println(F("2 - RW - LCD pin 5"));
  Serial.println(F("3 - E  - LCD pin 6"));

  Serial.println(F("4 - D4 - LCD pin 11"));
  Serial.println(F("5 - D5 - LCD pin 12"));
  Serial.println(F("6 - D6 - LCD pin 13"));
  Serial.println(F("7 - D7 - LCD pin 14"));

  Serial.println(F("r - Reset counts"));
  Serial.println(F("x - Stop testing"));
}

void loop() {

  if (!Serial.available()) return;

  char command = Serial.read();

  if (command >= '1' && command <= '7') {

    selected = command - '1';

    resetStats();

    for (int i = 0; i < 50; i++) {
      testSignal();
    }

    report();

    selected = -1;
  }
}
