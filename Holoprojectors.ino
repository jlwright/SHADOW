#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

int holoLightFrontStatus = 0;
int holoLightBackStatus = 0;
int holoLightTopStatus = 0;
uint32_t holoFrontRandomTime = 0;
uint32_t holoBackRandomTime = 0;
uint32_t holoTopRandomTime = 0;
Adafruit_PWMServoDriver domePWM = Adafruit_PWMServoDriver();

const int HOLO_FRONT = 1;
const int HOLO_BACK = 2;
const int HOLO_TOP = 3;
const int HOLO_DELAY = 20000;
const int PWM_OFF = 4095;

const int HOLO_FRONT_RED_PWM_PIN = 0;
const int HOLO_FRONT_GREEN_PWM_PIN = 1;
const int HOLO_FRONT_BLUE_PWM_PIN = 2;
const int HOLO_FRONT_X_PWM_PIN = 3;
const int HOLO_FRONT_Y_PWM_PIN = 4;
const int HOLO_BACK_RED_PWM_PIN = 5;
const int HOLO_BACK_GREEN_PWM_PIN = 6;
const int HOLO_BACK_BLUE_PWM_PIN = 7;
const int HOLO_BACK_X_PWM_PIN = 8;
const int HOLO_BACK_Y_PWM_PIN = 9;
const int HOLO_TOP_X_PWM_PIN = 10;
const int HOLO_TOP_Y_PWM_PIN = 11;
const int HOLO_TOP_RED_PWM_PIN = 12;
const int HOLO_TOP_GREEN_PWM_PIN = 13;
const int HOLO_TOP_BLUE_PWM_PIN = 14;

const int HOLO_SERVO_CTR = 300;
const int HOLO_FRONT_X_SERVO_MIN = 265;
const int HOLO_FRONT_X_SERVO_MAX = 315;
const int HOLO_FRONT_Y_SERVO_MIN = 250;
const int HOLO_FRONT_Y_SERVO_MAX = 330;
const int HOLO_BACK_X_SERVO_MIN = 275;
const int HOLO_BACK_X_SERVO_MAX = 325;
const int HOLO_BACK_Y_SERVO_MIN = 250;
const int HOLO_BACK_Y_SERVO_MAX = 350;
const int HOLO_TOP_X_SERVO_MIN = 275;
const int HOLO_TOP_X_SERVO_MAX = 325;
const int HOLO_TOP_Y_SERVO_MIN = 250;
const int HOLO_TOP_Y_SERVO_MAX = 350;
const int HOLO_LED_OFF = 0;
const int HOLO_LED_ON = 1;
const int HOLO_LED_FLICKER = 2;

