// =======================================================================================
// ///////////////////////// PS3 Controller Variables ////////////////////////////////////
// =======================================================================================
#pragma region ControllerVariables

uint32_t msgLagTime = 0;
uint32_t lastMsgTime = 0;
uint32_t currentTime = 0;
uint32_t lastLoopTime = 0;
int badPS3Data = 0;

boolean isPS3NavigatonInitialized = false;
boolean isSecondaryPS3NavigatonInitialized = false;
boolean isDriveStickEnabled = true;
boolean isDomeStickEnabled = true;

#pragma endregion

// =======================================================================================
// ///////////////////////// PS3 Controller Functions ////////////////////////////////////
// =======================================================================================
#pragma region ControllerFunctions

boolean readUSB() {
  // The more devices we have connected to the USB or BlueTooth, the more often Usb.Task
  // need to be called to eliminate latency.
  Usb.Task();
  if (PS3Nav->PS3NavigationConnected)
    Usb.Task();
  if (PS3Nav2->PS3NavigationConnected)
    Usb.Task();
  if (criticalFaultDetect(PS3Nav, 1)) {
     Serial.println("criticalFaultDetect in left PS3Nav");
    flushAndroidTerminal();
    return false;
  }
  if (criticalFaultDetect(PS3Nav2, 2)) {
    Serial.println("criticalFaultDetect in right PS3Nav");
    flushAndroidTerminal();
    return false;
  }
  return true;
}

void onInitPS3Nav() {
  Serial.println("in onInitPS3Nav()");
  String btAddress = getLastConnectedBtMAC();
  PS3Nav->setLedOn(LED1);
  isPS3NavigatonInitialized = true;
  badPS3Data = 0;
  #ifdef SHADOW_DEBUG
    output += "\r\nBT Address of Last connected Device when Primary PS3 Connected: ";
    output += btAddress;
    if (btAddress == PS3MoveNavigatonPrimaryMAC) {
      output += "\r\nWe have our primary controller connected.\r\n";
    } else {
      output += "\r\nWe have a controller connected, but it is not designated as \"primary\".\r\n";
    }
  #endif
}

void onInitPS3Nav2() {
  Serial.println("in onInitPS3Nav2()");
  String btAddress = getLastConnectedBtMAC();
  PS3Nav2->setLedOn(LED1);
  isSecondaryPS3NavigatonInitialized = true;
  badPS3Data = 0;
  if (btAddress == PS3MoveNavigatonPrimaryMAC)
    swapPS3NavControllers();
  #ifdef SHADOW_DEBUG
    output += "\r\nBT Address of Last connected Device when Secondary PS3 Connected: ";
    output += btAddress;
    if (btAddress == PS3MoveNavigatonPrimaryMAC) {
      output += "\r\nWe have our primary controller connecting out of order.  Swapping locations\r\n";
    } else {
      output += "\r\nWe have a secondary controller connected.\r\n";
    }
  #endif
}

String getLastConnectedBtMAC() {
  String btAddress = "";
  for (int8_t i = 5; i >= 0; i--) {
    if (btAddress.length() > 0) {
      btAddress += (":");
    }
    if (Btd.disc_bdaddr[i] < 0x10) {
      btAddress += "0";
    }
    btAddress += String(Btd.disc_bdaddr[i], HEX);
  }
  btAddress.toUpperCase();
  return btAddress;
}

void swapPS3NavControllers() {
  PS3BT* temp = PS3Nav;
  PS3Nav = PS3Nav2;
  PS3Nav2 = temp;

  boolean tempStatus = isPS3NavigatonInitialized;
  isPS3NavigatonInitialized = isSecondaryPS3NavigatonInitialized;
  isSecondaryPS3NavigatonInitialized = tempStatus;

  PS3Nav->attachOnInit(onInitPS3Nav);
  PS3Nav2->attachOnInit(onInitPS3Nav2);
}

