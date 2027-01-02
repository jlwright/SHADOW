// =======================================================================================
// ///////////////////////// Utility Arm Variables ///////////////////////////////////////
// =======================================================================================
#pragma region UtilityArmVariables

int utilArmClosedPos = 0;
int utilArmOpenPos = 140;
boolean isUtilArmTopOpen = false;
boolean isUtilArmBottomOpen = false;

Servo UtilArmTopServo;
Servo UtilArmBottomServo;

#pragma endregion

// =======================================================================================
// ///////////////////////// Utility Arm Functions ///////////////////////////////////////
// =======================================================================================
#pragma region UtilityArmFunctions

void ps3utilityArms(PS3BT* myPS3 = PS3Nav, int controllerNumber = 1) {
  switch (controllerNumber) {
    case 1:
      if(myPS3->getButtonPress(L1) && myPS3->getButtonClick(CROSS) && !(myPS3->getButtonClick(L2))) {
        #ifdef SHADOW_DEBUG
          output += "Waving top utility arm\r\n";
        #endif
        waveUtilArm(UTIL_ARM_TOP);
      } else if(myPS3->getButtonPress(L1) && myPS3->getButtonClick(CIRCLE) && !(myPS3->getButtonClick(L2))) {
        #ifdef SHADOW_DEBUG
          output += "Waving bottom utility arm\r\n";
        #endif
        waveUtilArm(UTIL_ARM_BOTTOM);
      } else if(myPS3->getButtonClick(CROSS) && !(myPS3->getButtonClick(L2))) {
        #ifdef SHADOW_DEBUG
          output += "Opening utility arms\r\n";
        #endif
        moveUtilArm(UTIL_ARM_TOP, utilArmOpenPos);
        moveUtilArm(UTIL_ARM_BOTTOM, utilArmOpenPos);
      } else if(myPS3->getButtonClick(CIRCLE) && !(myPS3->getButtonClick(L2))) {
        #ifdef SHADOW_DEBUG
          output += "Closing utility arms\r\n";
        #endif
        closeUtilArm(UTIL_ARM_TOP);
        closeUtilArm(UTIL_ARM_BOTTOM);
      }
      break;
    // case 2:
    //   if (!(myPS3->getButtonPress(L1) || myPS3->getButtonPress(L2) || myPS3->getButtonPress(PS))) {
    //     if(myPS3->getButtonClick(CROSS)) {
    //       #ifdef SHADOW_DEBUG
    //         output += "Opening/Closing top utility arm\r\n";
    //       #endif
    //        
    //       waveUtilArm(UTIL_ARM_TOP);
    //     }
    //     if(myPS3->getButtonClick(CIRCLE)) {
    //       #ifdef SHADOW_DEBUG
    //         output += "Opening/Closing bottom utility arm\r\n";
    //       #endif
    //      
    //       waveUtilArm(UTIL_ARM_BOTTOM);
    //     }
    //   }
    //   break;
  }
}

void utilityArms() {
  if (PS3Nav->PS3NavigationConnected) {
    ps3utilityArms(PS3Nav,1);
  }
  // if (PS3Nav2->PS3NavigationConnected) {
  //   ps3utilityArms(PS3Nav2,2);
  // }
}

void openUtilArm(int arm, int position = utilArmOpenPos) {
  moveUtilArm(arm, position);
}

void closeUtilArm(int arm) {
  moveUtilArm(arm, utilArmClosedPos);
}

void waveUtilArm(int arm) {
  switch (arm) {
    case UTIL_ARM_TOP:
      if(isUtilArmTopOpen == false) {
        openUtilArm(UTIL_ARM_TOP);
      } else {
        closeUtilArm(UTIL_ARM_TOP);
      }
      break;
    case UTIL_ARM_BOTTOM:  
      if(isUtilArmBottomOpen == false) {
        openUtilArm(UTIL_ARM_BOTTOM);
      } else {
        closeUtilArm(UTIL_ARM_BOTTOM);
      }
      break;
  }
}

void moveUtilArm(int arm, int position) {
  switch (arm) {
    case UTIL_ARM_TOP:
      UtilArmTopServo.write(position);
      if (position == utilArmClosedPos) {
        isUtilArmTopOpen = false;
      } else {
        isUtilArmTopOpen = true;
      }
      break;
    case UTIL_ARM_BOTTOM:  
      UtilArmBottomServo.write(position);
      if (position == utilArmClosedPos) {
        isUtilArmBottomOpen = false;
      } else {
        isUtilArmBottomOpen = true;
      }
      break;
  }
}

#pragma endregion