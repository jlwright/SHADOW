// =======================================================================================
// ///////////////////////// Sound Variables /////////////////////////////////////////////
// =======================================================================================
#pragma region SoundVariables

byte vol = 0;

#pragma endregion

// =======================================================================================
// ///////////////////////// Sound Functions /////////////////////////////////////////////
// =======================================================================================
#pragma region SoundFunctions

void processSoundCommand(SoundCommand soundCommand) {
  // #ifdef DIYABLES_MP3_PLAYER
    // only need cases for non-numeric soundCommands, if track numbers match soundCommand value
    switch (soundCommand) {
      case VOL_UP:
        #ifdef SHADOW_DEBUG
          output += "Volume Up - ";
          output += vol;
          output += "\r\n";
        #endif
        if (vol < MAX_VOLUME) {
          vol++;
          mp3_command(CMD_SET_VOLUME, (int16_t)0, vol);
        }
        break;
      case VOL_DOWN:
        #ifdef SHADOW_DEBUG
          output += "Volume Down - ";
          output += vol;
          output += "\r\n";
        #endif
        if (vol > MIN_VOLUME) {
          vol--;
          mp3_command(CMD_SET_VOLUME, (int16_t)0, vol);
        }
        break;
      case SOUND_ON:
        #ifdef SHADOW_DEBUG
          output += "Sound on with volume - ";
          output += vol;
          output += "\r\n";
        #endif
          mp3_command(CMD_SET_VOLUME, (int16_t)0, vol);
        break;
      case SOUND_OFF:
        #ifdef SHADOW_DEBUG
          output += "Sound off\r\n";
        #endif
          mp3_command(CMD_SET_VOLUME, (int16_t)0, MIN_VOLUME);
        break;
      case STOP_SOUND:
        #ifdef SHADOW_DEBUG
          output += "Stopping current sound\r\n";
        #endif
          mp3_command(CMD_STOP, (int16_t)0, 0);
        break;
      default:
        #ifdef SHADOW_DEBUG
          output += "Sound Button - Play ";
          output += soundCommand;
          output += "\r\n";
        #endif
        mp3_command(CMD_PLAY_W_INDEX,  (int16_t)0, (int16_t)soundCommand);
        break;
    }
  // #endif
}

