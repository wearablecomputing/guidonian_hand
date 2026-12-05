
/***************************************
Arduino Nano 33 IoT
Read all analog and digital inputs
Analog threshold: 800
Print everything on one line
***************************************/

void setup() {
  Serial.begin(115200);

  analogReadResolution(10);

  for (int pin = 0; pin <= 13; pin++) {
    pinMode(pin, INPUT);
  }
}

void loop() {

  // Analog inputs A0-A7 (convert to 0 or 1)
  for (int pin = A0; pin <= A7; pin++) {
    int value = analogRead(pin);

    int binaryValue = (value > 800) ? 1 : 0;

    Serial.print(binaryValue);
    Serial.print(" ");
  }

  // Digital inputs D0-D13
  for (int pin = 0; pin <= 10; pin++) {
    Serial.print(digitalRead(pin));
    Serial.print(" ");
  }

  Serial.println();

  delay(20);
}
