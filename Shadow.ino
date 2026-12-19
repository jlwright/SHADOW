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

#define ARDUINO 101 //setting ARDUINO to get rid of WProgram.h errors
#include <PS3BT.h>
#include <Arduino.h>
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
// ///////////////////////// Settings ////////////////////////////////////////////////////
// =======================================================================================
#pragma region Settings
// =======================================================================================
// ///////////////////////// Motor Controller Settings ///////////////////////////////////
// =======================================================================================
#define SYREN_ADDR 129     // Serial Address for Dome Syren
#define SteeringFactor 100 //used for steering system speed, higher is faster
#define PIN_FOOT_MOTOR_LEFT_IN1 6
#define PIN_FOOT_MOTOR_LEFT_AN1 3
#define PIN_FOOT_MOTOR_RIGHT_IN2 5
#define PIN_FOOT_MOTOR_RIGHT_AN2 2
#define MOTOR_CONTROLLER_BAUD_RATE 9600 // Set the baud rate for the Syren motor controller
                                    // for packetized options are: 2400, 9600, 19200 and 38400

// =======================================================================================
// ///////////////////////// Sound Settings //////////////////////////////////////////////
// =======================================================================================
#define CMD_PLAY_NEXT 0x01
#define CMD_PLAY_PREV 0x02
#define CMD_PLAY_W_INDEX 0x03
#define CMD_SET_VOLUME 0x06
#define CMD_SEL_DEV 0x09
#define CMD_PLAY_W_VOL 0x22
#define CMD_PLAY 0x0D
#define CMD_PAUSE 0x0E
#define CMD_SINGLE_CYCLE 0x19
#define CMD_STOP 0x16

#define DEV_TF 0x02
#define SINGLE_CYCLE_ON 0x00
#define SINGLE_CYCLE_OFF 0x01

#define ARDUINO_RX 18 // Arduino Pin connected to the TX of the Serial MP3 Player module
#define ARDUINO_TX 19 // Arduino Pin connected to the RX of the Serial MP3 Player module

#define MIN_VOLUME 0
#define MAX_VOLUME 30

#define SOUND_BAUD_RATE 9600 // baud rate of 9600 required by MP3 module
SoftwareSerial mp3(ARDUINO_RX, ARDUINO_TX); // Serial1 (RX, TX)

// =======================================================================================
// ///////////////////////// Dome Control System /////////////////////////////////////////
// =======================================================================================
// Uncomment one line based on your Dome Control
// #define DOME_I2C_ADAFRUIT       //Current SHADOW configuration used with R-Series Logics
// #define DOME_SERIAL_TEECES    //Original system tested with SHADOW
// #define DOME_I2C_TEECES       //Untested Nov 2014

#define DOME_COMMUNICATION_BAUD_RATE 115200

// =======================================================================================
// ///////////////////////// Utility Arm Settings ////////////////////////////////////////
// =======================================================================================
#define UTILITY_ARM_TOP_PIN 49
#define UTILITY_ARM_BOTTOM_PIN 50

const int UTIL_ARM_TOP = 1;
const int UTIL_ARM_BOTTOM = 2;

int utilArmClosedPos = 0;    // variable to store the servo closed position 
int utilArmOpenPos = 140;    // variable to store the servo Opened position 
int UtilArmBottomPos = 0;    // current bottom arm position
int UtilArmTopPos = 0;       // current top arm position
bool isUtilArmTopOpen = false; // open = true, closed = false
bool isUtilArmBottomOpen = false;

// =======================================================================================
// ///////////////////////// Holoprojector Settings //////////////////////////////////////
// =======================================================================================
#define NEO_PIXEL

#ifdef NEO_PIXEL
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

  Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);
  int holoBrightness = 5; // Brightness of pixels
  uint32_t holoColor = WHITE;
#endif

// =======================================================================================
// ///////////////////////// User Settings ///////////////////////////////////////////////
// =======================================================================================
// #define TEST_CONROLLER   // Support coming soon
#define SHADOW_DEBUG       // uncomment this for console DEBUG output
#define SHADOW_VERBOSE     // uncomment this for console VERBOSE output
//#define BLUETOOTH_SERIAL     // uncomment this for console output via bluetooth.

String BluetoothDongle = "00:15:83:E4:2B:8D"; // TRENDnet TBW-107UB dongle MAC
String PS3MoveNavigatonPrimaryMAC = "04:76:6E:E9:1B:0C"; // left hand controller MAC
String PS3MoveNavigatonSecondaryMAC = "00:07:04:05:04:EA"; // right hand controller MAC

