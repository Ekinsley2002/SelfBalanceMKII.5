#ifndef MY_HELPERS_H
#define MY_HELPERS_H

// Libraries
#include <Arduino.h>
#include <IRremote.hpp>
#include <Servo.h>
#include "motorUtilities.h"

// Setup IR
const int IR_PIN = 12;
decode_results results;
Servo servos[8];

// Pins
const int servoPins[ 8 ] = { 4, 5, 6, 7, 8, 9, 10, 11 };

// Function Declorations

// Function name: gallopingGait
// Input: servos
// Output: specific instructions on how to move the robot
// Process: This will call moveRobot with specific motor positions
void gallopingGait( Servo (&servos)[8] );

// Function name: homePosition
// Input: all the servos for the legs      U   L  U   L    U   L  U   L
// Output: Movement to the home position (180, 0, 0, 180, 180, 0, 0, 180)
// Process: This will call the moveRobot function with the above movements
void homePosition( Servo (&servos)[8] );

// Function name: homePosition
// Input: all the servos for the legs      U   L  U   L    U   L  U   L
// Output: Alternating leg movement to keep robot steadt
// Process: Calls P1 and P2 with delays and home between (may not need home)
void alternatingGallopGait( Servo (&servos)[8] );

// Function name: MoveRobot
// Input: - Array in the following order with a upper and lower for each: FL, FR, BL, BR
//        - Array of destination positions in degrees for each servo
// Output: Modularized movement
// Process: Moves all servos incrementally with 5ms delays between each degree of movement
void moveRobot( Servo (&servos)[8], float destinationPositions[] );

#endif
