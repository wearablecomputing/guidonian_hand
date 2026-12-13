#include <WiFiNINA.h>
#include <WiFiUdp.h>
#include <OSCBundle.h>

char ssid[] = "to add"; // add your WiFi specs
char pass[] = "to add"; // add your Wifi specs

// YOUR MAC IP ADDRESS
IPAddress outIp(192, 168, 1, 1); //change to your local IP

const unsigned int outPort = 5000;

WiFiUDP Udp;

const int digitalPins[] = {
  0, 1, 2, 3, 4, 5, 6,
  7, 8, 9, 10, 11, 12, 13
};

const int analogPins[] = {
  A0, A1, A2, A3, A4, A5, A6, A7
};

void setup() {
  Serial.begin(115200);

  while (WiFi.begin(ssid, pass) != WL_CONNECTED) {
    delay(5000);
    Serial.println("Connecting to WiFi...");
  }

  Serial.println("WiFi connected!");
  Serial.print("Arduino IP: ");
  Serial.println(WiFi.localIP());

  Udp.begin(8888);

  for (int i = 0; i < 14; i++) {
    pinMode(digitalPins[i], INPUT);
  }
}

void loop() {

  OSCBundle bundle;

  // ALL DIGITAL INPUTS
  for (int i = 0; i < 14; i++) {
    char address[20];

    sprintf(address, "/digital/%d", digitalPins[i]);

    bundle.add(address).add((int32_t)digitalRead(digitalPins[i]));
  }

  // ALL ANALOG INPUTS
  for (int i = 0; i < 8; i++) {
    char address[20];

    sprintf(address, "/analog/%d", i);

    bundle.add(address).add((int32_t)analogRead(analogPins[i]));
  }

  // SEND EVERYTHING IN ONE UDP PACKET
  Udp.beginPacket(outIp, outPort);
  bundle.send(Udp);
  Udp.endPacket();

  bundle.empty();

  delay(100);
}