boolean adafruitPs3Holoprojector(PS3BT *myPS3 = PS3Nav, int controllerNumber = 1) {
  ////turn hp light on & off
  if (!(myPS3->getButtonPress(PS)) && myPS3->getButtonClick(L3)) {
    if (holoLightFrontStatus != HOLO_LED_OFF) {
      #ifdef SHADOW_DEBUG
        output += "Turning Off Holo Light\r\n";
      #endif
        holoLightFrontStatus = HOLO_LED_OFF;
        holoLightOff(HOLO_FRONT_RED_PWM_PIN, HOLO_FRONT_GREEN_PWM_PIN, HOLO_FRONT_BLUE_PWM_PIN);
    } else {
      #ifdef SHADOW_DEBUG
        output += "Turning On Holo Light\r\n";
      #endif
        holoLightFrontStatus = HOLO_LED_ON;
        holoLightOn(HOLO_FRONT_RED_PWM_PIN, HOLO_FRONT_GREEN_PWM_PIN, HOLO_FRONT_BLUE_PWM_PIN);
    }
    return true;
  }

  /////hp movement
  if (myPS3->getButtonPress(PS)) {
    if (myPS3->getButtonPress(UP)) {
      #ifdef SHADOW_DEBUG
        output += "Move Holo Up\r\n";
      #endif
      moveHoloServo(HOLO_FRONT_Y_PWM_PIN, HOLO_FRONT_Y_SERVO_MAX);
    }
    if (myPS3->getButtonPress(DOWN)) {
      #ifdef SHADOW_DEBUG
        output += "Move Holo Down\r\n";
      #endif
      moveHoloServo(HOLO_FRONT_Y_PWM_PIN, HOLO_FRONT_Y_SERVO_MIN);
    }
    if (myPS3->getButtonPress(LEFT)) {
      #ifdef SHADOW_DEBUG
        output += "Move Holo Left\r\n";
      #endif
      moveHoloServo(HOLO_FRONT_X_PWM_PIN, HOLO_FRONT_X_SERVO_MAX);
    }
    if (myPS3->getButtonPress(RIGHT)) {
      #ifdef SHADOW_DEBUG
        output += "Move Holo Right\r\n";
      #endif
      moveHoloServo(HOLO_FRONT_X_PWM_PIN, HOLO_FRONT_X_SERVO_MIN);
    }
    if (!(myPS3->getButtonPress(UP) || myPS3->getButtonPress(DOWN))) {
      moveHoloServo(HOLO_FRONT_Y_PWM_PIN, HOLO_SERVO_CTR);
    }
    if (!(myPS3->getButtonPress(RIGHT) || myPS3->getButtonPress(LEFT))) {
      moveHoloServo(HOLO_FRONT_X_PWM_PIN, HOLO_SERVO_CTR);
    }
    return true;
  }
  if (myPS3->getButtonPress(L1) && controllerNumber == 2) {
    // TODO:  Analog stick - can we granually control holo?
    if (myPS3->getAnalogHat(LeftHatY) < 50) {
      output += "Move Holo Up\r\n";
      moveHoloServo(HOLO_FRONT_Y_PWM_PIN, HOLO_FRONT_Y_SERVO_MAX);
    }
    if (myPS3->getAnalogHat(LeftHatY) > 200) {
      output += "Move Holo Down\r\n";
      moveHoloServo(HOLO_FRONT_Y_PWM_PIN, HOLO_FRONT_Y_SERVO_MIN);
    }
    if (myPS3->getAnalogHat(LeftHatX) < 50) {
      output += "Move Holo Left\r\n";
      moveHoloServo(HOLO_FRONT_X_PWM_PIN, HOLO_FRONT_X_SERVO_MAX);
    }
    if (myPS3->getAnalogHat(LeftHatX) > 200) {
      output += "Move Holo Right\r\n";
      moveHoloServo(HOLO_FRONT_X_PWM_PIN, HOLO_FRONT_X_SERVO_MIN);
    }
    if (!(myPS3->getAnalogHat(LeftHatY) < 50 || myPS3->getAnalogHat(LeftHatY) > 200)) {
      // output += "Move Holo V-Center\r\n";
      moveHoloServo(HOLO_FRONT_Y_PWM_PIN, HOLO_SERVO_CTR);
    }
    if (!(myPS3->getAnalogHat(LeftHatX) < 50 || myPS3->getAnalogHat(LeftHatX) > 200)) {
      // output += "Move Holo H-Center\r\n";
      moveHoloServo(HOLO_FRONT_X_PWM_PIN, HOLO_SERVO_CTR);
    }
    return true;
  }
  return false;
}

#if defined(DOME_SERIAL_TEECES) || defined(DOME_I2C_TEECES)
boolean teecesPs3Holoprojector(PS3BT *myPS3 = PS3Nav, int controllerNumber = 1) {
  ////turn hp light on & off
  if (!(myPS3->getButtonPress(PS)) && myPS3->getButtonClick(L3)) {
    if (domeData.hpl == 1) {
      #ifdef SHADOW_DEBUG
        output += "Turning Off Holo Light\r\n";
      #endif
      domeData.hpl = 0; // if hp light is on, turn it off
      domeData.dsp = 100;
      ET.sendData();
    } else {
      #ifdef SHADOW_DEBUG
        output += "Turning On Holo Light\r\n";
      #endif
      domeData.hpl = 1; // turn hp light on
      domeData.dsp = 100;
      ET.sendData();
    }
    return true;
  }

  /////hp movement
  if (myPS3->getButtonPress(PS)) {
    if (myPS3->getButtonPress(UP)) {
      #ifdef SHADOW_DEBUG
        output += "Move Holo Up\r\n";
      #endif
      domeData.hpy = 150;
      domeData.dsp = 100;
      ET.sendData();
    }
    if (myPS3->getButtonPress(DOWN)) {
      #ifdef SHADOW_DEBUG
        output += "Move Holo Down\r\n";
      #endif
      domeData.hpy = 30;
      domeData.dsp = 100;
      ET.sendData();
    }
    if (myPS3->getButtonPress(LEFT)) {
      #ifdef SHADOW_DEBUG
        output += "Move Holo Left\r\n";
      #endif
      domeData.hpx = 30;
      domeData.dsp = 100;
      ET.sendData();
    }
    if (myPS3->getButtonPress(RIGHT)) {
      #ifdef SHADOW_DEBUG
        output += "Move Holo Right\r\n";
      #endif
      domeData.hpx = 150;
      domeData.dsp = 100;
      ET.sendData();
    }
    if (!(myPS3->getButtonPress(UP) || myPS3->getButtonPress(DOWN))) {
      domeData.hpy = 0;
      domeData.dsp = 100;
      ET.sendData();
    }
    if (!(myPS3->getButtonPress(RIGHT) || myPS3->getButtonPress(LEFT))) {
      domeData.hpx = 0;
      domeData.dsp = 100;
      ET.sendData();
    }
    return true;
  }
  if (myPS3->getButtonPress(L1) && controllerNumber == 2) {
    // TODO:  Analog stick - can we granually control holo?
    if (myPS3->getAnalogHat(LeftHatY) < 50) {
      output += "Move Holo Up\r\n";
      domeData.hpy = 30;
      domeData.dsp = 100;
      ET.sendData();
    }
    if (myPS3->getAnalogHat(LeftHatY) > 200) {
      output += "Move Holo Down\r\n";
      domeData.hpy = 150;
      domeData.dsp = 100;
      ET.sendData();
    }
    if (myPS3->getAnalogHat(LeftHatX) < 50) {
      output += "Move Holo Left\r\n";
      domeData.hpx = 30;
      domeData.dsp = 100;
      ET.sendData();
    }
    if (myPS3->getAnalogHat(LeftHatX) > 200) {
      output += "Move Holo Right\r\n";
      domeData.hpx = 150;
      domeData.dsp = 100;
      ET.sendData();
    }
    if (!(myPS3->getAnalogHat(LeftHatY) < 50 || myPS3->getAnalogHat(LeftHatY) > 200)) {
      // output += "Move Holo V-Center\r\n";
      domeData.hpy = 0;
      domeData.dsp = 100;
      ET.sendData();
    }
    if (!(myPS3->getAnalogHat(LeftHatX) < 50 || myPS3->getAnalogHat(LeftHatX) > 200)) {
      // output += "Move Holo H-Center\r\n";
      domeData.hpx = 0;
      domeData.dsp = 100;
      ET.sendData();
    }
    return true;
  }
  return false;
}
#endif

