const long COMM_BAUD = 9600;

bool setupSerial() {
  Serial.begin(9600);        // USB debug (optional)
  Serial1.begin(COMM_BAUD);   // Nano TX1/RX1
  return true;
}


void sendRobotValues(float target[8]) {

  Serial1.write(0xAA);  // start-of-frame marker

  uint8_t *raw = (uint8_t *)target;
  size_t bytes = 8 * sizeof(float);

  Serial1.write(raw, bytes);
  Serial.println("Sending target values:");
  Serial.println(target[0]);
  Serial.println(target[1]);
  Serial.println(target[2]);
  Serial.println(target[3]);
  Serial.println(target[4]);
  Serial.println(target[5]);
  Serial.println(target[6]);
  Serial.println(target[7]);
  Serial.println();
}


