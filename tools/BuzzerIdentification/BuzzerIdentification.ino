// Buzzer identification diagnostic

const int BUZZER_PIN = 8;

void setup() {
  Serial.begin(9600);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, LOW);

  Serial.println("Buzzer Identification Test");
  Serial.println("Enter 1 for DC test");
  Serial.println("Enter 2 for frequency test");
  Serial.println("Enter 3 for frequency sweep");
}

void loop() {

  if (Serial.available()) {

    char command = Serial.read();

    switch (command) {

      case '1':
        Serial.println("Constant DC test");

        digitalWrite(BUZZER_PIN, HIGH);
        delay(500);
        digitalWrite(BUZZER_PIN, LOW);

        break;

      case '2':
        Serial.println("Frequency test");

        testFrequency(500);
        testFrequency(1000);
        testFrequency(2000);
        testFrequency(3000);

        break;

      case '3':
        Serial.println("Frequency sweep");

        for (int f = 200; f <= 4000; f += 50) {
          tone(BUZZER_PIN, f);
          delay(30);
        }

        noTone(BUZZER_PIN);
        digitalWrite(BUZZER_PIN, LOW);

        break;
    }
  }
}

void testFrequency(int frequency) {

  Serial.print("Frequency: ");
  Serial.println(frequency);

  tone(BUZZER_PIN, frequency);

  delay(400);

  noTone(BUZZER_PIN);
  digitalWrite(BUZZER_PIN, LOW);

  delay(300);
}
