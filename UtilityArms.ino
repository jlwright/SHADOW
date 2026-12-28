// =======================================================================================
// ///////////////////////// Utility Arm Variables ///////////////////////////////////////
// =======================================================================================
bool isUtilArmTopOpen = false;
bool isUtilArmBottomOpen = false;
int utilArmTopPos = 0;    // current top arm position
int utilArmBottomPos = 0; // current bottom arm position

// =======================================================================================
// ///////////////////////// Utility Arm Functions ///////////////////////////////////////
// =======================================================================================
#pragma region UtilityArmFunctions

//TODO: review these for future use
void ps3utilityArms(PS3BT* myPS3, int controllerNumber) {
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
    //   if (!(myPS3->getButtonPress(L1)||myPS3->getButtonPress(L2)||myPS3->getButtonPress(PS))) {
    //     if(myPS3->getButtonClick(CROSS)) {
    //       #ifdef SHADOW_DEBUG
    //         output += "Opening/Closing top utility arm\r\n";
    //       #endif
    //       waveUtilArm(UTIL_ARM_TOP);
    //     }
    //     if(myPS3->getButtonClick(CIRCLE)) {
    //       #ifdef SHADOW_DEBUG
    //         output += "Opening/Closing bottom utility arm\r\n";
    //       #endif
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
}

void closeUtilArm(int arm) {
  moveUtilArm(arm, utilArmClosedPos);
}

void waveUtilArm(int arm) {
  switch (arm) {
    case UTIL_ARM_TOP:
      if(isUtilArmTopOpen == false) {
        moveUtilArm(UTIL_ARM_TOP, utilArmOpenPos);
      } else {
        moveUtilArm(UTIL_ARM_TOP, utilArmClosedPos);
      }
      break;
    case UTIL_ARM_BOTTOM:
      if(isUtilArmBottomOpen == false) {
        moveUtilArm(UTIL_ARM_BOTTOM, utilArmOpenPos);
      } else {
        moveUtilArm(UTIL_ARM_BOTTOM, utilArmClosedPos);
      }
      break;
  }
}

void moveUtilArm(int arm, int position) {
  switch (arm) {
    case UTIL_ARM_TOP:
      UtilArmTopServo.write(position);
      if ( position == utilArmClosedPos) {
        isUtilArmTopOpen = false;
      } else {
        isUtilArmTopOpen = true;
      }
      break;
    case UTIL_ARM_BOTTOM:
      UtilArmBottomServo.write(position);
      if ( position == utilArmClosedPos) {
        isUtilArmBottomOpen = false;
      } else {
        isUtilArmBottomOpen = true;
      }
      break;
  }
}

#pragma endregion