boolean ps3Holoprojector(PS3BT *myPS3 = PS3Nav, int controllerNumber = 1) {
  #ifdef DOME_I2C_ADAFRUIT
    return adafruitPs3Holoprojector(myPS3, controllerNumber);
  #endif
  #if defined(DOME_SERIAL_TEECES) || defined(DOME_I2C_TEECES)
    return teecesPs3Holoprojector(myPS3, controllerNumber);
  #endif
  return false;
}

void moveHoloServo(int pwmPIN, int pulse) {
  domePWM.setPWM(pwmPIN, 0, pulse);
}

void holoLightFlicker(int pwmPINred, int pwmPINgreen, int pwmPINblue) {
  int flicker = random(4096);
  domePWM.setPWM(pwmPINred, 0, flicker * 0.75);
  domePWM.setPWM(pwmPINgreen, 0, flicker * 0.75);
  domePWM.setPWM(pwmPINblue, 0, random(4096));
}

void holoLightOff(int pwmPINred, int pwmPINgreen, int pwmPINblue) {
  domePWM.setPWM(pwmPINred, 0, PWM_OFF);
  domePWM.setPWM(pwmPINgreen, 0, PWM_OFF);
  domePWM.setPWM(pwmPINblue, 0, PWM_OFF);
}

void holoLightOn(int pwmPINred, int pwmPINgreen, int pwmPINblue) {
  domePWM.setPWM(pwmPINred, 0, 4094);
  domePWM.setPWM(pwmPINgreen, 0, 4094);
  domePWM.setPWM(pwmPINblue, 0, 4094);
}

