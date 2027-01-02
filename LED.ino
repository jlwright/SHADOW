// =======================================================================================
//          Flash Coin Slot LED Function
// =======================================================================================
int COIN_SLOT_LED_PINS[] = { 47, 48, 49 };
long nextCoinSlotLedFlash[numberOfCoinSlotLEDs];
int coinSlotLedState[numberOfCoinSlotLEDs];

void flashCoinSlotLEDs() {
  for(int i = 0; i<numberOfCoinSlotLEDs; i++) {
    if(millis() > nextCoinSlotLedFlash[i]) {
      if(coinSlotLedState[i] == LOW) {
        coinSlotLedState[i] = HIGH; 
      } else {
        coinSlotLedState[i] = LOW;
      }
      digitalWrite(COIN_SLOT_LED_PINS[i],coinSlotLedState[i]);
      nextCoinSlotLedFlash[i] = millis()+random(100, 1000) ; // next toggle random time
    } 
  }
}