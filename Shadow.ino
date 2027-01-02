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

// ---------------------------------------------------------------------------------------
// ///////////////////////// User Settings ///////////////////////////////////////////////
// ---------------------------------------------------------------------------------------
#pragma region UserSettings

//#define TEST_CONROLLER   //Support coming soon
#define SHADOW_DEBUG       //uncomment this for console DEBUG output
#define SHADOW_VERBOSE     //uncomment this for console VERBOSE output
//#define BLUETOOTH_SERIAL //uncomment this for console output via bluetooth.

// ---------------------------------------------------------------------------------------
//                           Controller Settings
// ---------------------------------------------------------------------------------------
String BluetoothDongle = "00:15:83:E4:2B:8D"; // TRENDnet TBW-107UB dongle MAC
String PS3MoveNavigatonPrimaryMAC = "04:76:6E:E9:1B:0C"; // left hand controller MAC
String PS3MoveNavigatonSecondaryMAC = "00:07:04:05:04:EA"; // right hand controller MAC

byte joystickFootDeadZoneRange = 15; // Use the lowest number with no drift
byte joystickDomeDeadZoneRange = 10; // Use the lowest number with no drift
byte driveDeadBandRange = 10;        // Set the Sabertooth DeadZone for foot motors

// ---------------------------------------------------------------------------------------
//                           Motor Settings
// ---------------------------------------------------------------------------------------
#define FOOT_CONTROLLER 0 // 0 for Sabertooth Serial or 
                          // 1 for individual R/C output (for Q85/NEO motors with 1 controller for each foot, or Sabertooth Mode 2 Independant Mixing)

#define SYREN_ADDR         129 // Serial Address for Dome Syren
#define SABERTOOTH_ADDR    128 // Serial Address for Foot Sabertooth

// R/C Mode settings...
#define leftFootPin 44   // Connect this pin to motor controller for left foot (R/C mode)
#define rightFootPin 45  // Connect this pin to motor controller for right foot (R/C mode)
#define leftDirection 1  // Change this if your left motor is spinning the wrong way
#define rightDirection 0 // Change this if your right motor is spinning the wrong way 

byte drivespeed1 = 25; // Set these 3 to whatever speeds work for you. 0-stop, 127-full speed.
byte drivespeed2 = 65; //Recommend beginner: 50 to 75, experienced: 100 to 127, I like 100.
byte turnspeed = 40; // Recommend beginner: 40 to 50, experienced: 50 and up
byte ramping = 6; // Ramping- the lower this number the longer to speedup or slow down

// ---------------------------------------------------------------------------------------
//                           Dome Settings
// ---------------------------------------------------------------------------------------
int motorControllerBaudRate = 9600; // Set the baud rate for the Syren motor controller
                                    // For packetized options are: 2400, 9600, 19200 and 38400
int invertTurnDirection = -1;   // This may need to be set to 1 for some configurations
byte domespeed = 100;           // Use a number up to 127 for serial
byte domeAutoSpeed = 127;       // Speed used when dome automation is active (1- 127)
int time360DomeTurnLeft = 1000; // Millis for dome to complete 360 turn at domeAutoSpeed
int time360DomeTurnRight = 300; // Millis for dome to complete 360 turn at domeAutoSpeed

// ---------------------------------------------------------------------------------------
//                           Sound Settings
// ---------------------------------------------------------------------------------------
#define SOUND_CFSOUNDIII     // Original system tested with SHADOW
//#define SOUND_MP3TRIGGER   // Code Tested by Dave C. and Marty M.
//#define SOUND_ROGUE_RMP3   // Support coming soon
//#define SOUND_RASBERRYPI   // Support coming soon

//#define EXTRA_SOUNDS

// ---------------------------------------------------------------------------------------
//                           Utility Arm Settings
// ---------------------------------------------------------------------------------------
const int UTILITY_ARM_TOP_PIN   = 49;
const int UTILITY_ARM_BOTTOM_PIN  = 50;
const int UTIL_ARM_TOP = 1;
const int UTIL_ARM_BOTTOM = 2;

// ---------------------------------------------------------------------------------------
//                           Dome Control System
// ---------------------------------------------------------------------------------------
//Uncomment one line based on your Dome Control
// #define DOME_I2C_ADAFRUIT      //Current SHADOW configuration used with R-Series Logics
//#define DOME_SERIAL_TEECES   //Original system tested with SHADOW
//#define DOME_I2C_TEECES      //Untested Nov 2014

#pragma endregion

// ---------------------------------------------------------------------------------------
// ///////////////////////// Libraries ///////////////////////////////////////////////////
// ---------------------------------------------------------------------------------------
#pragma region Libraries

