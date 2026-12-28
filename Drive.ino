// =======================================================================================
// ///////////////////////// Drive Variables /////////////////////////////////////////////
// =======================================================================================
byte action = 0;
unsigned long driveMillis = 0;
long previousFootMillis = millis();
boolean isFootMotorStopped = true;
int leftFootSpeed = 0, rightFootSpeed = 0; // Signed Cytron PWM values (-255 to 255)

// =======================================================================================
// ///////////////////////// Mixing Function for R/C Mode ////////////////////////////////
// =======================================================================================
#pragma region R/CFunctions

void mapJoystickToDriveAxes(byte stickX, byte stickY, int &xDist, int &yDist) {
  // Map to easy grid -100 to 100 in both axis, including deadzones.
  yDist = 0; // Set to 0 as a default value if no if is used.
  xDist = 0;

  if (stickY <= (127-joystickFootDeadZoneRange)) {
    yDist = map(stickY, 0, (127-joystickFootDeadZoneRange), 100, 1); // Map up direction stick value to drive speed
  } else if (stickY >= (127+joystickFootDeadZoneRange)) {
    yDist = map(stickY, (127+joystickFootDeadZoneRange), 255, -1, -100); // Map down direction stick value to drive speed
  }
  if (stickX <= (127-joystickFootDeadZoneRange)) {
    xDist = map(stickX, 0, (127-joystickFootDeadZoneRange), -100, -1); // Map left direction stick value to turn speed
  } else if (stickX >= (127+joystickFootDeadZoneRange)) {
    xDist = map(stickX, (127+joystickFootDeadZoneRange), 255, 1, 100); // Map right direction stick value to turn speed
  }
}

void constrainDriveVector(int xDist, int yDist, float &limitedX, float &limitedY) {
  // Use 2 line equations to find the intersection then reduce if over the maximum
  limitedX = xDist;
  limitedY = yDist;

  if (yDist > (xDist + 100)) { // If outside top left, y = x + 100
    limitedX = -100 / (1 - (limitedY / limitedX));
    limitedY = limitedX + 100;
  } else if (yDist > (100 - xDist)) { // If outside top right, y = 100 - x
    limitedX = -100 / (-1 - (limitedY / limitedX));
    limitedY = -limitedX + 100;
  } else if (yDist < (-xDist - 100)) { // If outside bottom left, y = -x - 100
    limitedX = 100 / (-1 - (limitedY / limitedX));
    limitedY = -limitedX - 100;
  } else if (yDist < (xDist - 100)) { // If outside bottom right, y = x - 100
    limitedX = 100 / (1 - (limitedY / limitedX));
    limitedY = limitedX - 100;
  }
}

void setFootSpeeds(float xDist, float yDist, byte maxDriveSpeed) {
  int leftSpeed = (int)(xDist + yDist);
  int rightSpeed = (int)(yDist - xDist);

  byte speedPercent = constrain(maxDriveSpeed, 0, 100);
  int maxFootSpeed = ((int)speedPercent * 255) / 100;
  leftFootSpeed = map(leftSpeed, -100, 100, -maxFootSpeed, maxFootSpeed);
  rightFootSpeed = map(rightSpeed, -100, 100, -maxFootSpeed, maxFootSpeed);
}

void mixBHD(byte stickX, byte stickY, byte maxDriveSpeed) {
  // If movement is outside the deadzone
  if (((stickX <= (127-joystickFootDeadZoneRange)) || (stickX >= 127+joystickFootDeadZoneRange)) || 
  ((stickY <= (127-joystickFootDeadZoneRange)) || (stickY >= 127+joystickFootDeadZoneRange))) {
    int xDist;
    int yDist;
    mapJoystickToDriveAxes(stickX, stickY, xDist, yDist);

    float limitedX;
    float limitedY;
    constrainDriveVector(xDist, yDist, limitedX, limitedY);
    setFootSpeeds(limitedX, limitedY, maxDriveSpeed);
  } else {
    leftFootSpeed = 0;
    rightFootSpeed = 0;
  }
}

#pragma endregion

// =======================================================================================
// ///////////////////////// Drive Functions /////////////////////////////////////////////
// =======================================================================================
#pragma region DriveFunctions

void stopFeet() {
  #ifdef SHADOW_VERBOSE
    Serial.println("Setting foot motor speeds to 0");
  #endif
  FootMotorLeft.setSpeed(0); //-255 (full reverse), 0 (stop), 255 (full forward)
  FootMotorRight.setSpeed(0);
  isFootMotorStopped = true;
}

