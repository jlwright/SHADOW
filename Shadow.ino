// ╔═════════════════════════════════════════════════════════════════════════════════════╗
// ║         _______. __    __       ___       _______    ______   ____    __    ____    ║
// ║        /       ||  |  |  |     /   \     |       \  /  __  \  \   \  /  \  /   /    ║
// ║       |   (----`|  |__|  |    /  ^  \    |  .--.  ||  |  |  |  \   \/    \/   /     ║
// ║        \   \    |   __   |   /  /_\  \   |  |  |  ||  |  |  |   \            /      ║
// ║    .----)   |   |  |  |  |  /  _____  \  |  '--'  ||  `--'  |    \    /\    /       ║
// ║    |_______/    |__|  |__| /__/     \__\ |_______/  \______/      \__/  \__/        ║
// ║                                                                                     ║
// ║                     Small Handheld Arduino Droid Operating Wand                     ║
// ╚═════════════════════════════════════════════════════════════════════════════════════╝

// =======================================================================================
// ///////////////////////// Libraries ///////////////////////////////////////////////////
// =======================================================================================
#pragma region Libraries

#define ARDUINO 101 // setting ARDUINO to get rid of WProgram.h errors
#include <Arduino.h>
#include "ShadowShared.h"
#include <PS3BT.h>
#include <SPP.h>
#include <usbhub.h>
#include <SoftwareSerial.h>
#include <HardwareSerial.h>
#include <USBAPI.h>
#include <Sabertooth.h>
#include <SyRenSimplified.h>
#include <CytronMotorDriver.h>
#include <Servo.h>
#include <Wire.h>
#include <Adafruit_NeoPixel.h>
#include <Adafruit_PWMServoDriver.h>
// #include <DomeCommandEnums.h>
//#include <Servos.h>  //Attempted to use the "SlowServo library from BHD.... had issues

// Satisfy IDE, which only needs to see the include statment in the ino.
#ifdef dobogusinclude
  #include <spi4teensy3.h>
#endif

#pragma endregion

// =======================================================================================
// ///////////////////////// User Settings ///////////////////////////////////////////////
// =======================================================================================
// Make adjustments to these settings to customize droid behavior.
#pragma region UserSettings

#define SHADOW_DEBUG       // uncomment this for console DEBUG output
#define SHADOW_VERBOSE     // uncomment this for console VERBOSE output
// #define BLUETOOTH_SERIAL     // uncomment this for console output via bluetooth.
// #define TEST_CONTROLLER   // Support coming soon

// ------------------------- Drive Settings ----------------------------------------------
const byte steeringFactor = 100; // Used for steering system speed, higher is faster
const int drivespeed1 = 15;      // Default foot-drive speed as a percentage, 0-100
const int drivespeed2 = 25;      // Boosted foot-drive speed as a percentage, 0-100
const byte turnspeed = 50;       // Recommend beginner: 40 to 50, experienced: 50+
const byte ramping = 6;          // Lower means longer to speedup or slow down

// ------------------------- Dome Settings -----------------------------------------------
const int serialLatency = 25;    //This is a delay factor in ms to prevent Serial queueing 
const int invertTurnDirection = -1;    // This may need to be set to 1 for some configs
const byte domespeed = 100;      // Sets the top speed, use a number up to 127 for serial
const byte domeAutoSpeed = 100;        // Speed used when dome automation is active (1-127)
const int time360DomeTurnLeft = 1000;  // Millis to complete 360 turn at domeAutoSpeed
const int time360DomeTurnRight = 1000; // Millis to complete 360 turn at domeAutoSpeed

// ------------------------- Sound Settings ----------------------------------------------
const byte MIN_VOLUME = 0;
const byte MAX_VOLUME = 30;
byte vol = 20; // Default volume

// ------------------------- Utility Arm Settings ----------------------------------------
const int utilArmOpenPos = 140; // Variable to store the servo Opened position 
const int utilArmClosedPos = 0; // Variable to store the servo closed position 
const byte UTIL_ARM_TOP = 1;
const byte UTIL_ARM_BOTTOM = 2;

// ------------------------- Controller Settings ----------------------------------------
const byte driveDeadBandRange = 10; // Used to set the Sabertooth DeadZone for foot motors
// For controllers that centering problems, use the lowest number with no drift
const byte joystickFootDeadZoneRange = 15;
const byte joystickDomeDeadZoneRange = 20;

#pragma endregion

// =======================================================================================
// ///////////////////////// Constants ///////////////////////////////////////////////////
// =======================================================================================
#pragma region Constants

