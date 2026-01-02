// Welcome to my quadrupled MKII's controller program
// There is (hopefully) an attatched read me with doumentation of how this works!
// Furthermore, all of my coding sessions are logged in a text document as well. Enjoy!

#include "mainHelper.h"
#include "MotorPositions.h"

void setup() {

  // setup the serial communication
  if(!setupSerial()) {
    Serial.println("Failed to setup serial!");
    while (1);
  }

  Serial.println("Uno receiver ready");
  pinMode(LED_BUILTIN, OUTPUT);
}

// main loop of the robot
void loop() {
  digitalWrite(LED_BUILTIN, millis() & 512 ? HIGH : LOW);
  float* target = receiveRobotValues();
  if( target != NULL ) {

    Serial.println("Target values received:");
    Serial.println(target[0]);
    Serial.println(target[1]);
    Serial.println(target[2]);
    Serial.println(target[3]);
    Serial.println(target[4]);
    Serial.println(target[5]);
    Serial.println(target[6]);
    Serial.println(target[7]);
    Serial.println();
    //moveRobot( servos, target );
  }
}

// Function name: MoveRobot
// Input: - Array in the following order with a upper and lower for each: FL, FR, BL, BR
// Output: Modularized movement, potential to setup LED output
// Process: One loop to set positions, then move all motors incrementally with 5ms delays
void moveRobot( Servo ( &servos )[ 8 ], float destinationPositions[] ) {

  // Get current positions of all servos
  float currentPositions[8];
  for( int i = 0; i < 8; i++ ) {
    currentPositions[i] = servos[i].read();
  }

  // Calculate the maximum distance any servo needs to travel
  float maxDistance = 0;
  for( int i = 0; i < 8; i++ ) {
    float distance = abs(destinationPositions[i] - currentPositions[i]);
    if( distance > maxDistance ) {
      maxDistance = distance;
    }
  }

  // Move all servos incrementally with small delays
  for( int step = 0; step <= maxDistance; step++ ) {
    for( int i = 0; i < 8; i++ ) {
      float currentPos = currentPositions[i];
      float targetPos = destinationPositions[i];
      
      if( currentPos < targetPos ) {
        servos[i].write(currentPos + 1);
        currentPositions[i]++;
      } else if( currentPos > targetPos ) {
        servos[i].write(currentPos - 1);
        currentPositions[i]--;
      }
    }
    delay(5); // Small delay for smooth movement
  }
}
