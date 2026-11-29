#pragma once
#include <Arduino.h>
#include "TimerManager.h"

class DisplayManager {
public:
  bool begin();
  void showMenu(const char* const* items, uint8_t count, uint8_t selected);
  void showMessage(const char* title, const char* message);
  void showFeedback(const char* message);
  void showTimer(TimerState state, uint32_t remainingSeconds, uint16_t interruptions);
  void showSimonDifficulty(uint8_t selected);
  void showSimonStatus(bool waitingInput, uint16_t score, uint16_t sequenceLength);
  void showSimonGameOver(uint16_t score, uint16_t highScore);
  bool isAvailable() const { return available_; }

private:
  bool available_ = false;
  uint8_t lastSelected_ = 255;
  uint8_t lastCount_ = 0;
  int8_t lastScreen_ = -1;
};
