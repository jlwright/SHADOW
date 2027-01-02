// =======================================================================================
// ///////////////////////// Drive Variables /////////////////////////////////////////////
// =======================================================================================
#pragma region DriveVariables

boolean isFootMotorStopped = true;
int footDriveSpeed = 0;
long previousFootMillis = millis();

#pragma endregion

// =======================================================================================
// ///////////////////////// Mixing Function for R/C Mode ////////////////////////////////
// =======================================================================================
// #pragma region R/CFunctions
//
// #if FOOT_CONTROLLER == 1
// int leftFoot, rightFoot; // will hold foot speed values (-100 to 100)
// void mixBHD(byte stickX, byte stickY, byte maxDriveSpeed) {
//   // This is BigHappyDude's mixing function, for differential (tank) style drive using two motor controllers.
//   // Takes a joysticks X and Y values, mixes using the diamind mix, and output a value 0-180 for left and right motors.
//   // 180,180 = both feet full speed forward.
//   // 000,000 = both feet full speed reverse.
//   // 180,000 = left foot full forward, right foot full reverse (spin droid clockwise)
//   // 000,180 = left foot full reverse, right foot full forward (spin droid counter-clockwise)
//   // 090,090 = no movement
//   // for simplicity, we think of this diamond matrix as a range from -100 to +100 , then map the final values to servo range (0-180) at the end
//   //  Ramping and Speed mode applied on the droid.
//   if (((stickX <= 113) || (stickX >= 141)) || ((stickY <= 113) || (stickY >= 141))) { //  if movement outside deadzone
//     //  Map to easy grid -100 to 100 in both axis, including deadzones.
//     int YDist = 0; // set to 0 as a default value if no if used.
//     int XDist = 0;
//     if (stickY <= 113) {
//       YDist = (map(stickY, 0, 113, 100, 1)); //  Map the up direction stick value to Drive speed
//     } else if (stickY >= 141) {
//       YDist = (map(stickY, 141, 255, -1, -100)); //  Map the down direction stick value to Drive speed
//     }
//     if (stickX <= 113) {
//       XDist = (map(stickX, 0, 113, -100, -1)); //  Map the left direction stick value to Turn speed
//     } else if (stickX >= 141) {
//       XDist = (map(stickX, 141, 255, 1, 100)); //  Map the right direction stick value to Turn speed
//     }
//
//     /* Debugging by KnightShade
//     //Driving is TOO sensitive.   Need to dial down the turning to a different scale factor.
//     This code will map teh linear values to a flatter value range.
//
//     //The larger SteeringFactor is the less senstitive steering is...
//     //Smaller values give more accuracy in making fine steering corrections
//       XDist*sqrt(XDist+SteeringFactor)
//     */
//     // Convert from Linear to a scaled/exponential Steering system
//     int SteeringFactor = 100; // TODO - move a constant at top of script
//     int TempScaledXDist = (int)(abs(XDist) * sqrt(abs(XDist) + SteeringFactor));
//     int MaxScale = (100 * sqrt(100 + SteeringFactor));
//     XDist = (map(stickX, 0, MaxScale, 1, 100)); //  Map the left direction stick value to Turn speed
//
//     if (stickX <= 113) {
//       XDist = -1 * (map(TempScaledXDist, 0, MaxScale, 1, 100)); //  Map the left direction stick value to Turn speed
//     } else if (stickX >= 141) {
//       XDist = (map(TempScaledXDist, 0, MaxScale, 1, 100)); //  Map the right direction stick value to Turn speed
//     }
//     // END Convert from Linear to a scaled/exponential Steering system
//
//     //  Constrain to Diamond values.  using 2 line equations and find the intersect, boiled down to the minimum
//     //  This was the inspiration; https://github.com/declanshanaghy/JabberBot/raw/master/Docs/Using%20Diamond%20Coordinates%20to%20Power%20a%20Differential%20Drive.pdf
//     float TempYDist = YDist;
//     float TempXDist = XDist;
//     if (YDist > (XDist + 100)) { //  if outside top left.  equation of line is y=x+Max, so if y > x+Max then it is above line
//       // OK, the first fun bit. :)  so for the 2 lines this is always true y = m1*x + b1 and y = m2*x - b2
//       // y - y = m1*x + b1  - m2*x - b2  or 0 = (m1 - m2)*x + b1 - b2
//       // We have y = x+100 and y = ((change in y)/Change in x))x
//       // So:   x = -100/(1-(change in y)/Change in x)) and using y = x+100 we can find y with the new x
//       // Not too bad when simplified. :P
//       TempXDist = -100 / (1 - (TempYDist / TempXDist));
//       TempYDist = TempXDist + 100;
//     } else if (YDist > (100 - XDist)) { //  if outside top right
//       // repeat intesection for y = 100 - x
//       TempXDist = -100 / (-1 - (TempYDist / TempXDist));
//       TempYDist = -TempXDist + 100;
//     } else if (YDist < (-XDist - 100)) { //  if outside bottom left
//       // repeat intesection for y = -x - 100
//       TempXDist = 100 / (-1 - (TempYDist / TempXDist));
//       TempYDist = -TempXDist - 100;
//     } else if (YDist < (XDist - 100)) { //  if outside bottom right
//       // repeat intesection for y = x - 100
//       TempXDist = 100 / (1 - (TempYDist / TempXDist));
//       TempYDist = TempXDist - 100;
//     }
//     //  all coordinates now in diamond. next translate to the diamond coordinates.
//     //  for the left.  send ray to y = x + Max from coordinates along y = -x + b
//     //  find for b, solve for coordinates and resut in y then scale using y = (y - max/2)*2
//     float LeftSpeed = ((TempXDist + TempYDist - 100) / 2) + 100;
//     LeftSpeed = (LeftSpeed - 50) * 2;
//     //  for right send ray to y = -x + Max from coordinates along y = x + b find intersction coordinates and then use the Y vaule and scale.
//     float RightSpeed = ((TempYDist - TempXDist - 100) / 2) + 100;
//     RightSpeed = (RightSpeed - 50) * 2;
//     //  this results in a -100 to 100 range of speeds, so shift to servo range.
//
//     /* Debugging by KnightShade - this didn't do the speed like we expected.  Notice that they are constant values.....
//     // map(maxDriveSpeed, 0, 127, 90, 180); //drivespeed was defined as 0 to 127 for Sabertooth serial, now we want something in an upper servo range (90 to 180)
//     #if leftDirection == 0
//     leftFoot=map(LeftSpeed, -100, 100, 180, 0);
//     #else
//     leftFoot=map(LeftSpeed, -100, 100, 0, 180);
//     #endif
//     #if rightDirection == 0
//     rightFoot=map(RightSpeed, -100, 100, 180, 0);
//     #else
//     rightFoot=map(RightSpeed, -100, 100, 0, 180);
//     #endif
//
//     First pass, treat the throttle as ON/OFF - not an Analog shift (as Sabertooth code does)
//     Based on that Paul passed in Drive Speed 1 or 2.
//     */
//     int maxServoForward = map(maxDriveSpeed, 0, 127, 90, 180); // drivespeed was defined as 0 to 127 for Sabertooth serial, now we want something in an upper servo range (90 to 180)
//     int maxServoReverse = map(maxDriveSpeed, 0, 127, 90, 0);   // drivespeed was defined as 0 to 127 for Sabertooth serial, now we want something in an upper servo range (90 to 0)
// #if leftDirection == 0
//     leftFoot = map(LeftSpeed, -100, 100, maxServoForward, maxServoReverse);
// #else
//     leftFoot = map(LeftSpeed, -100, 100, maxServoReverse, maxServoForward);
// #endif
// #if rightDirection == 0
//     rightFoot = map(RightSpeed, -100, 100, maxServoForward, maxServoReverse);
// #else
//     rightFoot = map(RightSpeed, -100, 100, maxServoReverse, maxServoForward);
// #endif
//     /*  END Knightshade Debug */
//   } else {
//     leftFoot = 90;
//     rightFoot = 90;
//   }
// }
// #endif
//
// #pragma endregion

