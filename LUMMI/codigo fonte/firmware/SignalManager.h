// Responsavel exclusivamente pelos LEDs e pelo buzzer.

#pragma once
#include <Arduino.h>
#include "TimerManager.h"

class SignalManager {
public:
  void begin();
  void focusStarted();
  void breakStarted();
  void paused();
  void resumed(TimerPhase phase);
  void cycleCompleted();
  void reset();
  void update(uint32_t now);

private:
  uint8_t pendingBeep_ = 0;
  uint32_t nextBeepAt_ = 0;
  bool waitingSecondBeep_ = false;

  void allLedsOff();
  void shortBeep();
  void startDoubleBeep(uint32_t now);
};