#include <PS3BT.h>
#include <SPP.h>
#include <usbhub.h>
#include <Sabertooth.h>
#include <Servo.h>
#include <LedControl.h>

// #ifdef DOME_SERIAL_TEECES    
//   #include <EasyTransfer.h>
// #endif
//
// #ifdef DOME_I2C_TEECES    
//   #include <EasyTransferI2C.h>
// #endif

#ifdef DOME_I2C_ADAFRUIT    
  #include <Wire.h>
  #include <Adafruit_PWMServoDriver.h>
  //#include <Servos.h>  //Attempted to use the "SlowServo library from BHD.... had issues
#endif

#ifdef SOUND_MP3TRIGGER
  #include <MP3Trigger.h>
  MP3Trigger trigger;
#endif
 
#ifdef SOUND_CFSOUNDIII
  #include <CFSoundIII.h>
  CFSoundIII cfSound;
#endif

#ifdef dobogusinclude
  #include <spi4teensy3.h>
#endif

#include "Shadow.h"

#pragma endregion

// ---------------------------------------------------------------------------------------
// ///////////////////////// Variables ///////////////////////////////////////////////////
// ---------------------------------------------------------------------------------------
#pragma region Variables

#if FOOT_CONTROLLER == 0
  Sabertooth *ST=new Sabertooth(SABERTOOTH_ADDR, Serial2);
#endif
Sabertooth *SyR=new Sabertooth(SYREN_ADDR, Serial2);

///////Setup for USB and Bluetooth Devices////////////////////////////
USB Usb;
//USBHub Hub1(&Usb); // Some dongles have a hub inside
BTD Btd(&Usb);
PS3BT *PS3Nav=new PS3BT(&Btd);
PS3BT *PS3Nav2=new PS3BT(&Btd);
HardwareSerial &MP3 = Serial1;

#ifdef BLUETOOTH_SERIAL
  SPP SerialBT(&Btd,"Astromech:R2","1977"); // Create a BT Serial device(defaults: "Arduino" and the pin to "0000" if not set)
  boolean firstMessage = true;
#endif

String output = "";
long currentMillis = millis();
int serialLatency = 25; // This is a delay factor in ms to prevent queueing of the Serial data.
                        // 25ms seems appropriate for HardwareSerial
                        // Values of 50ms or larger are needed for Softare Emulation

#pragma endregion

// =======================================================================================
// ///////////////////////// Main Program ////////////////////////////////////////////////
// =======================================================================================
#pragma region MainProgram

void setup() {
  //Debug Serial for use with USB Debugging
  Serial.begin(115200);
  while (!Serial); // Wait for serial port to connect - used on Leonardo, Teensy and other boards with built-in USB CDC serial connection
  if (Usb.Init() == -1) {
    Serial.print(F("\r\nOSC did not start"));
    while (1); //halt
  }
  Serial.print(F("\r\nBluetooth Library Started"));
  output.reserve(200); // Reserve 200 bytes for the output string

  //Setup for PS3
  PS3Nav->attachOnInit(onInitPS3Nav);
  PS3Nav2->attachOnInit(onInitPS3Nav2); 

  //The Arduino Mega has three additional serial ports: 
  // - Serial1 on pins 19 (RX) and 18 (TX), 
  // - Serial2 on pins 17 (RX) and 16 (TX), 
  // - Serial3 on pins 15 (RX) and 14 (TX). 

  //Setup for Serial1:: Sound 
  #ifdef SOUND_CFSOUNDIII
    cfSound.setup(&Serial1,2400);    
  #endif
  #ifdef SOUND_MP3TRIGGER
    trigger.setup(&Serial1);
    trigger.setVolume(vol);
  #endif

  //Setup for Serial2:: Motor Controllers - Syren (Dome) and Sabertooth (Feet) 
  Serial2.begin(motorControllerBaudRate);
  SyR->autobaud();
  SyR->setTimeout(300);      //DMB:  How low can we go for safety reasons?  multiples of 100ms

  #if FOOT_CONTROLLER == 0
    //Setup for Sabertooth / Foot Motors
    ST->autobaud();          // Send the autobaud command to the Sabertooth controller(s).
    ST->setTimeout(300);      //DMB:  How low can we go for safety reasons?  multiples of 100ms
    ST->setDeadband(driveDeadBandRange);
  #elif FOOT_CONTROLLER == 1
    leftFootSignal.attach(leftFootPin);
    rightFootSignal.attach(rightFootPin);
  #endif
  stopFeet();

  // NOTE: *Not all* Sabertooth controllers need the autobaud command.
  //       It doesn't hurt anything, but V2 controllers use an
  //       EEPROM setting (changeable with the function setBaudRate) to set
  //       the baud rate instead of detecting with autobaud.
  //
  //       If you have a 2x12, 2x25 V2, 2x60 or SyRen 50, you can remove
  //       the autobaud line and save yourself two seconds of startup delay.

  #ifdef DOME_I2C_ADAFRUIT           
    domePWM.begin();
    domePWM.setPWMFreq(50);  // Analog servos run at ~50 Hz updates
  #endif

  #ifdef DOME_SERIAL_TEECES
    //Setup for Serial3:: Dome Communication Link   
    Serial3.begin(57600);//start the library, pass in the data details and the name of the serial port.
    ET.begin(details(domeData), &Serial3);
  #endif
  
  #ifdef DOME_I2C_TEECES    
    Wire.begin();
    ET.begin(details(domeData), &Wire);
  #endif

  //Setup for Utility Arm Servo's    
  UtilArmTopServo.attach(UTILITY_ARM_TOP_PIN);  
  UtilArmBottomServo.attach(UTILITY_ARM_BOTTOM_PIN);
  closeUtilArm(UTIL_ARM_TOP);
  closeUtilArm(UTIL_ARM_BOTTOM);
  
  //Setup for Coin Slot LEDs    
  for(int i = 0; i<numberOfCoinSlotLEDs; i++) {
    pinMode(COIN_SLOT_LED_PINS[i],OUTPUT);
    coinSlotLedState[i] = LOW;
    digitalWrite(COIN_SLOT_LED_PINS[i], LOW); // all LEDs off
    nextCoinSlotLedFlash[i] = millis() +random(100, 1000);
  }     
}

