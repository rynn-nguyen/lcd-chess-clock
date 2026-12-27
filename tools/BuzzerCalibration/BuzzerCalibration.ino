#include <EEPROM.h>

// ============================================
// Chess Clock - Phase 0.3
// Buzzer Preset Manager
// ============================================

const byte BUZZER_PIN = 7;
const byte LED_PIN = LED_BUILTIN;

const byte BUZZER_ON = HIGH;
const byte BUZZER_OFF = !BUZZER_ON;

const byte SLOT_COUNT = 9;
const uint16_t MAGIC = 0xBC03;

// ============================================
// Settings
// ============================================

struct Settings {
  uint16_t durationMs;
  uint16_t gapMs;
  uint16_t repetitions;

  uint16_t frequencyHz;
  uint16_t dutyPercent;
  uint16_t totalMs;
};

struct SavedSlot {
  uint16_t magic;
  Settings settings;
};

// Initial working values for first use only
Settings current = {20, 200, 3, 250, 50, 400};

Settings playback;

// Reserve the final 256 bytes for calibration
int storageBase;

// ============================================
// Playback state
// ============================================

enum Mode {
  STOPPED,
  NORMAL,
  MODULATED
};

Mode mode = STOPPED;

bool buzzing = false;

unsigned int completed = 0;

unsigned long lastChange = 0;
unsigned long startTime = 0;
unsigned long periodUs = 0;
unsigned long onTimeUs = 0;

char command[32];
byte commandIndex = 0;

// ============================================
// Hardware
// ============================================

void setBuzzer(bool state) {

  digitalWrite(
    BUZZER_PIN,
    state ? BUZZER_ON : BUZZER_OFF
  );

  digitalWrite(LED_PIN, state ? HIGH : LOW);

  buzzing = state;
}

void stopPlayback() {

  mode = STOPPED;
  setBuzzer(false);
}

// ============================================
// Display settings
// ============================================

void showSettings(const Settings &v) {

  Serial.println(F("--- NORMAL ---"));

  Serial.print(F("Duration: "));
  Serial.print(v.durationMs);
  Serial.println(F(" ms"));

  Serial.print(F("Gap: "));
  Serial.print(v.gapMs);
  Serial.println(F(" ms"));

  Serial.print(F("Repetitions: "));
  Serial.println(v.repetitions);

  Serial.println(F("--- MODULATION ---"));

  Serial.print(F("Frequency: "));
  Serial.print(v.frequencyHz);
  Serial.println(F(" Hz"));

  Serial.print(F("Duty cycle: "));
  Serial.print(v.dutyPercent);
  Serial.println(F("%"));

  Serial.print(F("Total duration: "));
  Serial.print(v.totalMs);
  Serial.println(F(" ms"));

  Serial.println();
}

// ============================================
// EEPROM storage
// ============================================

int slotAddress(byte slot) {

  return storageBase + 1
       + (slot - 1) * sizeof(SavedSlot);
}

bool validSettings(const Settings &v) {

  return
    v.durationMs >= 1 &&
    v.durationMs <= 2000 &&

    v.gapMs >= 1 &&
    v.gapMs <= 1000 &&

    v.repetitions >= 1 &&
    v.repetitions <= 100 &&

    v.frequencyHz >= 10 &&
    v.frequencyHz <= 2000 &&

    v.dutyPercent >= 10 &&
    v.dutyPercent <= 90 &&

    v.totalMs >= 10 &&
    v.totalMs <= 2000;
}

void saveSlot(byte slot) {

  if (slot < 1 || slot > SLOT_COUNT) return;

  SavedSlot data;

  data.magic = MAGIC;
  data.settings = current;

  EEPROM.put(slotAddress(slot), data);

  // Remember most recently saved slot
  EEPROM.update(storageBase, slot);

  Serial.print(F("Saved to S"));
  Serial.println(slot);

  showSettings(current);
}

