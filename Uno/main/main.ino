// Welcome to my quadrupled MKII's controller program
// There is (hopefully) an attatched read me with doumentation of how this works!
// Furthermore, all of my coding sessions are logged in a text document as well. Enjoy!

#include "mainHelper.h"
#include "MotorPositions.h"

const int MAXIMUM_OFFSET = 30;
const float DEADBAND = 20.0f;

void setup() {

  // setup the serial communication
  if(!setupSerial()) {
    Serial.println("Failed to setup serial!");
    while (1);
  }

  Serial.println("Uno receiver ready");
  pinMode(LED_BUILTIN, OUTPUT);

  // attatch each servo to the pins
  for( int i = 0; i < 8; i++ ) {
    servos[ i ].attach( servoPins[ i ] );
  }

  //moveRobot( servos, initialHomePositions );
}

static float lastTarget[8] = {0};

// main loop of the robot
void loop() {
  digitalWrite(LED_BUILTIN, millis() & 512 ? HIGH : LOW);
  float* target = receiveRobotValues();

  // Debug, need to make global constant for debug soon...
  /*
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
    */
  
    /*
  if( target != nullptr && targetInRange( target ) ) {
    moveRobot( servos, target );
  }
    */

  if (target != nullptr && targetInRange(target)) {
    bool changed = false;
    const float MOVE_EPS = 1.0f;   // deg

    for (int i = 0; i < 8; i++) {
      if (fabs(target[i] - lastTarget[i]) > MOVE_EPS) {
        changed = true;
        break;
      }
    }

    if (changed) {
      moveRobot(servos, target);
      for (int i = 0; i < 8; i++) lastTarget[i] = target[i];
    }
  }
}


// Function name: targetInRange
// Input: target values
// Output: true if the target values are in range, false otherwise
// Process: Check if the target values are within the range of the servos
bool targetInRange( float target[] ) {
  for( int i = 0; i < 8; i++ ) {
  // check check all positions with the home position (standing position) (hardcoded for now)
  if(target[i] > homePositions[i] + MAXIMUM_OFFSET || target[i] < homePositions[i] - MAXIMUM_OFFSET) {
    return false;
    }

  // check for infinity
  if (!isfinite(target[i])) return false;
  }
  
  // if everything is in range, return true
  return true;
}


void moveRobot(Servo (&servos)[8], float destinationPositions[]) {
  for (int i = 0; i < 8; i++) {
    int cmd = (int)round(destinationPositions[i]);
    servos[i].write(cmd);
  }
}


/*
// Function name: MoveRobot
// Input: - Array in the following order with a upper and lower for each: FL, FR, BL, BR
// Output: Modularized movement, potential to setup LED output
// Process: One loop to set positions, then move all motors incrementally with 5ms delays
void moveRobot( Servo ( &servos )[ 8 ], float destinationPositions[] ) {
  
  /* FOR DEBUGGING
  Serial.println("Destination position: ");
  for ( int i = 0; i < 8; i++ ) {

    Serial.println(destinationPositions[i]);
  }
  Serial.println();
  Serial.println();
  

  // Get current positions of all servos
  float currentPositions[8];
  for( int i = 0; i < 8; i++ ) {
    currentPositions[i] = servos[i].read();
  }
  
  // Calculate the maximum distance any servo needs to travel
  float maxDistance = 0;
  for (int i = 0; i < 8; i++) {
    float distance = destinationPositions[i] - currentPositions[i];

    // Per-servo deadband: if change < DEADBAND, don't move this joint
    if (fabs(distance) < DEADBAND) {
      destinationPositions[i] = currentPositions[i];  // snap target to current
      distance = 0.0f;
    }

    float absDist = fabs(distance);
    if (absDist > maxDistance) {
      maxDistance = absDist;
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
*/
