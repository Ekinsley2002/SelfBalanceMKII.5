#include <Arduino_BMI270_BMM150.h>

#include <math.h>  // for atan2f, sqrtf

//static int currentMode = HOME_MODE;

static float filteredPitch = 0, filteredRoll = 0;

static float previousPitch = 0, previousRoll = 0;

static float initGx = 0, initGy = 0, initGz = 0;
static float initAx = 0, initAy = 0, initAz = 0;  

static float gx = 0, gy = 0, gz = 0;
static float ax = 0, ay = 0, az = 0;

static const float effectiveness = 0.95;

static float previousTime = 0, currentTime = 0;

static const float balanceTarget = 0;

// Define the K values to adjust the PD controller
static const float Kp_pitch = 0.8, Kd_pitch = 0.03;

static const float Kp_roll = 0.8, Kd_roll = 0.03;

static float motorOffsets[8] = {0, 0, 0, 0, 0, 0, 0, 0};

const float DEADBAND = 0.5f;


// I have to also add a pitch sign and roll sign to ensure my motors are moving in the right direction
// +1 = front, -1 = back  (for pitch)
static const int pitchSign[8] = { 
  +1, +1,  // FL upper, FL lower
  +1, +1,  // FR upper, FR lower
  -1, -1,  // BL upper, BL lower
  -1, -1   // BR upper, BR lower
};

// +1 = left, -1 = right  (for roll)
static const int rollSign[8] = {
  +1, +1,  // FL upper, FL lower
  -1, -1,  // FR upper, FR lower
  +1, +1,  // BL upper, BL lower
  -1, -1   // BR upper, BR lower
};

// these values when mulitplied give the up and back movement, up for upper and back for lower
// invert however needed
static const int motorsUpBack[8] = {1, 1, -1, -1, 1, 1, -1, -1 };

static const float pitchWeight[8] = {1, 0.2, 1, 0.2, 1, 0.2, 1, 0.2};

static const float rollWeight[8] = {1, 0.2, 1, 0.2, 1, 0.2, 1, 0.2};

// dont self correct for home position, only once its standing
static const float homePosition[8] = {180, 0, 0, 180, 180, 0, 0, 180};

// standing still, should be able to correct for this
static const float standingPosition[8] = {145, 25, 35, 155, 145, 25, 35, 155};

// for debug limits timing
static unsigned long lastPrintTime = 0;

void setup() {
  Serial.begin(9600);

  pinMode(LEDR, OUTPUT);

  pinMode(LEDB, OUTPUT);

  //while (!Serial);
  // Initialize IMU
  if (!IMU.begin()) {
    Serial.println("Failed to initialize IMU!");
    while (1);
  }

  if(!setupSerial()) {
    Serial.println("Failed to setup serial!");
    while (1);
  }

  Serial.println("Nano receiver ready");
}

void loop() {


  
  // Get the gyroscope and accelerometer data
  if (IMU.gyroscopeAvailable() && IMU.accelerationAvailable()) {
    IMU.readGyroscope(gx, gy, gz);
    IMU.readAcceleration(ax, ay, az);
  }

  // set current time to previous if this isn't the first time
  currentTime = millis();

  // set the previous time to current if not done
  if (previousTime == 0) {        // first run: just initialize
    previousTime = currentTime;
    return;
  }

  // find the delta time
  float dt_ms = currentTime - previousTime;

  // get the next previous time
  previousTime = currentTime;

  float dt = dt_ms / 1000; // seconds

  // calculate the pitch acceleration
  float pitchAcceleration = atan2f(-ax, sqrtf(ay*ay + az*az)) * 180.0f / PI;

  // calculate the roll acceleration
  float rollAcceleration = atan2f(ay, az) * 180.0f / PI;
  
  // calculate the picth gyroscope
  float pitchGyroscope = previousPitch + gy * dt;

  // calculate the roll gyroscope
  float rollGyroscope = previousRoll + gx * dt;

  // Deadband for gyro values in hopes of reducing noise
  if (fabs(pitchGyroscope) < DEADBAND) pitchGyroscope = 0;
  if (fabs(rollGyroscope)  < DEADBAND) rollGyroscope  = 0;

  // get the filtered pitch
  filteredPitch = effectiveness * pitchGyroscope + (1 - effectiveness) * pitchAcceleration;

  // get the filtered roll
  filteredRoll = effectiveness * rollGyroscope + (1 - effectiveness) * rollAcceleration;

  //Serial.println("Filtered Pitch:");
  //Serial.println(filteredPitch);

  //Serial.println("Filtered Roll:");
  //Serial.println(filteredRoll);

  // determine the errors in pitch and roll to correct
  float pitchError = balanceTarget - filteredPitch;

  float rollError = balanceTarget - filteredRoll;

  // Create deadband for errors, reducing small noise
  if (abs(pitchError) < DEADBAND) pitchError = 0.0f;
  if (abs(rollError) < DEADBAND) rollError = 0.0f;

  float correctionPitch = Kp_pitch * pitchError - Kd_pitch * gy;

  float correctionRoll = Kp_roll * rollError - Kd_roll * gx;

  // from this point I know how much to correct, need to turn into offsets for each motor
  const float MAX_OFFSET = 30.0f;  // clamp in degrees


  // here I am adjusting the motor positions to get back to the standing position
  for (int i = 0; i < 8; i++) {
    // Desired "up/back" movement in robot space for this joint
    float upBack =
        pitchSign[i] * pitchWeight[i] * correctionPitch +
        rollSign[i]  * rollWeight[i]  * correctionRoll;

    // Convert to servo direction (+/-) using your inversion array
    float offset = motorsUpBack[i] * upBack;

    // Clamp to safe range
    if (offset >  MAX_OFFSET) offset =  MAX_OFFSET;
    if (offset < -MAX_OFFSET) offset = -MAX_OFFSET;

    motorOffsets[i] = offset;
  }

  float target[8];
  for (int i = 0; i < 8; i++) {
    target[i] = standingPosition[i] + motorOffsets[i];
  }

  /* FOR DEBUGGING
  if(currentTime - lastPrintTime > 1000) {
    lastPrintTime = currentTime;
    Serial.println("Target:");
    Serial.println(target[0]);
    Serial.println(target[1]);
    Serial.println(target[2]);
    Serial.println(target[3]);
    Serial.println(target[4]);
    Serial.println(target[5]);
    Serial.println(target[6]);
    Serial.println(target[7]);

    Serial.println(" ");
  }
    */
    

  // send the target values to the motors
  sendRobotValues(target);

  previousPitch = filteredPitch;
  previousRoll = filteredRoll;
  
}

/*
int decideMode()
{
  if( !IrReceiver.decode() ) {
    return;
  }

  // decode the data of the IR remote
  auto &d = IrReceiver.decodedIRData;

  // determine if 0 (home) or 1 (gallop)
  switch( d.command ) {

    case 0x16: // 0

      return HOME_MODE;
      break;

    case 0x0c: // 1
      return FLBR_MODE;
      break;
  }

  IrReceiver.resume();
}



int* getMotorValues(int mode){

  switch(mode){
    case 0:
      return HOME_POSITION;
      break;
    case 1:
      return STANDING_POSITION;
      break;
    case 2:
      return FLBR_POSITION;
      break;
  }
}
  */