void ps3FootMotorDrive(PS3BT* myPS3 = PS3Nav) {
  int footDriveSpeed = 0;
  int stickSpeed = 0;
  int turnnum = 0;

  // if (!isPS3NavigatonInitialized) {
  Serial.println("in ps3FootMotorDrive");
    // if (isDriveStickEnabled) {
    //   Serial.println("Drive stick enabled");
    //   #ifdef SHADOW_VERBOSE
    //     if ( abs(myPS3->getAnalogHat(LeftHatY)-128) > joystickFootDeadZoneRange) {
    //       output += "Drive Stick is disabled\r\n";
    //     }
    //   #endif
    //   stopFeet();
    //   // isFootMotorStopped = true;
    // // } else if (myPS3->PS3NavigationConnected) {
    // //   stopFeet();
    //   // isFootMotorStopped = true;
    // // } else if ( myPS3->getButtonPress(L1) ) {
    // //     stopFeet();
    // //     isFootMotorStopped = true;
    // } else {
  int joystickPosition = myPS3->getAnalogHat(LeftHatY);
  isFootMotorStopped = false;

  if (myPS3->getButtonPress(L2)) {
    stickSpeed = map(joystickPosition, 0, 255, -drivespeed2, drivespeed2);
  } else {
    stickSpeed = (map(joystickPosition, 0, 255, -drivespeed1, drivespeed1));
  }

  if (abs(joystickPosition-128) < joystickFootDeadZoneRange) {
    footDriveSpeed = 0;
  } else if (footDriveSpeed < stickSpeed) {
    if (stickSpeed-footDriveSpeed < (ramping+1)) {
      footDriveSpeed += ramping;
    } else {
      footDriveSpeed = stickSpeed;
    }
  } else if (footDriveSpeed > stickSpeed) {
    if (footDriveSpeed-stickSpeed < (ramping+1)) {
      footDriveSpeed -= ramping;
    } else {
      footDriveSpeed = stickSpeed;
    }
  }

  turnnum = myPS3->getAnalogHat(LeftHatX);

  //TODO:  Is there a better algorithm here?
  if (abs(footDriveSpeed) > 50) {
      turnnum = (map(turnnum, 54, 200, -(turnspeed/4), (turnspeed/4)));
  } else if (turnnum <= 200 && turnnum >= 54) {
      turnnum = (map(turnnum, 54, 200, -(turnspeed/3), (turnspeed/3)));
  } else if (turnnum > 200) {
      turnnum = (map(turnnum, 201, 255, turnspeed/3, turnspeed));
  } else if (turnnum < 54) {
      turnnum = (map(turnnum, 0, 53, -turnspeed, -(turnspeed/3)));
  }

  currentMillis = millis();
  if ((currentMillis - previousFootMillis) > serialLatency) {
    #ifdef SHADOW_VERBOSE
      if (footDriveSpeed < -driveDeadBandRange || footDriveSpeed > driveDeadBandRange) {
        output += "Driving Droid at footSpeed: ";
        output += footDriveSpeed;
        output += "!  DriveStick is Enabled\r\n";
        output += "Joystick: ";
        output += myPS3->getAnalogHat(LeftHatX);
        output += "/";
        output += myPS3->getAnalogHat(LeftHatY);
        output += " turnnum: ";
        output += turnnum;
        output += "/";
        output += footDriveSpeed;
        output += " Time of command: ";
        output += millis();
      }
    #endif

    //TODO: implement movement for Cytron
    // if (myPS3->getButtonPress(L2)) //if speed boost button (L2) pressed
    //   mixBHD(myPS3->getAnalogHat(LeftHatX), myPS3->getAnalogHat(LeftHatY), drivespeed2);
    // else
    //   mixBHD(myPS3->getAnalogHat(LeftHatX), myPS3->getAnalogHat(LeftHatY), drivespeed1);

    // FootMotorLeft.setSpeed(leftFootSpeed);
    // FootMotorRight.setSpeed(rightFootSpeed);

    Serial.println("FootMotorLeft = 20, FootMotorRight = 20");
    FootMotorLeft.setSpeed(5);
    FootMotorRight.setSpeed(5);
    delay(1000);

    Serial.println("FootMotorLeft = 0, FootMotorRight = 0");
    FootMotorLeft.setSpeed(0);
    FootMotorRight.setSpeed(0);
    delay(1000);

    Serial.println("FootMotorLeft = 20, FootMotorRight = -20");
    FootMotorLeft.setSpeed(5);
    FootMotorRight.setSpeed(-5);
    delay(1000);

    Serial.println("FootMotorLeft = 0, FootMotorRight = 0");
    FootMotorLeft.setSpeed(0);
    FootMotorRight.setSpeed(0);
    delay(3000);

    previousFootMillis = currentMillis;
    Serial.println("Sent a foot command");
    // return true;
  }
    // }
  // }
  // return false;
}

void footMotorDrive() {
  //Flood control prevention
  if ((millis() - previousFootMillis) < serialLatency) {
    return;
  }

//  Serial.println("in footMotorDrive");
  // if (!isPS3NavigatonInitialized) {
  //   #ifdef SHADOW_VERBOSE
  //     output += "Controller is not initialized\r\n";
  //   #endif
  // } else if (!PS3Nav->PS3NavigationConnected) {
  //   #ifdef SHADOW_VERBOSE
  //     output += "Controller is not connected\r\n";
  //   #endif
  // } else if (!isDriveStickEnabled) {
  //   #ifdef SHADOW_VERBOSE
  //     output += "Drive Stick is disabled\r\n";
  //   #endif
  // } else {
    ps3FootMotorDrive(PS3Nav);
  // }
}

#pragma endregion
