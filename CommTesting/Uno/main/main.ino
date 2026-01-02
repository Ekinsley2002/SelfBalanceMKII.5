
// One-wire byte communication test:
// Nano 33 BLE Sense Rev2 as sender, Uno as receiver
//
// Wiring:
//   NANO TX1 (pin 1)  --->  UNO D8 (RX via SoftwareSerial)
//   NANO GND          --->  UNO GND


#include <SoftwareSerial.h>

const int COMM_RX = 8;          // Uno receive pin
const int COMM_TX_UNUSED = 9;   // Not connected, required by SoftwareSerial
const long COMM_BAUD = 38400;

SoftwareSerial linkSerial(COMM_RX, COMM_TX_UNUSED); // RX = COMM_RX

struct Payload {
  float a;
  float b;
};

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);

  Serial.begin(38400);       // USB serial to PC for debug
  linkSerial.begin(COMM_BAUD);

  Serial.println("Uno receiver ready");
}

void loop() {
  // Wait for start-of-frame marker 0xAA
  if (linkSerial.available() > 0) {
    int b = linkSerial.read();
    if (b == 0xAA) {
      Payload p;
      uint8_t *raw = (uint8_t *)&p;

      // Read exactly sizeof(Payload) bytes
      for (size_t i = 0; i < sizeof(Payload); i++) {
        // Wait until a byte is available
        while (!linkSerial.available()) {
          // simple blocking wait for this demo
        }
        raw[i] = linkSerial.read();
      }

      // Blink LED briefly on each received tuple
      digitalWrite(LED_BUILTIN, HIGH);
      delay(20);
      digitalWrite(LED_BUILTIN, LOW);

      Serial.print("Received tuple: a=");
      Serial.print(p.a, 3);
      Serial.print(" b=");
      Serial.println(p.b, 3);
    }
  }
}