boolean criticalFaultDetect(PS3BT* myPS3, int controllerNumber) {
  switch(controllerNumber) {
    case 1:
      if (PS3Nav->PS3NavigationConnected || PS3Nav->PS3Connected) {
        lastMsgTime = PS3Nav->getLastMessageTime();
        currentTime = millis();
        if (currentTime >= lastMsgTime) {
          msgLagTime = currentTime - lastMsgTime;
        } else {
          Serial.println("in criticalFaultDetect()");
          #ifdef SHADOW_DEBUG
            output += "Waiting for PS3Nav Controller Data\r\n";
          #endif
          badPS3Data++;
          msgLagTime = 0;
        }

        if (msgLagTime > 100 && !isFootMotorStopped) {
          #ifdef SHADOW_DEBUG
            output += "It has been 100ms since we heard from the PS3 Controller\r\n";
            output += "Shut downing motors, and watching for a new PS3 message\r\n";
          #endif
          stopFeet();
          SyR->stop();
          isFootMotorStopped = true;
          return true;
        }
        if (msgLagTime > 30000) {
          #ifdef SHADOW_DEBUG
            output += "It has been 30s since we heard from the PS3 Controller\r\n";
            output += "msgLagTime:";
            output += msgLagTime;
            output += "  lastMsgTime:";
            output += lastMsgTime;
            output += "  millis:";
            output += millis();
            output += "\r\nDisconnecting the controller.\r\n";
          #endif
          PS3Nav->disconnect();
        }

        //Check PS3 Signal Data
        if(!PS3Nav->getStatus(Plugged) && !PS3Nav->getStatus(Unplugged)) {
          // We don't have good data from the controller. Wait 10ms, Update USB, and try again
          delay(10);
          Usb.Task();
          if(!PS3Nav->getStatus(Plugged) && !PS3Nav->getStatus(Unplugged)) {
            badPS3Data++;
            #ifdef SHADOW_DEBUG
              output += "\r\nInvalid data from PS3 Controller.";
            #endif
            return true;
          }
        } else if (badPS3Data > 0) {
          //output += "\r\nPS3 Controller  - Recovered from noisy connection after: ";
          //output += badPS3Data;
          badPS3Data = 0;
        }
        if (badPS3Data > 10) {
          #ifdef SHADOW_DEBUG
            output += "Too much bad data coming from the PS3 Controller\r\n";
            output += "Disconnecting the controller.\r\n";
          #endif
          PS3Nav->disconnect();
        }
      } else if (!isFootMotorStopped) {
        #ifdef SHADOW_DEBUG
          output += "No Connected Controllers were found\r\n";
          output += "Shutting down motors, and watching for a new PS3 message\r\n";
        #endif
        stopFeet();
        SyR->stop();
        isFootMotorStopped = true;
        return true;
      }
      return false;
      break;
    case 2:
      if (PS3Nav2->PS3NavigationConnected || PS3Nav2->PS3Connected) {
        lastMsgTime = PS3Nav2->getLastMessageTime();
        currentTime = millis();

        if (currentTime >= lastMsgTime) {
          msgLagTime = currentTime - lastMsgTime;
        } else {
          #ifdef SHADOW_DEBUG
            output += "Waiting for PS3Nav Secondary Controller Data\r\n";
          #endif
          badPS3Data++;
          msgLagTime = 0;
        }
        if (msgLagTime > 10000) {
          #ifdef SHADOW_DEBUG
            output += "It has been 10s since we heard from the PS3 secondary Controller\r\n";
            output += "msgLagTime:";
            output += msgLagTime;
            output += " lastMsgTime:";
            output += lastMsgTime;
            output += " millis:";
            output += millis();
            output += "\r\nDisconnecting the secondary controller.\r\n";
          #endif
          SyR->stop();
          PS3Nav2->disconnect();
          return true;
        }

        //Check PS3 Signal Data
        if(!PS3Nav2->getStatus(Plugged) && !PS3Nav2->getStatus(Unplugged)) {
          // We don't have good data from the controller.
          //Wait 15ms, Update USB, and try again
          delay(15);
          Usb.Task();
          if(!PS3Nav2->getStatus(Plugged) && !PS3Nav2->getStatus(Unplugged)) {
            badPS3Data++;
            #ifdef SHADOW_DEBUG
              output += "\r\nInvalid data from PS3 Secondary Controller.";
            #endif
            return true;
          }
        } else if (badPS3Data > 0) {
          badPS3Data = 0;
        }

        if (badPS3Data > 10){
          #ifdef SHADOW_DEBUG
            output += "Too much bad data coming from the PS3 Secondary Controller\r\n";
            output += "Disconnecting the controller.\r\n";
          #endif
          SyR->stop();
          PS3Nav2->disconnect();
          return true;
        }
      }
      return false;
      break;
  }
}

