// =======================================================================================
// ///////////////////////// Drive Variables /////////////////////////////////////////////
// =======================================================================================
byte action = 0;
unsigned long driveMillis = 0;
long previousFootMillis = millis();
boolean isFootMotorStopped = true;
int leftFoot, rightFoot; // Signed Cytron PWM values (-255 to 255)

// =======================================================================================
// ///////////////////////// Mixing Function for R/C Mode ////////////////////////////////
// =======================================================================================
#pragma region R/CFunctions

void mixBHD(byte stickX, byte stickY, byte maxDriveSpeed) {
  if (((stickX <= 113) || (stickX >= 141)) || ((stickY <= 113) || (stickY >= 141))) {
    // If movement outside deadzone
    // Map to easy grid -100 to 100 in both axis, including deadzones.
    int YDist = 0; // set to 0 as a default value if no if used.
    int XDist = 0;

    if (stickY <= 113) {
      YDist = (map(stickY, 0, 113, 100, 1)); // Map the up direction stick value to Drive speed
    } else if (stickY >= 141) {
      YDist = (map(stickY, 141, 255, -1, -100)); // Map the down direction stick value to Drive speed
    }
    if (stickX <= 113) {
      XDist = (map(stickX, 0, 113, -100, -1)); // Map the left direction stick value to Turn speed
    } else if (stickX >= 141) {
      XDist = (map(stickX, 141, 255, 1, 100)); // Map the right direction stick value to Turn speed
    }

    // Constrain to Diamond values.  using 2 line equations and find the intersect, boiled
    // down to the minimum. This was the inspiration; 
    // https://github.com/declanshanaghy/JabberBot/raw/master/Docs/Using%20Diamond%20Coordinates%20to%20Power%20a%20Differential%20Drive.pdf
    float TempYDist = YDist;
    float TempXDist = XDist;

    if (YDist > (XDist + 100)) { // if outside top left, y = x + 100
      TempXDist = -100 / (1 - (TempYDist / TempXDist));
      TempYDist = TempXDist + 100;
    } else if (YDist > (100 - XDist)) { //  if outside top right, y = 100 - x
      TempXDist = -100 / (-1 - (TempYDist / TempXDist));
      TempYDist = -TempXDist + 100;
    } else if (YDist < (-XDist - 100)) { //  if outside bottom left, y = -x - 100
      TempXDist = 100 / (-1 - (TempYDist / TempXDist));
      TempYDist = -TempXDist - 100;
    } else if (YDist < (XDist - 100)) { //  if outside bottom right, y = x - 100
      TempXDist = 100 / (1 - (TempYDist / TempXDist));
      TempYDist = TempXDist - 100;
    }
    // All coordinates are now inside the diamond. Combine the drive and
    // turn coordinates directly into signed left/right wheel speeds.
    int leftSpeed = (int)(TempXDist + TempYDist);
    int rightSpeed = (int)(TempYDist - TempXDist);

    byte speedPercent = constrain(maxDriveSpeed, 0, 100);
    int maxCytronSpeed = ((int)speedPercent * 255) / 100;
    leftFoot = map(leftSpeed, -100, 100, -maxCytronSpeed, maxCytronSpeed);
    rightFoot = map(rightSpeed, -100, 100, -maxCytronSpeed, maxCytronSpeed);
  } else {
    leftFoot = 0;
    rightFoot = 0;
  }
}

#pragma endregion

// =======================================================================================
// ///////////////////////// Drive Functions /////////////////////////////////////////////
// =======================================================================================
#pragma region DriveFunctions

void stopFeet() {
  footMotorLeft.setSpeed(0); //-255 (full reverse), 0 (stop), 255 (full forward)
  footMotorRight.setSpeed(0);
}