#define FOOT_CONTROLLER 3 // 0 for Sabertooth Serial or 
                          // 1 for individual R/C output (for Q85/NEO motors with 1 controller for each foot) or  
                          // 2 for Sabertooth Mode Independant Mixing or 
                          // 3 for Cytron SmartDriveDuo-30

byte drivespeed1 = 25;  // set these 3 to whatever speeds work for you. 0-stop, 127-full speed.
byte drivespeed2 = 65;  // Recommend beginner: 50 to 75, experienced: 100 to 127, I like 100.
byte turnspeed = 50;    // the higher this number the faster it will spin in place, lower - easier to control.
                        // Recommend beginner: 40 to 50, experienced: 50 $ up, I like 75
byte domespeed = 100;   // If using a speed controller for the dome, sets the top speed, use a number up to 127 for serial
byte ramping = 6;       // Ramping - the lower means longer R2 will take to speedup or slow down, change this by increments of 1
int footDriveSpeed = 0; // This was moved to be global to support better ramping of NPC Motors

byte joystickFootDeadZoneRange = 15;  // For controllers that centering problems, use the lowest number with no drift
byte joystickDomeDeadZoneRange = 20;  // For controllers that centering problems, use the lowest number with no drift
byte driveDeadBandRange = 10;         // Used to set the Sabertooth DeadZone for foot motors

int invertTurnDirection = -1;     // This may need to be set to 1 for some configurations
byte domeAutoSpeed = 100;         // Speed used when dome automation is active (1- 127)
int time360DomeTurnLeft = 1000;   // milliseconds for dome to complete 360 turn at domeAutoSpeed
int time360DomeTurnRight = 1000;  // milliseconds for dome to complete 360 turn at domeAutoSpeed
                                  // Cut in half to reduce spin.  Offset for different rotation startups due to gearing.

#pragma endregion

// =======================================================================================
// ///////////////////////// Variables ///////////////////////////////////////////////////
// =======================================================================================
#pragma region Variables

long previousDomeMillis = millis();
long previousFootMillis = millis();
long currentMillis = millis();
int serialLatency = 25;   //This is a delay factor in ms to prevent queueing of the Serial 
                          // data. 25ms seems appropriate for HardwareSerial, values of 
                          // 50ms or larger are needed for Softare Emulation

CytronMD footMotorLeft(PWM_PWM,PIN_FOOT_MOTOR_LEFT_IN1,PIN_FOOT_MOTOR_LEFT_AN1);  // PWM 1 = Pin 6 (IN1), DIR 1 = Pin 3 (AN1)
CytronMD footMotorRight(PWM_PWM,PIN_FOOT_MOTOR_RIGHT_IN2,PIN_FOOT_MOTOR_RIGHT_AN2); // PWM 2 = Pin 5 (IN2), DIR 2 = Pin 2 (AN2)
Sabertooth *SyR = new Sabertooth(SYREN_ADDR, Serial2); // declare Syren object

// #ifdef DOME_SERIAL_TEECES    
//     EasyTransfer ET;
// #endif
//
// #ifdef DOME_I2C_TEECES    
//     EasyTransferI2C ET;
// #endif
//
// #if defined(DOME_SERIAL_TEECES) || defined(DOME_I2C_TEECES)
//     struct SEND_DATA_STRUCTURE
//     {
//         //put your variable definitions here for the data you want to send
//         //THIS MUST BE EXACTLY THE SAME ON THE OTHER ARDUINO
//         int hpx; // hp movement
//         int hpy; // hp movement
//         int hpl; // hp light
//         int hpa; // hp automation
//         int dsp; // 100=no change, 0=random, 1=alarm, 4=whistle, 5=leia, 6=short circut, 10=EQ, 11=alarm2,
//     };         // 21=speed1, 22=speed2, 23=speed3, 24=logics+, 25=logics-
//     SEND_DATA_STRUCTURE domeData;//give a name to the group of data
// #endif 

