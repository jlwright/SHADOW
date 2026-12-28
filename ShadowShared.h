#ifndef SHADOW_SHARED_H
#define SHADOW_SHARED_H

#include <Arduino.h>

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

extern boolean isFootMotorStopped;
extern boolean isAutomateDomeOn;

#endif