// ------------------------- Dome Motor Constants ----------------------------------------
#define SYREN_ADDR 129     // Serial Address for Dome Syren
#define SYREN_BAUD_RATE 9600 // Packetized options are: 2400, 9600, 19200 and 38400

// ------------------------- Foot Motor Constants ----------------------------------------
#define FOOT_CONTROLLER 3 // Cytron MDDS30 SmartDriveDuo-30
#define PIN_FOOT_MOTOR_LEFT_IN1 6
#define PIN_FOOT_MOTOR_LEFT_AN1 3
#define PIN_FOOT_MOTOR_RIGHT_IN2 5
#define PIN_FOOT_MOTOR_RIGHT_AN2 2

// ------------------------- Sound Constants ---------------------------------------------
#define SOUND_BAUD_RATE 9600 // baud rate of 9600 required by MP3 module
#define ARDUINO_RX1 18 // Arduino Pin connected to the TX of the Serial MP3 Player module
#define ARDUINO_TX1 19 // Arduino Pin connected to the RX of the Serial MP3 Player module

// ------------------------- Dome Constants ----------------------------------------------
#define DOME_COMMUNICATION_BAUD_RATE 115200
// // #define DOME_I2C_ADAFRUIT       //Current SHADOW configuration used with R-Series Logics
// // #define DOME_SERIAL_TEECES    //Original system tested with SHADOW
// // #define DOME_I2C_TEECES       //Untested Nov 2014

// ------------------------- Utility Arm Constants ---------------------------------------
#define UTILITY_ARM_TOP_PIN 49
#define UTILITY_ARM_BOTTOM_PIN 50

// ------------------------- Holoprojector Constants -------------------------------------
#define PIN 6 // Which pin on the Arduino is connected to the NeoPixels?
#define NUMPIXELS 21 // Number of pixels in the ring

// Color settings for pixels (R,G,B)
#define RED pixels.Color(255,0,0,0)
#define GREEN pixels.Color(0,255,0,0)
#define BLUE pixels.Color(0,0,255,0)
#define WHITE pixels.Color(0,0,0,255)
#define LIGHTBLUE pixels.Color(0,0,40,255)
#define PURPLE pixels.Color(255,255,0,0)
#define PINK pixels.Color(40,0,0,255)

#pragma endregion

// =======================================================================================
// ///////////////////////// Variables ///////////////////////////////////////////////////
// =======================================================================================
#pragma region Variables

String BluetoothDongle = "00:15:83:E4:2B:8D"; // TRENDnet TBW-107UB dongle MAC
String PS3MoveNavigatonPrimaryMAC = "04:76:6E:E9:1B:0C"; // left hand controller MAC
String PS3MoveNavigatonSecondaryMAC = "00:07:04:05:04:EA"; // right hand controller MAC

CytronMD FootMotorLeft(PWM_DIR,PIN_FOOT_MOTOR_LEFT_AN1,PIN_FOOT_MOTOR_LEFT_IN1);  // PWM 1 = Pin 3 (AN1), DIR 1 = Pin 6 (IN1)
CytronMD FootMotorRight(PWM_DIR,PIN_FOOT_MOTOR_RIGHT_AN2,PIN_FOOT_MOTOR_RIGHT_IN2); // PWM 2 = Pin 2 (AN2), DIR 2 = Pin 5 (IN2)
Sabertooth *SyR = new Sabertooth(SYREN_ADDR, Serial2); // declare Syren object
SoftwareSerial MP3(ARDUINO_RX1, ARDUINO_TX1); // Serial1 (RX1, TX1)
USB Usb;
//USBHub Hub1(&Usb); // Some dongles have a hub inside
BTD Btd(&Usb); // You have to create the Bluetooth Dongle instance like so
PS3BT *PS3Nav=new PS3BT(&Btd);
PS3BT *PS3Nav2=new PS3BT(&Btd);
Servo UtilArmTopServo;  // create servo object to control a servo 
Servo UtilArmBottomServo;  // create servo object to control a servo
Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

int holoBrightness = 5; // Brightness of pixels
uint32_t holoColor = WHITE;
String output = "";
long currentMillis = millis();

#ifdef BLUETOOTH_SERIAL
  SPP SerialBT(&Btd,"Astromech:R2","1977"); // Create a BT Serial device(defaults: "Arduino" and the pin to "0000" if not set)
  boolean firstMessage = true;
#endif

#pragma endregion

// =======================================================================================
// ///////////////////////// Main Program ////////////////////////////////////////////////
// =======================================================================================
#pragma region MainProgram