void randomHoloMovement(int holoprojector) {
  currentMillis = millis();

  switch (holoprojector) {
  case HOLO_FRONT:
    if (currentMillis > holoFrontRandomTime) {
      holoFrontRandomTime = currentMillis + random(HOLO_DELAY);
      // TODO:  Determine range of Holoprojector X/Y better
      // hpY=random(80,120);
      // hpX=random(80,120);
      moveHoloServo(HOLO_FRONT_X_PWM_PIN, random(HOLO_FRONT_X_SERVO_MIN, HOLO_FRONT_X_SERVO_MAX));
      moveHoloServo(HOLO_FRONT_Y_PWM_PIN, random(HOLO_FRONT_Y_SERVO_MIN, HOLO_FRONT_Y_SERVO_MAX));
      int ledState = random(1, 10);
      switch (ledState) {
        case 0:
        case 1:
        case 2:
        case 3:
          holoLightFrontStatus = HOLO_LED_OFF;
          holoLightOff(HOLO_FRONT_RED_PWM_PIN, HOLO_FRONT_GREEN_PWM_PIN, HOLO_FRONT_BLUE_PWM_PIN);
          break;
        case 4:
        case 5:
        case 6:
        case 7:
          holoLightFrontStatus = HOLO_LED_ON;
          holoLightOn(HOLO_FRONT_RED_PWM_PIN, HOLO_FRONT_GREEN_PWM_PIN, HOLO_FRONT_BLUE_PWM_PIN);
          break;
        default:
          holoLightFrontStatus = HOLO_LED_FLICKER;
          break;
      }
    }
    if (holoLightFrontStatus == HOLO_LED_FLICKER) {
      holoLightFlicker(HOLO_FRONT_RED_PWM_PIN, HOLO_FRONT_GREEN_PWM_PIN, HOLO_FRONT_BLUE_PWM_PIN);
    }
    break;
  case HOLO_BACK:
    if (currentMillis > holoBackRandomTime) {
      holoBackRandomTime = currentMillis + random(HOLO_DELAY * 1.5);
      // TODO:  Determine range of Holoprojector X/Y better
      // hpY=random(80,120);
      // hpX=random(80,120);
      moveHoloServo(HOLO_BACK_X_PWM_PIN, random(HOLO_BACK_X_SERVO_MIN, HOLO_BACK_X_SERVO_MAX));
      moveHoloServo(HOLO_BACK_Y_PWM_PIN, random(HOLO_BACK_Y_SERVO_MIN, HOLO_BACK_Y_SERVO_MAX));
      int ledState = random(1, 10);
      switch (ledState) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
          holoLightBackStatus = HOLO_LED_OFF;
          holoLightOff(HOLO_BACK_RED_PWM_PIN, HOLO_BACK_GREEN_PWM_PIN, HOLO_BACK_BLUE_PWM_PIN);
          break;
        case 5:
        case 6:
        case 7:
        case 8:
          holoLightBackStatus = HOLO_LED_ON;
          holoLightOn(HOLO_BACK_RED_PWM_PIN, HOLO_BACK_GREEN_PWM_PIN, HOLO_BACK_BLUE_PWM_PIN);
          break;
        default:
          holoLightBackStatus = HOLO_LED_FLICKER;
          break;
      }
    }
    if (holoLightBackStatus == HOLO_LED_FLICKER) {
      holoLightFlicker(HOLO_BACK_RED_PWM_PIN, HOLO_BACK_GREEN_PWM_PIN, HOLO_BACK_BLUE_PWM_PIN);
    }
    break;
  case HOLO_TOP:
    if (currentMillis > holoTopRandomTime) {
      holoTopRandomTime = currentMillis + random(HOLO_DELAY * 1.5);
      // TODO:  Determine range of Holoprojector X/Y better
      // hpY=random(80,120);
      // hpX=random(80,120);
      moveHoloServo(HOLO_TOP_X_PWM_PIN, random(HOLO_TOP_X_SERVO_MIN, HOLO_TOP_X_SERVO_MAX));
      moveHoloServo(HOLO_TOP_Y_PWM_PIN, random(HOLO_TOP_Y_SERVO_MIN, HOLO_TOP_Y_SERVO_MAX));
      int ledState = random(1, 10);
      switch (ledState) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
          holoLightTopStatus = HOLO_LED_OFF;
          holoLightOff(HOLO_TOP_RED_PWM_PIN, HOLO_TOP_GREEN_PWM_PIN, HOLO_TOP_BLUE_PWM_PIN);
          break;
        case 6:
        case 7:
        case 8:
          holoLightTopStatus = HOLO_LED_ON;
          holoLightOn(HOLO_TOP_RED_PWM_PIN, HOLO_TOP_GREEN_PWM_PIN, HOLO_TOP_BLUE_PWM_PIN);
          break;
        default:
          holoLightTopStatus = HOLO_LED_FLICKER;
          break;
      }
    }
    if (holoLightTopStatus == HOLO_LED_FLICKER) {
      holoLightFlicker(HOLO_TOP_RED_PWM_PIN, HOLO_TOP_GREEN_PWM_PIN, HOLO_TOP_BLUE_PWM_PIN);
    }
    break;
  }
}

void holoprojector() {
  boolean isFrontHoloActivelyControlled = false;
  if (PS3Nav->PS3NavigationConnected) {
    if (ps3Holoprojector(PS3Nav, 1)) {
      isFrontHoloActivelyControlled = true;
    }
  }
  if (PS3Nav2->PS3NavigationConnected) {
    if (ps3Holoprojector(PS3Nav2, 2)) {
      isFrontHoloActivelyControlled = true;
    }
  }
  if (!isFrontHoloActivelyControlled) {
    randomHoloMovement(HOLO_FRONT);
  }
  randomHoloMovement(HOLO_BACK);
  randomHoloMovement(HOLO_TOP);
}