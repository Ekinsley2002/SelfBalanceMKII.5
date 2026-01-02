#ifndef MY_HELPERS_H
#define MY_HELPERS_H

#include <Arduino.h>
#include <IRremote.hpp>

// Home Position            // FL  FL FR  FR  BL  BL BR BR
const int HOME_POSITION[8] = {180, 0, 0, 180, 180, 0, 0, 180};

const int STANDING_POSITION[8] = {145, 25, 35, 155, 145, 25, 35, 155};

const int FLBR_POSITION[8] = {145, 25, 0, 180, 180, 0, 35, 155};

// Modes
const int HOME_MODE = 0;
const int STANDING_MODE = 1;
const int FLBR_MODE = 2;

// CONSTANTS
const int SELF_BALANCE_THRESHOLD = 10;

const int MAXIMUM_OFFSET = 40; // degrees

#endif