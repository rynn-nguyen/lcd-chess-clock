// ============================================================
// LCD Chess Clock
// Phase 1 - Hardware Diagnostics
// Arduino Uno R3 / Classic Nano
// ============================================================

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// ============================================================
// Hardware configuration
// ============================================================

const byte LEFT_PIN   = 2;
const byte RIGHT_PIN  = 3;
const byte MINUS_PIN  = 4;
const byte CENTER_PIN = 5;
const byte PLUS_PIN   = 6;
const byte BUZZER_PIN = 7;

const byte LCD_COLUMNS = 16;
const byte LCD_ROWS = 2;

const unsigned long DEBOUNCE_MS = 20;

const bool BUZZER_ENABLED = false;

// Set to 0 for automatic LCD address detection.
// Otherwise enter an address such as 0x27.
const byte LCD_OVERRIDE = 0;

// ============================================================
// LCD variables
// ============================================================

LiquidCrystal_I2C* lcd = nullptr;

bool lcdAvailable = false;
byte lcdAddress = 0;

unsigned long startupTime = 0;
bool startupComplete = false;

// ============================================================
// Button configuration
// ============================================================

struct Button {
  byte pin;
  const char* name;

  bool rawState;
  bool stableState;

  unsigned long lastChange;
  unsigned long pressCount;
};

Button buttons[] = {
  {LEFT_PIN,   "LEFT",   HIGH, HIGH, 0, 0},
  {RIGHT_PIN,  "RIGHT",  HIGH, HIGH, 0, 0},
  {MINUS_PIN,  "MINUS",  HIGH, HIGH, 0, 0},
  {CENTER_PIN, "CENTER", HIGH, HIGH, 0, 0},
  {PLUS_PIN,   "PLUS",   HIGH, HIGH, 0, 0}
};

const byte BUTTON_COUNT =
  sizeof(buttons) / sizeof(buttons[0]);

bool displayNeedsUpdate = true;

// ============================================================
// Buzzer variables
// ============================================================

bool buzzerActive = false;

unsigned long buzzerStart = 0;
const unsigned long BUZZER_DURATION = 50;

// ============================================================
// I2C scanner
// ============================================================

bool isBackpackAddress(byte address) {

  return
    (address >= 0x20 && address <= 0x27) ||
    (address >= 0x38 && address <= 0x3F);
}

byte scanI2C() {

  Serial.println(F("\n--- I2C SCAN ---"));

  byte deviceCount = 0;
  byte candidateCount = 0;
  byte candidate = 0;

  bool overrideFound = false;

  for (byte address = 0x08; address <= 0x77; address++) {

    Wire.beginTransmission(address);

    byte error = Wire.endTransmission();

    if (error == 0) {

      Serial.print(F("Device detected at 0x"));

      if (address < 16) {
        Serial.print('0');
      }

      Serial.println(address, HEX);

      deviceCount++;

      if (address == LCD_OVERRIDE) {
        overrideFound = true;
      }

      if (isBackpackAddress(address)) {

        candidate = address;
        candidateCount++;
      }
    }
  }

  Serial.print(F("Total devices: "));
  Serial.println(deviceCount);

  if (LCD_OVERRIDE != 0) {

    if (overrideFound) {
      return LCD_OVERRIDE;
    }

    Serial.println(F("LCD override not found."));
    return 0;
  }

  if (candidateCount == 1) {
    return candidate;
  }

  if (candidateCount > 1) {

    Serial.println(
      F("Multiple possible LCD addresses.")
    );

    Serial.println(
      F("Set LCD_OVERRIDE manually.")
    );
  }

  return 0;
}

// ============================================================
// LCD initialization
// ============================================================

void initializeLCD() {

  lcdAddress = scanI2C();

  if (lcdAddress == 0) {

    Serial.println(F("LCD candidate not detected."));
    Serial.println(F("Serial diagnostics still available."));

    return;
  }

  static LiquidCrystal_I2C display(
    lcdAddress,
    LCD_COLUMNS,
    LCD_ROWS
  );

  lcd = &display;

  lcd->init();
  lcd->backlight();
  lcd->clear();

  lcdAvailable = true;

  lcd->setCursor(0, 0);
  lcd->print(F("Rynn's Clock"));

  lcd->setCursor(0, 1);
  lcd->print(F("LCD TEST 1234567"));

  Serial.print(F("LCD initialized at 0x"));
  Serial.println(lcdAddress, HEX);

  Serial.println(F("Verify both LCD rows visually."));
}

// ============================================================
// Button initialization
// ============================================================

void initializeButtons() {

  for (byte i = 0; i < BUTTON_COUNT; i++) {

    pinMode(buttons[i].pin, INPUT_PULLUP);

    buttons[i].rawState =
      digitalRead(buttons[i].pin);

    buttons[i].stableState =
      buttons[i].rawState;

    buttons[i].lastChange = millis();
  }

  Serial.println(F("Buttons initialized."));
}

// ============================================================
// Button event reporting
// ============================================================

void reportButtonEvent(byte index) {

  Button &button = buttons[index];

  Serial.print('[');
  Serial.print(millis());
  Serial.print(F(" ms] "));

  Serial.print(button.name);

  if (button.stableState == LOW) {

    button.pressCount++;

    Serial.print(F(" PRESSED | Count: "));
    Serial.println(button.pressCount);
  }

  else {

    Serial.println(F(" RELEASED"));
  }

  displayNeedsUpdate = true;
}

