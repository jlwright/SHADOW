#ifndef SHADOW_H
#define SHADOW_H

enum DomeCommand {
  PERISCOPE = 1,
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

enum SoundCommand {
  WHISTLE = 1,
  BEEP,
  CHORTLE,
  FIVE = 5,
  SIX,
  SEVEN,
  EIGHT,
  NINE,
  TEN,
  ELEVEN,
  TWELVE,
  VOL_UP = -2,
  VOL_DOWN = -1,
  SOUND_ON = -3,
  SOUND_OFF = -4,
  STOP_SOUND = -5
};

#define CMD_PLAY_W_INDEX 0x03
#define CMD_SET_VOLUME 0x06
#define CMD_STOP 0x16
#define MAX_VOLUME 30
#define MIN_VOLUME 0

extern byte vol;
extern boolean isFootMotorStopped;
extern byte isAutomateDomeOn;

extern Servo UtilArmTopServo;
extern Servo UtilArmBottomServo;

#define numberOfCoinSlotLEDs 3
extern int COIN_SLOT_LED_PINS[numberOfCoinSlotLEDs];
extern long nextCoinSlotLedFlash[numberOfCoinSlotLEDs];
extern int coinSlotLedState[numberOfCoinSlotLEDs];

#ifdef DOME_I2C_ADAFRUIT
extern Adafruit_PWMServoDriver domePWM;
#endif

#endif
