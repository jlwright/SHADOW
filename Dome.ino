// =======================================================================================
// ///////////////////////// Dome Variables //////////////////////////////////////////////
// =======================================================================================
#pragma region DomeVariables

byte isAutomateDomeOn = false;
boolean isExecutingDomeCommand = false;
String holoColor = "";
boolean isDomeMotorStopped = true;

int domeTurnDirection = 1;
float domeTargetPosition = 0;
unsigned long domeStopTurnTime = 0;
unsigned long domeStartTurnTime = 0;
int domeStatus = 0;
long previousDomeMillis = millis();

#ifdef DOME_SERIAL_TEECES    
  EasyTransfer ET;
#endif

#ifdef DOME_I2C_TEECES    
  EasyTransferI2C ET;
#endif

#if defined(DOME_SERIAL_TEECES) || defined(DOME_I2C_TEECES)
  struct SEND_DATA_STRUCTURE
  {
    //put your variable definitions here for the data you want to send
    //THIS MUST BE EXACTLY THE SAME ON THE OTHER ARDUINO
    int hpx; // hp movement
    int hpy; // hp movement
    int hpl; // hp light
    int hpa; // hp automation
    int dsp; // 100=no change, 0=random, 1=alarm, 4=whistle, 5=leia, 6=short circut, 10=EQ, 11=alarm2,
  };         // 21=speed1, 22=speed2, 23=speed3, 24=logics+, 25=logics-
  SEND_DATA_STRUCTURE domeData;//give a name to the group of data
#endif 

#pragma endregion

// =======================================================================================
// ///////////////////////// Dome Functions //////////////////////////////////////////////
// =======================================================================================
#pragma region DomeFunctions

void rotateDome(int domeRotationSpeed, String message) {
  currentMillis = millis();
  if ((!isDomeMotorStopped || domeRotationSpeed != 0) &&
     ((currentMillis - previousDomeMillis) > (2 * serialLatency))) {
    #ifdef SHADOW_VERBOSE
      output += "DEBUG:  Dome Rotation called by: ";
      output += message;
      if (domeRotationSpeed < 0) {
        output += "  Spinning Dome Left at speed: ";
      } else if (domeRotationSpeed > 0) {
        output += "  Spinning Dome Right at speed: ";
      } else {
        output += "  Stopping Dome Spin speed: ";
      }
      output += domeRotationSpeed;
      output += "\r\n";
    #endif

    if (domeRotationSpeed != 0) {
      isDomeMotorStopped = false;
    } else {
      isDomeMotorStopped = true;
    }

    previousDomeMillis = currentMillis;
    SyR->motor(domeRotationSpeed);
  }
}

int ps3DomeDrive(PS3BT* myPS3, int controllerNumber) {
  int domeRotationSpeed = 0;
  switch (controllerNumber) {
    case 1:
      if (myPS3->getButtonPress(CROSS) && !(myPS3->getButtonPress(L1)) &&
          !(myPS3->getButtonPress(L2)) && !(myPS3->getButtonPress(PS))) {
        domeRotationSpeed = -75;
      } else if (myPS3->getButtonPress(CIRCLE) && !(myPS3->getButtonPress(L1)) &&
                !(myPS3->getButtonPress(L2)) && !(myPS3->getButtonPress(PS))) {
        domeRotationSpeed = 75;
      }
      break;
    case 2:
      if (!(myPS3->getButtonPress(L1)) && !(myPS3->getButtonPress(L2)) && !(myPS3->getButtonPress(PS))) {
        int joystickPosition = myPS3->getAnalogHat(LeftHatX);
        domeRotationSpeed = (map(joystickPosition, 0, 255, -domespeed, domespeed));
        if ( abs(joystickPosition-128) < joystickDomeDeadZoneRange ) {
          domeRotationSpeed = 0;
        }
      }
    break;
  }
  return domeRotationSpeed;
}

