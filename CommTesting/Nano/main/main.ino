

// One-wire byte communication test:
// Nano 33 BLE Sense Rev2 as sender (3.3 V)
// Uno as receiver (5 V)
//
// Wiring:
//   NANO TX1 (pin 1)  --->  UNO D8 (RX via SoftwareSerial)
//   NANO GND          --->  UNO GND
//
// Note: Nano 33 BLE Sense Rev2 is 3.3 V logic. This direction (Nano -> Uno) is safe.
//       We avoid sending 5 V from the Uno into the Nano.

const long COMM_BAUD = 38400;

struct Payload {
  float a;
  float b;
};

byte counter = 0;

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);

  Serial.begin(38400);          // USB serial for debug (optional)
  // Don't wait for Serial, so it runs even if no monitor is open

  Serial1.begin(COMM_BAUD);    // Hardware UART on pins 0 (RX1) / 1 (TX1)

  Serial.println("Nano sender ready");
}

void loop() {
  // Example tuple of floats: change however you like
  Payload p;
  p.a = counter * 0.1f;        // e.g. 0.0, 0.1, 0.2, ...
  p.b = counter * 0.2f;        // e.g. 0.0, 0.2, 0.4, ...

  // Send a start marker then the raw bytes of the struct
  Serial1.write(0xAA);         // simple start-of-frame byte
  Serial1.write((uint8_t *)&p, sizeof(Payload));

  Serial.print("Sent tuple: a=");
  Serial.print(p.a, 3);
  Serial.print(" b=");
  Serial.println(p.b, 3);

  // Brief blink so you can see it's sending
  digitalWrite(LED_BUILTIN, HIGH);
  delay(10);
  digitalWrite(LED_BUILTIN, LOW);

  counter++;
  delay(10);
}
