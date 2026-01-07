// Wiring:
//   NANO TX1 (pin 1)  --->  UNO D8 (RX via SoftwareSerial)
//   NANO GND          --->  UNO GND


//#include <SoftwareSerial.h>

const int COMM_RX = 2;          // Uno receive pin
const int COMM_TX_UNUSED = 9;   // Not connected, required by SoftwareSerial
const long COMM_BAUD = 9600;

//SoftwareSerial linkSerial(COMM_RX, COMM_TX_UNUSED); // RX = COMM_RX

static float target[8];

// Uno comms (simple version)
bool setupSerial() {
  Serial.begin(9600);    // to Nano on RX0/TX0
  return true;
}

float* receiveRobotValues() {
  if (!Serial.available()) return nullptr;

  int b = Serial.read();
  if (b != 0xAA) return nullptr;

  static float target[8];
  uint8_t *raw = (uint8_t *)target;
  size_t needed = 8 * sizeof(float);

  for (size_t i = 0; i < needed; i++) {
    while (!Serial.available()) { }
    raw[i] = Serial.read();
  }

  return target;
}

/* OLD SYSTEM USES SoftwareSerial
bool setupSerial() {
  Serial.begin(9600);       // USB serial to PC for debug
  linkSerial.begin(COMM_BAUD);

  return true;
}


float* receiveRobotValues() {
  if (!linkSerial.available()) {
    return nullptr;                 // nothing yet
  }

  int b = linkSerial.read();

  if (b == 0xAA) {
    uint8_t *raw = (uint8_t *)target;
    size_t needed = 8 * sizeof(float);

    for (size_t i = 0; i < needed; i++) {
      while (!linkSerial.available()) { }
      raw[i] = linkSerial.read();
    }

    return target;
  }

  return nullptr;                   // start byte wasn’t 0xAA
}
*/