void domeDrive() {
  // Flood control prevention
  // This is intentionally set to double the rate of the Foot Motor Latency
  if ((millis() - previousDomeMillis) < (2 * serialLatency)) {
    return;
  }

  int domeRotationSpeed = 0;
  int ps3NavControlSpeed = 0;
  int ps3Nav2ControlSpeed = 0;

  if (PS3Nav->PS3NavigationConnected) {
    ps3NavControlSpeed = ps3DomeDrive(PS3Nav, 1);
  }
  if (PS3Nav2->PS3NavigationConnected) {
    ps3Nav2ControlSpeed = ps3DomeDrive(PS3Nav2, 2);
  }

  // In a two controller system, give dome priority to the secondary controller.
  // Only allow the "Primary" controller dome control if the Secondary is NOT spinnning it

  if (abs(ps3Nav2ControlSpeed) > 0) {
    domeRotationSpeed = ps3Nav2ControlSpeed;
  } else {
    domeRotationSpeed = ps3NavControlSpeed;
  }
  rotateDome(domeRotationSpeed, "Controller Move");
}

void sendSerialDataToDome(DomeCommand cmdName) {
  isExecutingDomeCommand = true;
  String serialCommand = "";

  switch (cmdName) {
    case PERISCOPE:
      serialCommand = "CMD:PERISCOPE";
      break;
    case LIFEFORMSCANNER:
      serialCommand = "CMD:LIFEFORMSCANNER";
      break;
    case ZAPPER:
      serialCommand = "CMD:ZAPPER";
      break;
    case BADMOTIVATOR:
      serialCommand = "CMD:BADMOTIVATOR";
      break;
    case LIGHTSABER:
      serialCommand = "CMD:LIGHTSABER";
      break;
    case OVERLOAD:
      serialCommand = "CMD:OVERLOAD";
      break;
    case PANELWAVE:
      serialCommand = "CMD:PANELWAVE";
      break;
    case PANELDANCE:
      serialCommand = "CMD:PANELDANCE";
      break;
    case TOGGLEMAGICPANEL:
      serialCommand = "CMD:TOGGLEMAGICPANEL";
      break;
    case TOGGLEHOLOS:
      serialCommand = "CMD:TOGGLEHOLOS";
      break;
    case TOGGLEHOLOAUTOMATION:
      serialCommand = "CMD:TOGGLEHOLOAUTOMATION";
      break;
    case CHANGEHOLOSCOLOR:
      serialCommand = "CMD:CHANGEHOLOSCOLOR" + holoColor;
      break;
    default:
      Serial.println("This is not a dome command");
      isExecutingDomeCommand = false;
      return;
  }

  // Serial.println(serialCommand);
  #ifdef SHADOW_DEBUG
    printAck(serialCommand);
  #endif
  isExecutingDomeCommand = false;
}