// #ifdef DOME_I2C_ADAFRUIT    
//   const int HOLO_FRONT = 1;
//   const int HOLO_BACK = 2;
//   const int HOLO_TOP = 3;
//  
//   const int HOLO_DELAY = 20000; //up to 20 second delay
//   const int PWM_OFF = 4095;  //setting from Adafruit
//  
//   const int HOLO_FRONT_RED_PWM_PIN     = 0;
//   const int HOLO_FRONT_GREEN_PWM_PIN   = 1;
//   const int HOLO_FRONT_BLUE_PWM_PIN    = 2;
//   const int HOLO_FRONT_X_PWM_PIN       = 3;
//   const int HOLO_FRONT_Y_PWM_PIN       = 4;
//   const int HOLO_BACK_RED_PWM_PIN      = 5;
//   const int HOLO_BACK_GREEN_PWM_PIN    = 6;
//   const int HOLO_BACK_BLUE_PWM_PIN     = 7;
//   const int HOLO_BACK_X_PWM_PIN        = 8;
//   const int HOLO_BACK_Y_PWM_PIN        = 9;
//   const int HOLO_TOP_X_PWM_PIN        = 10;
//   const int HOLO_TOP_Y_PWM_PIN        = 11;
//   const int HOLO_TOP_RED_PWM_PIN      = 12;
//   const int HOLO_TOP_GREEN_PWM_PIN    = 13;
//   const int HOLO_TOP_BLUE_PWM_PIN     = 14;
//
//   const int HOLO_SERVO_CTR = 300;
//
//   const int HOLO_FRONT_X_SERVO_MIN = 265; //250; //150;  // Issues with resin holo...
//   const int HOLO_FRONT_X_SERVO_MAX = 315; //350; //600;  // Issues with resin holo...
//   const int HOLO_FRONT_Y_SERVO_MIN = 250; //200; //150;  // Issues with resin holo...
//   const int HOLO_FRONT_Y_SERVO_MAX = 330; //400; //600;  // Issues with resin holo...
//  
//   const int HOLO_BACK_X_SERVO_MIN = 275; //250; //150;
//   const int HOLO_BACK_X_SERVO_MAX = 325; //350; //600; 
//   const int HOLO_BACK_Y_SERVO_MIN = 250; //200; //150;
//   const int HOLO_BACK_Y_SERVO_MAX = 350; //400; //600; 
//  
//   const int HOLO_TOP_X_SERVO_MIN = 275; //250; //150;
//   const int HOLO_TOP_X_SERVO_MAX = 325; //350; //600; 
//   const int HOLO_TOP_Y_SERVO_MIN = 250; //200; //150;
//   const int HOLO_TOP_Y_SERVO_MAX = 350; //400; //600; 
//  
//   const int HOLO_LED_OFF = 0;
//   const int HOLO_LED_ON = 1;
//   const int HOLO_LED_FLICKER = 2;    
//   int holoLightFrontStatus = 0;
//   int holoLightBackStatus = 0;
//   int holoLightTopStatus = 0;
//  
//   uint32_t holoFrontRandomTime = 0;
//   uint32_t holoBackRandomTime = 0;
//   uint32_t holoTopRandomTime = 0;
//   Adafruit_PWMServoDriver domePWM = Adafruit_PWMServoDriver();
// #endif

// Setup for USB and Bluetooth Devices
USB Usb;
//USBHub Hub1(&Usb); // Some dongles have a hub inside
BTD Btd(&Usb); // You have to create the Bluetooth Dongle instance like so
PS3BT *PS3Nav=new PS3BT(&Btd);
PS3BT *PS3Nav2=new PS3BT(&Btd);

//Used for PS3 Fault Detection
uint32_t msgLagTime = 0;
uint32_t lastMsgTime = 0;
uint32_t currentTime = 0;
uint32_t lastLoopTime = 0;
int badPS3Data = 0;

#ifdef BLUETOOTH_SERIAL
  SPP SerialBT(&Btd,"Astromech:R2","1977"); // Create a BT Serial device(defaults: "Arduino" and the pin to "0000" if not set)
  boolean firstMessage = true;
#endif
String output = "";

boolean executingCommand = false;
boolean isFootMotorStopped = true;
boolean isDomeMotorStopped = true;
boolean isPS3NavigatonInitialized = false;
boolean isSecondaryPS3NavigatonInitialized = false;
boolean isDriveStickEnabled = true;
boolean isDomeStickEnabled = true;
byte vol = 20; // default volume, 0 = off, 30 = max

// Dome Automation Variables
boolean isAutomateDomeOn = false;
int domeTurnDirection = 1;            // 1 = positive turn, -1 negative turn
float domeTargetPosition = 0;         // (0 - 359) - degrees in a circle, 0 = home
unsigned long domeStopTurnTime = 0;   // millis() when next turn should stop
unsigned long domeStartTurnTime = 0;  // millis() when next turn should start
int domeStatus = 0;                   // 0 = stopped, 1 = prepare to turn, 2 = turning
unsigned long automateMillis = 0;