void setup() {
  Serial.begin(115200); // Debug Serial for use with USB Debugging
  while (!Serial); // Wait for Serial to start
  #ifdef SHADOW_DEBUG
    Serial.println("Serial started at 115200 baud");
  #endif
  
  if (Usb.Init() == -1) {
      Serial.println(("OSC did not start"));
      while (1); //halt
  }
  #ifdef SHADOW_DEBUG
    Serial.println(("Bluetooth Library Started"));
  #endif

  output.reserve(200); // Reserve 200 bytes for the output string

  // Setup for PS3
  PS3Nav->attachOnInit(onInitPS3Nav);
  PS3Nav2->attachOnInit(onInitPS3Nav2);
/*
  // Setup for Serial1 - Sound 
  Serial1.begin(SOUND_BAUD_RATE);
  while (!Serial1); // wait for Serial1 to begin
  #ifdef SHADOW_DEBUG
    Serial.println(("Serial1 started for SOUND"));
  #endif
  
  #ifdef DIYABLES_MP3_PLAYER
    MP3.begin(SOUND_BAUD_RATE); // start SoftwareSerial object for MP3 board
    mp3_command(CMD_SEL_DEV, (int16_t)0, DEV_TF); // select the TF card
  #endif

  // Setup for Serial2 - Syren Motor Controller 
  Serial2.begin(SYREN_BAUD_RATE);
  while (!Serial2); // wait for Serial2 to start
  #ifdef SHADOW_DEBUG
    Serial.println(("Serial2 started for SYREN"));
  #endif

  SyR->autobaud();
  SyR->setTimeout(300); // multiples of 100ms

  Setup for Serial3 - Dome Communication
  Serial3.begin(DOME_COMMUNICATION_BAUD_RATE);
  while (!Serial3); // wait for Serial3 to start
  #ifdef SHADOW_DEBUG
    Serial.println(("Serial3 started for DOME COMMUNICATION"));
  #endif
  */

  Serial.println("Setting FootMotor speeds to 0");
  stopFeet();
  
  // UtilArmTopServo.attach(UTILITY_ARM_TOP_PIN);  
  // UtilArmBottomServo.attach(UTILITY_ARM_BOTTOM_PIN);
  // closeUtilArm(UTIL_ARM_TOP);
  // closeUtilArm(UTIL_ARM_BOTTOM);  
}

void loop() {
  Serial.println("start loop");
  initAndroidTerminal();
  
  // Useful to enable with serial console when having controller issues.
  #ifdef TEST_CONTROLLER
    testPS3Controller();
  #endif
  
  // TODO: this block if for testing sound, remove it later
  // for (int i = 1; i <= 16; i++) {
  //   Serial.print("Playing sound - ");
  //   Serial.println(i);
  //   mp3_command(CMD_PLAY_W_INDEX, 0, i);
  //   delay(5000);
  // }

//  if ( !readUSB() ) {
//    // Fault condition, do NOT process any controller data
//     #ifdef SHADOW_DEBUG
//       Serial.println(("USB read failed"));
//     #endif
//    return;
//  }

  Serial.println("FootMotorLeft = 5, FootMotorRight = 5");
  FootMotorLeft.setSpeed(25);
  FootMotorRight.setSpeed(25);
  delay(1000);

  // Stop both motors
  Serial.println("FootMotorLeft = 0, FootMotorRight = 0");
  FootMotorLeft.setSpeed(0);
  FootMotorRight.setSpeed(0);
  delay(1000);

  // Run Motor 1 forward and Motor 2 backward (spin in place)
  Serial.println("FootMotorLeft = 5, FootMotorRight = -5");
  FootMotorLeft.setSpeed(25);
  FootMotorRight.setSpeed(-25);
  delay(1000);

  // Stop both motors
  Serial.println("FootMotorLeft = 0, FootMotorRight = 0");
  FootMotorLeft.setSpeed(0);
  FootMotorRight.setSpeed(0);
  delay(3000);

  // LOOP through functions from highest to lowest priority.
  // footMotorDrive();

  // TODO: Can this second !readUSB() be removed?
//  if ( !readUSB() ) {
//    // Fault condition, do NOT process any controller data
//     #ifdef SHADOW_DEBUG
//       Serial.println(("USB read failed"));
//     #endif
//    return;
//  }

  // if (isAutomateDomeOn) {
  //   automateDome();
  // }
  // domeDrive();
  // domeCommand();
  // soundControl();
  // utilityArms();
  // holoprojector();
  // toggleSettings();
  // flashCoinSlotLEDs();

  flushAndroidTerminal(); // 'output' variable is printed here then set to empty string
}