bool readSlot(byte slot, Settings &destination) {

  if (slot < 1 || slot > SLOT_COUNT) {
    return false;
  }

  SavedSlot data;

  EEPROM.get(slotAddress(slot), data);

  if (data.magic != MAGIC ||
      !validSettings(data.settings)) {

    return false;
  }

  destination = data.settings;

  return true;
}

void listSlots() {

  Serial.println(F("\n=== SAVED PRESETS ==="));

  Serial.println(F("Slot | D G R | F W T"));

  for (byte i = 1; i <= SLOT_COUNT; i++) {

    Settings v;

    Serial.print(F("S"));
    Serial.print(i);
    Serial.print(F(" | "));

    if (readSlot(i, v)) {

      Serial.print(v.durationMs);
      Serial.print(' ');

      Serial.print(v.gapMs);
      Serial.print(' ');

      Serial.print(v.repetitions);
      Serial.print(F(" | "));

      Serial.print(v.frequencyHz);
      Serial.print(' ');

      Serial.print(v.dutyPercent);
      Serial.print(' ');

      Serial.println(v.totalMs);
    }

    else {
      Serial.println(F("Empty"));
    }
  }

  Serial.println();
}

// ============================================
// Normal playback
// ============================================

void startNormal(const Settings &v) {

  stopPlayback();

  playback = v;

  mode = NORMAL;
  completed = 0;

  setBuzzer(true);

  lastChange = millis();
}

void updateNormal() {

  unsigned long now = millis();

  if (buzzing) {

    if (now - lastChange >= playback.durationMs) {

      setBuzzer(false);

      completed++;
      lastChange = now;

      if (completed >= playback.repetitions) {
        stopPlayback();
      }
    }
  }

  else {

    if (now - lastChange >= playback.gapMs) {

      setBuzzer(true);

      lastChange = now;
    }
  }
}

// ============================================
// Modulated playback
// ============================================

void startModulated(const Settings &v) {

  stopPlayback();

  playback = v;

  periodUs = 1000000UL / playback.frequencyHz;

  onTimeUs =
    (periodUs * playback.dutyPercent) / 100UL;

  mode = MODULATED;

  startTime = micros();

  setBuzzer(true);
}

void updateModulated() {

  unsigned long elapsed = micros() - startTime;

  if (elapsed >= playback.totalMs * 1000UL) {

    stopPlayback();
    return;
  }

  unsigned long phase = elapsed % periodUs;

  bool desiredState = phase < onTimeUs;

  if (desiredState != buzzing) {
    setBuzzer(desiredState);
  }
}

// ============================================
// Help
// ============================================

void showHelp() {

  Serial.println(F("\n=== COMMANDS ==="));

  Serial.println(F("d 20  : Duration"));
  Serial.println(F("g 200 : Gap"));
  Serial.println(F("r 3   : Repetitions"));

  Serial.println(F("f 250 : Frequency"));
  Serial.println(F("w 50  : Duty cycle"));
  Serial.println(F("t 400 : Total duration"));

  Serial.println(F("p     : Normal preview"));
  Serial.println(F("m     : Modulated preview"));

  Serial.println(F("s     : Current settings"));
  Serial.println(F("s1-s9 : Save preset"));

  Serial.println(F("p s1  : Play normal preset"));
  Serial.println(F("m s1  : Play modulated preset"));
  Serial.println(F("l s1  : Load preset"));

  Serial.println(F("list  : List presets"));
  Serial.println(F("x     : Stop"));

  Serial.println();
}

// ============================================
// Command processing
// ============================================