// ============================================================
// Nonblocking button debounce
// ============================================================

void updateButtons() {

  unsigned long now = millis();

  for (byte i = 0; i < BUTTON_COUNT; i++) {

    Button &button = buttons[i];

    bool reading = digitalRead(button.pin);

    if (reading != button.rawState) {

      button.rawState = reading;
      button.lastChange = now;
    }

    if (now - button.lastChange >= DEBOUNCE_MS) {

      if (button.stableState != button.rawState) {

        button.stableState = button.rawState;

        reportButtonEvent(i);
      }
    }
  }
}

// ============================================================
// LCD utility
// ============================================================

void printLCDRow(byte row, const char* text) {

  if (!lcdAvailable) return;

  lcd->setCursor(0, row);

  byte i = 0;

  while (text[i] != '\0' && i < LCD_COLUMNS) {

    lcd->print(text[i]);
    i++;
  }

  while (i < LCD_COLUMNS) {

    lcd->print(' ');
    i++;
  }
}

// ============================================================
// Display button states
// ============================================================

void updateLCD() {

  if (!lcdAvailable) return;
  if (!startupComplete) return;
  if (!displayNeedsUpdate) return;

  displayNeedsUpdate = false;

  byte pressedCount = 0;
  byte lastPressed = 0;

  char stateRow[17] = "L R - C +       ";

  for (byte i = 0; i < BUTTON_COUNT; i++) {

    if (buttons[i].stableState == LOW) {

      pressedCount++;
      lastPressed = i;

      stateRow[i * 2] = '*';
    }
  }

  if (pressedCount == 0) {

    printLCDRow(0, "Press a button");
  }

  else if (pressedCount == 1) {

    printLCDRow(0, buttons[lastPressed].name);
  }

  else {

    printLCDRow(0, "MULTIPLE PRESSED");
  }

  printLCDRow(1, stateRow);
}

// ============================================================
// Buzzer diagnostics
// ============================================================

void startBuzzerTest() {

  if (!BUZZER_ENABLED) {

    Serial.println(F("Buzzer disabled in configuration."));
    return;
  }

  digitalWrite(BUZZER_PIN, HIGH);

  buzzerStart = millis();
  buzzerActive = true;

  Serial.println(F("Buzzer test started."));
}

void updateBuzzer() {

  if (!buzzerActive) return;

  if (millis() - buzzerStart >= BUZZER_DURATION) {

    digitalWrite(BUZZER_PIN, LOW);

    buzzerActive = false;

    Serial.println(F("Buzzer test complete."));
  }
}

// ============================================================
// Serial diagnostic functions
// ============================================================

void printButtonStatus() {

  Serial.println(F("\n--- BUTTON STATUS ---"));

  for (byte i = 0; i < BUTTON_COUNT; i++) {

    Serial.print(buttons[i].name);

    Serial.print(F(" | D"));
    Serial.print(buttons[i].pin);

    Serial.print(F(" | "));

    if (buttons[i].stableState == LOW) {
      Serial.print(F("PRESSED"));
    }

    else {
      Serial.print(F("RELEASED"));
    }

    Serial.print(F(" | Count: "));
    Serial.println(buttons[i].pressCount);
  }

  Serial.println();
}

void resetButtonCounts() {

  for (byte i = 0; i < BUTTON_COUNT; i++) {

    buttons[i].pressCount = 0;
  }

  Serial.println(F("Button counts reset."));
}

void showHelp() {

  Serial.println(F("\n--- COMMANDS ---"));

  Serial.println(F("s : Show button status"));
  Serial.println(F("r : Reset button counts"));
  Serial.println(F("b : Test buzzer"));
  Serial.println(F("i : Scan I2C"));
  Serial.println(F("h : Show help"));

  Serial.println();
}

void readSerial() {

  if (buzzerActive) return;

  if (!Serial.available()) return;

  char input = Serial.read();

  switch (input) {

    case 's':
      printButtonStatus();
      break;

    case 'r':
      resetButtonCounts();
      break;

    case 'b':
      startBuzzerTest();
      break;

    case 'i':
      scanI2C();
      break;

    case 'h':
      showHelp();
      break;

    case '\r':
    case '\n':
      break;

    default:
      Serial.println(F("Unknown command."));
      break;
  }
}

// ============================================================
// Setup
// ============================================================

void setup() {

  Serial.begin(9600);

  Serial.println(F("\n========================"));
  Serial.println(F("CHESS CLOCK DIAGNOSTICS"));
  Serial.println(F("Version 1.0"));
  Serial.println(F("========================"));

  Wire.begin();

  #if defined(WIRE_HAS_TIMEOUT)
    Wire.setWireTimeout(25000, true);
  #endif

  initializeButtons();

  if (BUZZER_ENABLED) {

    digitalWrite(BUZZER_PIN, LOW);
    pinMode(BUZZER_PIN, OUTPUT);
  }

  initializeLCD();

  showHelp();
  printButtonStatus();

  startupTime = millis();
}

// ============================================================
// Main loop
// ============================================================

void loop() {

  updateBuzzer();

  updateButtons();

  readSerial();

  if (!startupComplete &&
      millis() - startupTime >= 2000) {

    startupComplete = true;
    displayNeedsUpdate = true;
  }

  updateLCD();
}