boolean ps3FootMotorDrive(PS3BT* myPS3 = PS3Nav) {
  int footDriveSpeed = 0;
  int stickSpeed = 0;
  int turnnum = 0;

  if (!isPS3NavigatonInitialized) {
   Serial.println("in ps3FootMotorDrive");
    if (isDriveStickEnabled) {
      Serial.println("Drive stick enabled");
      #ifdef SHADOW_VERBOSE
        if ( abs(myPS3->getAnalogHat(LeftHatY)-128) > joystickFootDeadZoneRange) {
          output += "Drive Stick is disabled\r\n";
        }
      #endif
      stopFeet();
      isFootMotorStopped = true;
    } else if (myPS3->PS3NavigationConnected) {
      stopFeet();
      isFootMotorStopped = true;
    // } else if ( myPS3->getButtonPress(L1) ) {
    //     //TODO:  Does this need to change this when we support dual controller, or covered by improved isStickEnabled
    //     //***MIGHT NEED TO COMMENT THIS ELSE OUT
    //     stopFeet();
    //     isFootMotorStopped = true;
    } else {
      int joystickPosition = myPS3->getAnalogHat(LeftHatY);
      isFootMotorStopped = false;

      // TODO: convert sabertooth code to work for cytron
      if (myPS3->getButtonPress(L2)) {
        int throttle = 0;
        if (joystickPosition < 127) {
          throttle = joystickPosition - myPS3->getAnalogButton(L2);
        } else {
          throttle = joystickPosition + myPS3->getAnalogButton(L2);
        }
        stickSpeed = (map(throttle, -255, 510, -drivespeed2, drivespeed2));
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
          turnnum = (map(myPS3->getAnalogHat(LeftHatX), 54, 200, -(turnspeed/4), (turnspeed/4)));
      } else if (turnnum <= 200 && turnnum >= 54) {
          turnnum = (map(myPS3->getAnalogHat(LeftHatX), 54, 200, -(turnspeed/3), (turnspeed/3)));
      } else if (turnnum > 200) {
          turnnum = (map(myPS3->getAnalogHat(LeftHatX), 201, 255, turnspeed/3, turnspeed));
      } else if (turnnum < 54) {
          turnnum = (map(myPS3->getAnalogHat(LeftHatX), 0, 53, -turnspeed, -(turnspeed/3)));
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
//              if (myPS3->getButtonPress(L2)) //if speed boost button (L2) pressed
//                mixBHD(myPS3->getAnalogHat(LeftHatX), myPS3->getAnalogHat(LeftHatY), drivespeed2);
//              else
//                mixBHD(myPS3->getAnalogHat(LeftHatX), myPS3->getAnalogHat(LeftHatY), drivespeed1);
        //now we've got values for leftFoot and rightFoot, output those somehow...
        //MIGHT NEED TO MAP FROM -100 > 100 to 0 > 255
//              footMotorLeft.setSpeed(leftFoot); //0 (stop) - 255 (full speed)
//              footMotorRight.setSpeed(rightFoot); //0 (stop) - 255 (full speed)
        Serial.println("footMotorLeft = 20, footMotorRight = 20");
        footMotorLeft.setSpeed(5);
        footMotorRight.setSpeed(5);
        delay(1000);

        // Stop both motors
        Serial.println("footMotorLeft = 0, footMotorRight = 0");
        footMotorLeft.setSpeed(0);
        footMotorRight.setSpeed(0);
        delay(1000);

        // Run Motor 1 forward and Motor 2 backward (spin in place)
        Serial.println("footMotorLeft = 20, footMotorRight = -20");
        footMotorLeft.setSpeed(5);
        footMotorRight.setSpeed(-5);
        delay(1000);

        // Stop both motors
        Serial.println("footMotorLeft = 0, footMotorRight = 0");
        footMotorLeft.setSpeed(0);
        footMotorRight.setSpeed(0);
        delay(3000);

        previousFootMillis = currentMillis;
        Serial.println("send a foot command");
        return true; //we sent a foot command
      }
    }
  }
  return false;
}

void footMotorDrive() {
  //Flood control prevention
  if ((millis() - previousFootMillis) < serialLatency) {
    return;
  }
//  Serial.println("in footMotorDrive");
//  if (PS3Nav->PS3NavigationConnected) {
    ps3FootMotorDrive(PS3Nav);
//  }
}

#pragma endregion