void loop() {
  initAndroidTerminal();
  
  //Useful to enable with serial console when having controller issues.
  #ifdef TEST_CONROLLER
    testPS3Controller();
  #endif

  //LOOP through functions from highest to lowest priority.

  if (!readUSB()) {
    //We have a fault condition that we want to ensure that we do NOT process any controller data!!!
    return;
  }
  footMotorDrive();
      
  if (!readUSB()) {
    //We have a fault condition that we want to ensure that we do NOT process any controller data!!!
    return;
  }
  automateDome();
  domeDrive();

  utilityArms();
  holoprojector();
  toggleSettings();
  soundControl();
  flashCoinSlotLEDs();
  flushAndroidTerminal();
}

void initAndroidTerminal() {
  #ifdef BLUETOOTH_SERIAL
    //Setup for Bluetooth Serial Monitoring
    if (SerialBT.connected) {
      if (firstMessage) {
        firstMessage = false;
        SerialBT.println(F("Hello from S.H.A.D.O.W.")); // Send welcome message
      }
      //TODO:  Process input from the SerialBT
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
    if (SerialBT.connected) {
      SerialBT.println(output);
      SerialBT.send();
    }
    #endif
    output = ""; // Reset output string
  }
}

#pragma endregion

#ifdef TEST_CONROLLER
void testPS3Controller(PS3BT* myPS3 = PS3Nav) {
  if (myPS3->PS3Connected || myPS3->PS3NavigationConnected) {
    if (myPS3->getButtonPress(PS) && (myPS3->getAnalogHat(LeftHatX) > 137 || myPS3->getAnalogHat(LeftHatX) < 117 || myPS3->getAnalogHat(LeftHatY) > 137 || myPS3->getAnalogHat(LeftHatY) < 117 || myPS3->getAnalogHat(RightHatX) > 137 || myPS3->getAnalogHat(RightHatX) < 117 || myPS3->getAnalogHat(RightHatY) > 137 || myPS3->getAnalogHat(RightHatY) < 117)) {     
      output += "LeftHatX: ";
      output += myPS3->getAnalogHat(LeftHatX);
      output += "\tLeftHatY: ";
      output += myPS3->getAnalogHat(LeftHatY);
      if (myPS3->PS3Connected) { // The Navigation controller only have one joystick
        output += "\tRightHatX: ";
        output += myPS3->getAnalogHat(RightHatX);
        output += "\tRightHatY: ";
        output += myPS3->getAnalogHat(RightHatY);
      }
    }
    //Analog button values can be read from almost all buttons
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
      //myPS3->disconnect();
    }
    if (myPS3->getButtonClick(R2)) {
      output += " - R2";
      //myPS3->disconnect();
    }
    if (output != "") {
      Serial.println(output);
      if (SerialBT.connected)
          SerialBT.println(output);
      output = ""; // Reset output string
    }
    if (myPS3->getButtonClick(PS)) {
      output += " - PS";
      //myPS3->disconnect();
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