void ps3DomeCommand(PS3BT* myPS3, int controllerNumber) {
  switch (controllerNumber) {
    case 1: // no dome commands from controller 1 at this time
      // if (!(myPS3->getButtonPress(L1) || myPS3->getButtonPress(L2) || myPS3->getButtonPress(PS))){
      //   if (myPS3->getButtonClick(UP))
      //     processSoundCommand('1');
      //   else if (myPS3->getButtonClick(RIGHT))
      //     processSoundCommand('2');
      //   else if (myPS3->getButtonClick(DOWN))
      //     processSoundCommand('3');
      //   else if (myPS3->getButtonClick(LEFT))
      //     processSoundCommand('4');
      // } else if (myPS3->getButtonPress(L1)) {
      //   if (myPS3->getButtonClick(UP))
      //     processSoundCommand('5');
      //   else if (myPS3->getButtonClick(RIGHT))
      //     processSoundCommand('6');
      //   else if (myPS3->getButtonClick(DOWN))
      //     processSoundCommand('7');
      //   else if (myPS3->getButtonClick(LEFT))
      //     processSoundCommand('8');
      // } else if (myPS3->getButtonPress(L2)) {
      //   if (myPS3->getButtonClick(UP))
      //     processSoundCommand('9');
      //   else if (myPS3->getButtonClick(DOWN))
      //     processSoundCommand('10');
      //   else if (myPS3->getButtonClick(LEFT))
      //     processSoundCommand('11');
      //   else if (myPS3->getButtonClick(RIGHT))
      //     processSoundCommand('12');
      // }
      break;
    case 2:
      if (!(myPS3->getButtonPress(L1) || myPS3->getButtonPress(L2) || myPS3->getButtonPress(PS))) {
        if (myPS3->getButtonClick(UP)) {
          #ifdef SHADOW_DEBUG
            Serial.println("Right controller: UP, \r\nSending PERISCOPE command");
          #endif
          sendSerialDataToDome(PERISCOPE);
        } else if (myPS3->getButtonClick(RIGHT)) {
          #ifdef SHADOW_DEBUG
            Serial.println("Right controller: RIGHT, \r\nSending LIFEFORMSCANNER command");
          #endif
          sendSerialDataToDome(LIFEFORMSCANNER);
        } else if (myPS3->getButtonClick(DOWN)) {
          #ifdef SHADOW_DEBUG
            Serial.println("Right controller: DOWN, \r\nSending ZAPPER command");
          #endif
          sendSerialDataToDome(ZAPPER);
        } else if (myPS3->getButtonClick(LEFT)) {
          #ifdef SHADOW_DEBUG
            Serial.println("Right controller: LEFT, \r\nSending BADMOTIVATOR command");
          #endif
          sendSerialDataToDome(BADMOTIVATOR);
        }
      } else if (myPS3->getButtonPress(L1)) {
        if (myPS3->getButtonClick(UP)) {
          #ifdef SHADOW_DEBUG
            Serial.println("Right controller: L1 + UP, \r\nSending LIGHTSABER command");
          #endif
          sendSerialDataToDome(LIGHTSABER);
        } else if (myPS3->getButtonClick(RIGHT)) {
          #ifdef SHADOW_DEBUG
            Serial.println("Right controller: L1 + RIGHT, \r\nSending OVERLOAD command");
          #endif
          sendSerialDataToDome(OVERLOAD);
        } else if (myPS3->getButtonClick(DOWN)) {
          #ifdef SHADOW_DEBUG
            Serial.println("Right controller: L1 + DOWN, \r\nSending PANELWAVE command");
          #endif
          sendSerialDataToDome(PANELWAVE);
        } else if (myPS3->getButtonClick(LEFT)) {
          #ifdef SHADOW_DEBUG
            Serial.println("Right controller: L1 + LEFT, \r\nSending PANELDANCE command");
          #endif
          sendSerialDataToDome(PANELDANCE);
        }
      } else if (myPS3->getButtonPress(L2)) {
        // if (myPS3->getButtonClick(UP)) {
        //   #ifdef SHADOW_DEBUG
        //     Serial.println("Right controller: L2 + UP, \r\nSending TOGGLEMAGICPANEL command");
        //   #endif
        //   sendSerialDataToDome(TOGGLEMAGICPANEL);
        // } else if (myPS3->getButtonClick(RIGHT)) {
        //   #ifdef SHADOW_DEBUG
        //     Serial.println("Right controller: L2 + RIGHT, \r\nSending TOGGLEHOLOS command");
        //   #endif
        //   sendSerialDataToDome(TOGGLEHOLOS);
        // } else if (myPS3->getButtonClick(DOWN)) {
        //   #ifdef SHADOW_DEBUG
        //     Serial.println("Right controller: L2 + DOWN, \r\nSending ??? command");
        //   #endif
        //   sendSerialDataToDome(10);
        // } else if (myPS3->getButtonClick(LEFT)) {
        //   #ifdef SHADOW_DEBUG
        //    Serial.println("Right controller: L2 + LEFT, \r\nSending ??? command");
        //   #endif
        //   sendSerialDataToDome(11);
        // }
      }
      break;
  }
}