#pragma endregion

// =======================================================================================
// ///////////////////////// Settings Functions //////////////////////////////////////////
// =======================================================================================
#pragma region SettingsFunctions

void ps3ToggleSettings(PS3BT* myPS3, int controllerNumber) {
  if (myPS3->getButtonPress(PS) && myPS3->getButtonClick(L3)) {
    //Quick Shutdown of PS3 Controller
    output += "\r\nDisconnecting the controller.\r\n";
    myPS3->disconnect();
  }

  switch (controllerNumber) {
    case 1:
      // enable / disable Drive stick & play sound
      if (myPS3->getButtonPress(PS) && myPS3->getButtonClick(CROSS)) {
        #ifdef SHADOW_DEBUG
          output += "Disabling the Drive Stick\r\n";
        #endif
        isDriveStickEnabled = false;
      }
      if (myPS3->getButtonPress(PS) && myPS3->getButtonClick(CIRCLE)) {
        #ifdef SHADOW_DEBUG
          output += "Enabling the Drive Stick\r\n";
        #endif
        isDriveStickEnabled = true;
      }
      if (myPS3->getButtonPress(PS) && myPS3->getButtonClick(UP)) {
        #ifdef SHADOW_DEBUG
          output += "Volume up\r\n";
        #endif
        processSoundCommand(VOL_UP);
      }
      if (myPS3->getButtonPress(PS) && myPS3->getButtonClick(DOWN)) {
        #ifdef SHADOW_DEBUG
          output += "Volume down\r\n";
        #endif
        processSoundCommand(VOL_DOWN);
      }
      if (myPS3->getButtonPress(PS) && myPS3->getButtonClick(RIGHT)) {
        #ifdef SHADOW_DEBUG
          output += "Sound on\r\n";
        #endif
        processSoundCommand(SOUND_ON);
      }
      if (myPS3->getButtonPress(PS) && myPS3->getButtonClick(LEFT)) {
        #ifdef SHADOW_DEBUG
          output += "Sound off\r\n";
        #endif
        processSoundCommand(SOUND_OFF);
      }
      break;
    case 2:
      if (myPS3->getButtonPress(PS) && myPS3->getButtonClick(CROSS)) {
        #ifdef SHADOW_DEBUG
          output += "Disabling the Dome Stick\r\n";
        #endif
        isDomeStickEnabled = false;
      }
      if (myPS3->getButtonPress(PS) && myPS3->getButtonClick(CIRCLE)) {
        #ifdef SHADOW_DEBUG
          output += "Enabling the Dome Stick\r\n";
        #endif
        isDomeStickEnabled = true;
      }
      if (myPS3->getButtonPress(PS) && myPS3->getButtonClick(UP)) {
        #ifdef SHADOW_DEBUG
          output += "Toggle Holo lights on/off\r\n";
        #endif
        sendSerialDataToDome(TOGGLEHOLOS);
      }
      if (myPS3->getButtonPress(PS) && myPS3->getButtonClick(DOWN)) {
        #ifdef SHADOW_DEBUG
          output += "Toggle Dome automation on/off\r\n";
        #endif
        if (isAutomateDomeOn) {
          isAutomateDomeOn = false;
        } else {
          isAutomateDomeOn = true;
        }
      }
      if (myPS3->getButtonPress(PS) && myPS3->getButtonClick(RIGHT)) {
        #ifdef SHADOW_DEBUG
          output += "Toggle Holo auto movement on/off\r\n";
        #endif
        sendSerialDataToDome(TOGGLEHOLOAUTOMATION);
      }
      if (myPS3->getButtonPress(PS) && myPS3->getButtonClick(LEFT)) {
        #ifdef SHADOW_DEBUG
          output += "Toggle Magic Panel on/off\r\n";
        #endif
        sendSerialDataToDome(TOGGLEMAGICPANEL);
      }
    break;
  }
}

void toggleSettings() {
   if (PS3Nav->PS3NavigationConnected) {
    ps3ToggleSettings(PS3Nav, 1);
   }
   if (PS3Nav2->PS3NavigationConnected) {
    ps3ToggleSettings(PS3Nav2, 2);
   }
}

#pragma endregion