void processCommand(char* input) {

  if (strcmp(input, "x") == 0) {

    stopPlayback();
    Serial.println(F("Stopped."));
    return;
  }

  if (strcmp(input, "p") == 0) {

    startNormal(current);
    return;
  }

  if (strcmp(input, "m") == 0) {

    startModulated(current);
    return;
  }

  stopPlayback();

  if (strcmp(input, "s") == 0) {

    showSettings(current);
    return;
  }

  if (strcmp(input, "list") == 0) {

    listSlots();
    return;
  }

  if (strcmp(input, "help") == 0) {

    showHelp();
    return;
  }

  // Save commands: s1 through s9

  if (strlen(input) == 2 &&
      input[0] == 's' &&
      input[1] >= '1' &&
      input[1] <= '9') {

    byte slot = input[1] - '0';

    saveSlot(slot);
    return;
  }

  // Preset playback and loading

  if (strlen(input) == 4 &&
      input[1] == ' ' &&
      input[2] == 's' &&
      input[3] >= '1' &&
      input[3] <= '9') {

    byte slot = input[3] - '0';

    Settings temp;

    if (!readSlot(slot, temp)) {

      Serial.println(F("Empty or invalid slot."));
      return;
    }

    switch (input[0]) {

      case 'p':

        Serial.print(F("Playing normal S"));
        Serial.println(slot);

        startNormal(temp);
        return;

      case 'm':

        Serial.print(F("Playing modulation S"));
        Serial.println(slot);

        startModulated(temp);
        return;

      case 'l':

        current = temp;

        Serial.print(F("Loaded S"));
        Serial.println(slot);

        showSettings(current);
        return;
    }
  }

  // Parameter adjustment

  if (strlen(input) < 3 || input[1] != ' ') {

    Serial.println(F("Invalid command."));
    return;
  }

  char* endPointer;

  long value = strtol(
    input + 2,
    &endPointer,
    10
  );

  if (endPointer == input + 2 ||
      *endPointer != '\0') {

    Serial.println(F("Invalid number."));
    return;
  }

  switch (input[0]) {

    case 'd':
      current.durationMs =
        constrain(value, 1L, 2000L);
      break;

    case 'g':
      current.gapMs =
        constrain(value, 1L, 1000L);
      break;

    case 'r':
      current.repetitions =
        constrain(value, 1L, 100L);
      break;

    case 'f':
      current.frequencyHz =
        constrain(value, 10L, 2000L);
      break;

    case 'w':
      current.dutyPercent =
        constrain(value, 10L, 90L);
      break;

    case 't':
      current.totalMs =
        constrain(value, 10L, 2000L);
      break;

    default:

      Serial.println(F("Unknown command."));
      return;
  }

  showSettings(current);
}

// ============================================
// Serial communication
// ============================================

void readSerial() {

  static bool overflow = false;

  while (Serial.available() > 0) {

    char incoming = Serial.read();

    if (incoming == '\r') continue;

    if (incoming == '\n') {

      if (!overflow && commandIndex > 0) {

        command[commandIndex] = '\0';

        processCommand(command);
      }

      commandIndex = 0;
      overflow = false;
    }

    else if (commandIndex < sizeof(command) - 1) {

      command[commandIndex++] = incoming;
    }

    else {

      overflow = true;
    }
  }
}

// ============================================
// Setup
// ============================================

void setup() {

  digitalWrite(BUZZER_PIN, BUZZER_OFF);

  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);

  stopPlayback();

  Serial.begin(9600);

  storageBase = EEPROM.length() - 256;

  Serial.println(F("Buzzer Calibration v0.3"));

  byte lastSlot = EEPROM.read(storageBase);

  if (readSlot(lastSlot, current)) {

    Serial.print(F("Restored preset S"));
    Serial.println(lastSlot);

    showSettings(current);
  }

  else {

    Serial.println(F("No saved presets yet."));
    Serial.println(F("Enter s to view settings."));
  }

  Serial.println(F("Enter help for commands."));
}

// ============================================
// Main loop
// ============================================

void loop() {

  readSerial();

  switch (mode) {

    case NORMAL:
      updateNormal();
      break;

    case MODULATED:
      updateModulated();
      break;

    case STOPPED:
      break;
  }
}