// =======================================================================================
// ///////////////////////// Drive Functions /////////////////////////////////////////////
// =======================================================================================
#pragma region DriveFunctions

#if FOOT_CONTROLLER == 1
Servo leftFootSignal;
Servo rightFootSignal;
#endif

void stopFeet() {
  #if FOOT_CONTROLLER == 0
    ST->stop();
  #elif FOOT_CONTROLLER == 1
    leftFootSignal.write(90);
    rightFootSignal.write(90);
  #endif
}

boolean ps3FootMotorDrive(PS3BT *myPS3 = PS3Nav) {
  int footDriveSpeed = 0;
  int stickSpeed = 0;
  int turnnum = 0;

  // if (isPS3NavigatonInitialized) {
  //   if (!isStickEnabled) {
  //   #ifdef SHADOW_VERBOSE
  //     if (abs(myPS3->getAnalogHat(LeftHatY) - 128) > joystickFootDeadZoneRange) {
  //       output += "Drive Stick is disabled\r\n";
  //     }
  //   #endif
  //     stopFeet();
  //     isFootMotorStopped = true;
  //   } else if (!myPS3->PS3NavigationConnected) {
  //     stopFeet();
  //     isFootMotorStopped = true;
    // } else if (myPS3->getButtonPress(L1)) {
    //   // TODO:  Does this need to change this when we support dual controller, or covered by improved isStickEnabled
    //   stopFeet();
    //   isFootMotorStopped = true;
    // } else {
      int joystickPosition = myPS3->getAnalogHat(LeftHatY);
      isFootMotorStopped = false;

    #if FOOT_CONTROLLER == 0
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

      if (abs(joystickPosition - 128) < joystickFootDeadZoneRange) {
        footDriveSpeed = 0;
      } else if (footDriveSpeed < stickSpeed) {
        if (stickSpeed - footDriveSpeed < (ramping + 1)) {
          footDriveSpeed += ramping;
        } else {
          footDriveSpeed = stickSpeed;
        }
      } else if (footDriveSpeed > stickSpeed) {
        if (footDriveSpeed - stickSpeed < (ramping + 1)) {
          footDriveSpeed -= ramping;
        } else {
          footDriveSpeed = stickSpeed;
        }
      }

      turnnum = (myPS3->getAnalogHat(LeftHatX));

      // TODO:  Is there a better algorithm here?
      if (abs(footDriveSpeed) > 50) {
        turnnum = (map(myPS3->getAnalogHat(LeftHatX), 54, 200, -(turnspeed / 4), (turnspeed / 4)));
      } else if (turnnum <= 200 && turnnum >= 54) {
        turnnum = (map(myPS3->getAnalogHat(LeftHatX), 54, 200, -(turnspeed / 3), (turnspeed / 3)));
      } else if (turnnum > 200) {
        turnnum = (map(myPS3->getAnalogHat(LeftHatX), 201, 255, turnspeed / 3, turnspeed));
      } else if (turnnum < 54) {
        turnnum = (map(myPS3->getAnalogHat(LeftHatX), 0, 53, -turnspeed, -(turnspeed / 3)));
      }
    #endif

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

      #if FOOT_CONTROLLER == 0
        ST->turn(turnnum * invertTurnDirection);
        ST->drive(footDriveSpeed);
// The Sabertooth won't act on mixed mode packet serial commands until
// it has received power levels for BOTH throttle and turning, since it
// mixes the two together to get diff-drive power levels for both motors.
      #elif FOOT_CONTROLLER == 1
        // Experimental Q85. Untested Madness!!! Use at your own risk and expect your droid to run away in flames.
        // use BigHappyDude's mixing algorythm to get values for each foot...
        if (myPS3->getButtonPress(L2))
          mixBHD(myPS3->getAnalogHat(LeftHatX), myPS3->getAnalogHat(LeftHatY), drivespeed2);
        else
          mixBHD(myPS3->getAnalogHat(LeftHatX), myPS3->getAnalogHat(LeftHatY), drivespeed1);
        // now we've got values for leftFoot and rightFoot, output those somehow...
        leftFootSignal.write(leftFoot);
        rightFootSignal.write(rightFoot);
      #endif
      previousFootMillis = currentMillis;
      return true; // we sent a foot command
    }
    // }
  // }
  return false;
}

void footMotorDrive() {
  // Flood control prevention
  if ((millis() - previousFootMillis) < serialLatency) {
    return;
  }

  if (!isPS3NavigatonInitialized) {
    #ifdef SHADOW_VERBOSE
      output += "Controller is not initialized\r\n";
    #endif
  } else if (!PS3Nav->PS3NavigationConnected) {
    #ifdef SHADOW_VERBOSE
      output += "Controller is not connected\r\n";
    #endif
  } else if (!isDriveStickEnabled) {
    #ifdef SHADOW_VERBOSE
      output += "Drive Stick is disabled\r\n";
    #endif
  } else {
    ps3FootMotorDrive(PS3Nav);
  }
}

#pragma endregion