void domeCommand() {
  if ((millis() - previousDomeMillis) < (2*serialLatency) || isExecutingDomeCommand) {
    return;
  }

  // Give dome command control to PS3Nav2 if it is connected
  if (PS3Nav2->PS3NavigationConnected) {
    ps3DomeCommand(PS3Nav2,2);
  } else if (PS3Nav->PS3NavigationConnected) { // TODO: implement dome commands with controller 1?
    // ps3DomeCommand(PS3Nav,1);
  }
}

void printAck(String serialCommand) {
    output += "DEBUG: ";
    output += serialCommand;
    output += " sent to Dome board";
    output += "\r\n";
    Serial.println(output);
}

void automateDome() {
  if (isAutomateDomeOn) {
    long rndNum;
    int domeSpeed;
    if (domeStatus == 0) { // Dome is currently stopped - prepare for a future turn
      if (domeTargetPosition == 0) { // Dome is currently in the home position - prepare to turn away
        domeStartTurnTime = millis() + (random(3, 10) * 1000);
        rndNum = random(5, 354);
        domeTargetPosition = rndNum; // set the target position to a random degree of a 360 circle - shaving off the first and last 5 degrees

        if (domeTargetPosition < 180) { // Turn the dome in the positive direction
          domeTurnDirection = 1;
          domeStopTurnTime = domeStartTurnTime + ((domeTargetPosition / 360) * time360DomeTurnRight);
        } else { // Turn the dome in the negative direction
          domeTurnDirection = -1;
          domeStopTurnTime = domeStartTurnTime + (((360 - domeTargetPosition) / 360) * time360DomeTurnLeft);
        }
      } else { // Dome is not in the home position - send it back to home
        domeStartTurnTime = millis() + (random(3, 10) * 1000);

        if (domeTargetPosition < 180) {
          domeTurnDirection = -1;
          domeStopTurnTime = domeStartTurnTime + ((domeTargetPosition / 360) * time360DomeTurnLeft);
        } else {
          domeTurnDirection = 1;
          domeStopTurnTime = domeStartTurnTime + (((360 - domeTargetPosition) / 360) * time360DomeTurnRight);
        }

        domeTargetPosition = 0;
      }

      domeStatus = 1; // Set dome status to preparing for a future turn

      #ifdef SHADOW_DEBUG
        output += "Dome Automation: Initial Turn Set\r\n";
        output += "Current Time: ";
        output += millis();
        output += "\r\n Next Start Time: ";
        output += domeStartTurnTime;
        output += "\r\n";
        output += "Next Stop Time: ";
        output += domeStopTurnTime;
        output += "\r\n";
        output += "Dome Target Position: ";
        output += domeTargetPosition;
        output += "\r\n";
      #endif
    }

    if (domeStatus == 1) { // Dome is prepared for a future move - start the turn when ready
      if (domeStartTurnTime < millis()) {
        domeStatus = 2;

        #ifdef SHADOW_DEBUG
          output += "Dome Automation: Ready To Start Turn\r\n";
        #endif
      }
    }

    if (domeStatus == 2) { // Dome is now actively turning until it reaches its stop time
      if (domeStopTurnTime > millis()) {
        domeSpeed = domeAutoSpeed * domeTurnDirection;
        SyR->motor(domeSpeed);

        #ifdef SHADOW_DEBUG
            output += "Turning Now!!\r\n";
        #endif
      } else { // turn completed - stop the motor
        domeStatus = 0;
        SyR->stop();

        #ifdef SHADOW_DEBUG
            output += "STOP TURN!!\r\n";
        #endif
      }
    }
  }
}

#pragma endregion