// All possible dome commands
enum DomeCommand {
  PERISCOPE,
  LIFEFORMSCANNER,
  ZAPPER,
  BADMOTIVATOR,
  LIGHTSABER,
  OVERLOAD,
  PANELWAVE,
  PANELDANCE,
  TOGGLEMAGICPANEL,
  TOGGLEHOLOS,
  TOGGLEHOLOAUTOMATION,
  CHANGEHOLOSCOLOR
};

// Configure enum int values to match the order of sounds on TF card
enum SoundCommand {
  WHISTLE = 1,
  BEEP = 2,
  CHORTLE = 3,
  RAZZ = 4,
  FIVE = 5,
  SIX = 6,
  SEVEN = 7,
  EIGHT = 8,
  NINE = 9,
  TEN = 10,
  ELEVEN = 11,
  TWELVE = 12,
  SOUND_ON = 96,
  SOUND_OFF = 97,
  VOL_UP = 98,
  VOL_DOWN = 99,
  STOP_SOUND = 100
};

byte action = 0;
unsigned long DriveMillis = 0;

Servo UtilArmTopServo;  // create servo object to control a servo 
Servo UtilArmBottomServo;  // create servo object to control a servo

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
      Serial.println(("OSC did not start"));
      while (1); //halt
  }
  Serial.println(("Bluetooth Library Started"));
  output.reserve(200); // Reserve 200 bytes for the output string

  //Setup for PS3
  PS3Nav->attachOnInit(onInitPS3Nav); // onInit() is called upon a new connection - you can call the function whatever you like
  PS3Nav2->attachOnInit(onInitPS3Nav2); 

  //Setup for Serial1 - Sound 
  Serial1.begin(SOUND_BAUD_RATE);
  while (!Serial1); // wait for Serial1 to begin
  Serial.println(("Serial1 started for SOUND"));
  
  #ifdef DIYABLES_MP3_PLAYER
    mp3.begin(SOUND_BAUD_RATE); // start SoftwareSerial object for MP3 board
    mp3_command(CMD_SEL_DEV, (int16_t)0, DEV_TF); // select the TF card
  #endif

  //Setup for Serial2 - Syren Motor Controller 
  Serial2.begin(MOTOR_CONTROLLER_BAUD_RATE);
  while (!Serial2); // wait for Serial2 to start
  Serial.println(("Serial2 started for SYREN"));

  SyR->autobaud();
  SyR->setTimeout(300);      //DMB:  How low can we go for safety reasons?  multiples of 100ms

  footMotorLeft.setSpeed(0); //-255 (full reverse), 0 (stop), 255 (full forward)
  footMotorRight.setSpeed(0);

  stopFeet();

  // Setup for Serial3 - Dome Communication
  // Serial3.begin(DOME_COMMUNICATION_BAUD_RATE);
  // while (!Serial3); // wait for Serial3 to start
  // Serial.println(("Serial3 started for DOME COMMUNICATION"));

  // Setup for Utility Arm Servo's    
  UtilArmTopServo.attach(UTILITY_ARM_TOP_PIN);  
  UtilArmBottomServo.attach(UTILITY_ARM_BOTTOM_PIN);
  closeUtilArm(UTIL_ARM_TOP);
  closeUtilArm(UTIL_ARM_BOTTOM);  
}

void loop() {
  // initAndroidTerminal();
  
  //Useful to enable with serial console when having controller issues.
  #ifdef TEST_CONROLLER
    testPS3Controller();
  #endif
  
  //TODO: this block if for testing, remove
  // for (int i = 1; i <= 16; i++) {
  //   Serial.print("Playing sound - ");
  //   Serial.println(i);
  //   mp3_command(CMD_PLAY_W_INDEX, 0, i);
  //   delay(5000);
  // }

  if ( !readUSB() ) {
    // Fault condition, do NOT process any controller data
    return;
  }
  //LOOP through functions from highest to lowest priority.
  footMotorDrive();

  // TODO: Can this second !readUSB() be removed?
  if ( !readUSB() ) {
    return;
  }
  
  automateDome();
  domeDrive();
  domeCommand();
  utilityArms();
  // holoprojector();
  toggleSettings();
  soundControl();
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

#ifdef TEST_CONROLLER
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
