// Chess Clock - Button Diagnostics

const byte buttonPins[] = {2, 3, 4, 5, 6};

const char* buttonNames[] = {
  "LEFT",
  "RIGHT",
  "MINUS",
  "CENTER",
  "PLUS"
};

const byte BUTTON_COUNT = 5;
const unsigned long DEBOUNCE_MS = 20;

bool lastReading[BUTTON_COUNT];
bool stableState[BUTTON_COUNT];

unsigned long lastChange[BUTTON_COUNT] = {};
unsigned long pressCount[BUTTON_COUNT] = {};

void setup() {

  Serial.begin(9600);

  for (byte i = 0; i < BUTTON_COUNT; i++) {

    pinMode(buttonPins[i], INPUT_PULLUP);

    lastReading[i] = digitalRead(buttonPins[i]);
    stableState[i] = lastReading[i];
  }

  Serial.println("Button diagnostics ready.");
  Serial.println("s = Show button status");
  Serial.println("r = Reset counters");
}

void loop() {

  unsigned long now = millis();

  for (byte i = 0; i < BUTTON_COUNT; i++) {

    bool reading = digitalRead(buttonPins[i]);

    // Detect changes in electrical signal
    if (reading != lastReading[i]) {

      lastChange[i] = now;
      lastReading[i] = reading;
    }

    // Accept state after debounce period
    if (now - lastChange[i] >= DEBOUNCE_MS) {

      if (reading != stableState[i]) {

        stableState[i] = reading;

        Serial.print("[");
        Serial.print(now);
        Serial.print(" ms] ");

        Serial.print(buttonNames[i]);

        if (stableState[i] == LOW) {

          pressCount[i]++;

          Serial.print(" PRESSED | Count: ");
          Serial.println(pressCount[i]);
        }

        else {

          Serial.println(" RELEASED");
        }
      }
    }
  }

  // Serial commands
  if (Serial.available()) {

    char command = Serial.read();

    if (command == 's') {

      Serial.println("\n--- BUTTON STATUS ---");

      for (byte i = 0; i < BUTTON_COUNT; i++) {

        Serial.print(buttonNames[i]);

        Serial.print(" | D");
        Serial.print(buttonPins[i]);

        Serial.print(" | ");

        Serial.print(
          stableState[i] == LOW
          ? "PRESSED" : "RELEASED"
        );

        Serial.print(" | Count: ");
        Serial.println(pressCount[i]);
      }
    }

    if (command == 'r') {

      for (byte i = 0; i < BUTTON_COUNT; i++) {
        pressCount[i] = 0;
      }

      Serial.println("Counters reset.");
    }
  }
}