void initAndroidTerminal() {
  #ifdef BLUETOOTH_SERIAL
    //Setup for Bluetooth Serial Monitoring
    if (SerialBT.connected) {
        if (firstMessage) {
            firstMessage = false;
            SerialBT.println(F("Hello from S.H.A.D.O.W.")); // Send welcome message
        }
        //if (SerialBT.available())
        //    Serial.write(SerialBT.read());
    } else {
        firstMessage = true;
    }
  #endif
}

void flushAndroidTerminal() {
  if (output != "") {
    if (Serial) Serial.println(output);
    #ifdef BLUETOOTH_SERIAL
      if (SerialBT.connected)
        SerialBT.println(output);
      SerialBT.send();
    #endif
    output = ""; // Reset output string
  }
}

#pragma endregion

#ifdef TEST_CONTROLLER
void testPS3Controller(PS3BT *myPS3 = PS3Nav) {
  if (myPS3->PS3Connected || myPS3->PS3NavigationConnected) {
    if (myPS3->getButtonPress(PS) && (myPS3->getAnalogHat(LeftHatX) > 137 || myPS3->getAnalogHat(LeftHatX) < 117 || myPS3->getAnalogHat(LeftHatY) > 137 || myPS3->getAnalogHat(LeftHatY) < 117 || myPS3->getAnalogHat(RightHatX) > 137 || myPS3->getAnalogHat(RightHatX) < 117 || myPS3->getAnalogHat(RightHatY) > 137 || myPS3->getAnalogHat(RightHatY) < 117)) {
      output += "LeftHatX: ";
      output += myPS3->getAnalogHat(LeftHatX);
      output += "\tLeftHatY: ";
      output += myPS3->getAnalogHat(LeftHatY);
      if (myPS3->PS3Connected) { // The Navigation controller only has one joystick
        output += "\tRightHatX: ";
        output += myPS3->getAnalogHat(RightHatX);
        output += "\tRightHatY: ";
        output += myPS3->getAnalogHat(RightHatY);
      }
    }
    // Analog button values can be read from almost all buttons
    if (myPS3->getButtonPress(PS) && (myPS3->getAnalogButton(L2) || myPS3->getAnalogButton(R2))) {
      if (output != "")
        output += "\r\n";
      output += "L2: ";
      output += myPS3->getAnalogButton(L2);
      if (myPS3->PS3Connected) {
        output += "\tR2: ";
        output += myPS3->getAnalogButton(R2);
      }
    }
    if (myPS3->getButtonClick(L2)) {
      output += " - L2";
      // myPS3->disconnect();
    }
    if (myPS3->getButtonClick(R2)) {
      output += " - R2";
      // myPS3->disconnect();
    }
    if (output != "") {
      Serial.println(output);
      if (SerialBT.connected)
        SerialBT.println(output);
      output = ""; // Reset output string
    }
    if (myPS3->getButtonClick(PS)) {
      output += " - PS";
      // myPS3->disconnect();
    } else {
      if (myPS3->getButtonClick(TRIANGLE))
        output += " - Traingle";
      if (myPS3->getButtonClick(CIRCLE))
        output += " - Circle";
      if (myPS3->getButtonClick(CROSS))
        output += " - Cross";
      if (myPS3->getButtonClick(SQUARE))
        output += " - Square";

      if (myPS3->getButtonClick(UP)) {
        output += " - Up";
        if (myPS3->PS3Connected) {
          myPS3->setLedOff();
          myPS3->setLedOn(LED4);
        }
      }
      if (myPS3->getButtonClick(RIGHT)) {
        output += " - Right";
        if (myPS3->PS3Connected) {
          myPS3->setLedOff();
          myPS3->setLedOn(LED1);
        }
      }
      if (myPS3->getButtonClick(DOWN)) {
        output += " - Down";
        if (myPS3->PS3Connected) {
          myPS3->setLedOff();
          myPS3->setLedOn(LED2);
        }
      }
      if (myPS3->getButtonClick(LEFT)) {
        output += " - Left";
        if (myPS3->PS3Connected) {
          myPS3->setLedOff();
          myPS3->setLedOn(LED3);
        }
      }

      if (myPS3->getButtonClick(L1))
        output += " - L1";
      if (myPS3->getButtonClick(L3))
        output += " - L3";
      if (myPS3->getButtonClick(R1))
        output += " - R1";
      if (myPS3->getButtonClick(R3))
        output += " - R3";

      if (myPS3->getButtonClick(SELECT)) {
        output += " - Select";
        myPS3->printStatusString();
      }
      if (myPS3->getButtonClick(START)) {
        output += " - Start";
      }
    }
  }
}
#endif