void ps3soundControl(PS3BT* myPS3, int controllerNumber) {
  switch (controllerNumber) {
    case 1:
      if (!(myPS3->getButtonPress(L1) || myPS3->getButtonPress(L2) || myPS3->getButtonPress(PS))) {
        if (myPS3->getButtonClick(UP)) {
          #ifdef SHADOW_DEBUG
            Serial.println("Left controller: UP");
            // Serial.println("play sound 001");
          #endif
          processSoundCommand(WHISTLE);
        } else if (myPS3->getButtonClick(RIGHT)) {
          #ifdef SHADOW_DEBUG
            Serial.println("Left controller: RIGHT");
            // Serial.println("play sound 002");
          #endif
          processSoundCommand(BEEP);
        } else if (myPS3->getButtonClick(DOWN)) {
          #ifdef SHADOW_DEBUG
            Serial.println("Left controller: DOWN");
            // Serial.println("play sound 003");
          #endif
          processSoundCommand(CHORTLE);
        } else if (myPS3->getButtonClick(LEFT)) {
          #ifdef SHADOW_DEBUG
            Serial.println("Left controller: LEFT");
            // Serial.println("play sound 004");
          #endif
          processSoundCommand(WHISTLE);
        }
      } else if (myPS3->getButtonPress(L1)) {
        if (myPS3->getButtonClick(UP)) {
          #ifdef SHADOW_DEBUG
            Serial.println("Left controller: L1 + UP");
            // Serial.println("play sound 005");
          #endif
          processSoundCommand(FIVE);
        } else if (myPS3->getButtonClick(RIGHT)) {
          #ifdef SHADOW_DEBUG
            Serial.println("Left controller: L1 + RIGHT");
            // Serial.println("play sound 006");
          #endif
          processSoundCommand(SIX);
        } else if (myPS3->getButtonClick(DOWN)) {
          #ifdef SHADOW_DEBUG
            Serial.println("Left controller: L1 + DOWN");
            // Serial.println("play sound 007");
          #endif
          processSoundCommand(SEVEN);
        } else if (myPS3->getButtonClick(LEFT)) {
          #ifdef SHADOW_DEBUG
            Serial.println("Left controller: L1 + LEFT");
            // Serial.println("play sound 008");
          #endif
          processSoundCommand(EIGHT);
        }
      } else if (myPS3->getButtonPress(L2)) {
        if (myPS3->getButtonClick(UP)) {
          #ifdef SHADOW_DEBUG
            Serial.println("Left controller: L2 + UP");
            // Serial.println("play sound 009");
          #endif
          processSoundCommand(NINE);
        } else if (myPS3->getButtonClick(RIGHT)) {
          #ifdef SHADOW_DEBUG
            Serial.println("Left controller: L2 + RIGHT");
            // Serial.println("play sound 010");
          #endif
          processSoundCommand(TEN);
        } else if (myPS3->getButtonClick(DOWN)) {
          #ifdef SHADOW_DEBUG
            Serial.println("Left controller: :L2 + DOWN");
            // Serial.println("play sound 011");
          #endif
          processSoundCommand(ELEVEN);
        } else if (myPS3->getButtonClick(LEFT)) {
          #ifdef SHADOW_DEBUG
            Serial.println("Left controller: L2 + LEFT");
            // Serial.println("play sound 012");
          #endif
          processSoundCommand(TWELVE);
        }
      }
      break;
    case 2:
//         if (!(myPS3->getButtonPress(L1) || myPS3->getButtonPress(L2) || myPS3->getButtonPress(PS))) {
//           if (myPS3->getButtonClick(UP)) {
// #ifdef SHADOW_DEBUG
//             Serial.println("Right controller: UP");
// #endif
//             processSoundCommand('A');
//           } else if (myPS3->getButtonClick(RIGHT)) {
// #ifdef SHADOW_DEBUG
//             Serial.println("Right controller: RIGHT");
// #endif
//             processSoundCommand('B');
//           } else if (myPS3->getButtonClick(DOWN)) {
// #ifdef SHADOW_DEBUG
//             Serial.println("Right controller: DOWN");
// #endif
//             processSoundCommand('C');
//           } else if (myPS3->getButtonClick(LEFT)) {
// #ifdef SHADOW_DEBUG
//             Serial.println("Right controller: LEFT");
// #endif
//             processSoundCommand('D');
//           }
//         } else if (myPS3->getButtonPress(L1)) {
//           if (myPS3->getButtonClick(UP)) {
// #ifdef SHADOW_DEBUG
//             Serial.println("Right controller: R1 + UP");
// #endif
//             processSoundCommand('E');
//           } else if (myPS3->getButtonClick(RIGHT)) {
// #ifdef SHADOW_DEBUG
//             Serial.println("Right controller: R1 + RIGHT");
// #endif
//             processSoundCommand('F');
//           } else if (myPS3->getButtonClick(DOWN)) {
// #ifdef SHADOW_DEBUG
//             Serial.println("Right controller: R1 + DOWN");
// #endif
//             processSoundCommand('G');
//           } else if (myPS3->getButtonClick(LEFT)) {
// #ifdef SHADOW_DEBUG
//             Serial.println("Right controller: R1 + LEFT");
// #endif
//             processSoundCommand('H');
//           }
//         } else if (myPS3->getButtonPress(L2)) {
//           if (myPS3->getButtonClick(UP)) {
// #ifdef SHADOW_DEBUG
//             Serial.println("Right controller: R2 + UP");
// #endif
//             processSoundCommand('I');
//           } else if (myPS3->getButtonClick(RIGHT)) {
// #ifdef SHADOW_DEBUG
//             Serial.println("Right controller: R2 + RIGHT");
// #endif
//             processSoundCommand('J');
//           } else if (myPS3->getButtonClick(DOWN)) {
// #ifdef SHADOW_DEBUG
//             Serial.println("Right controller: R2 + DOWN");
// #endif
//             processSoundCommand('K');
//           } else if (myPS3->getButtonClick(LEFT)) {
// #ifdef SHADOW_DEBUG
//             Serial.println("Right controller: R2 + LEFT");
// #endif
//             processSoundCommand('L');
//           }
//         }
      break;
  }
}

void soundControl() {
  if (PS3Nav->PS3NavigationConnected) {
    ps3soundControl(PS3Nav,1);
  }
  // if (PS3Nav2->PS3NavigationConnected) {
  //   ps3soundControl(PS3Nav2,2);
  // }

  // Read from cfsound, send to port USB Serial & BT Serial:
  #ifdef SOUND_CFSOUNDIII
  if (Serial1.available()) {
    int inByte = Serial1.read();
    Serial.write(inByte);         
    #ifdef BLUETOOTH_SERIAL
      if (SerialBT.connected) {
        SerialBT.write(inByte);
      }
    #endif
  }
  #endif
}

void mp3_command(int8_t command, int16_t dat1, int16_t dat2) {
  int8_t frame[8] = { 0 };
  frame[0] = 0x7e;                // starting byte
  frame[1] = 0xff;                // version
  frame[2] = 0x06;                // the number of bytes of the command without starting byte and ending byte
  frame[3] = command;             //
  frame[4] = 0x00;                // 0x00 = no feedback, 0x01 = feedback
  frame[5] = (int8_t)(dat1);      // data high byte
  frame[6] = (int8_t)(dat2);      // data low byte
  frame[7] = 0xef;                // ending byte
  for (uint8_t i = 0; i < 8; i++) {
    MP3.write(frame[i]);
  }
}

#pragma endregion