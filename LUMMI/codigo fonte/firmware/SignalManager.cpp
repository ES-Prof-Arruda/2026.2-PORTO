#include "SignalManager.h"
#include "ProjectConfig.h"

namespace {
  constexpr uint16_t BEEP_FREQUENCY_HZ = 2000;
  constexpr uint16_t BEEP_DURATION_MS = 500;
  // Duplo beep: cada tom dura 150 ms e ha 180 ms de silencio entre o fim do
  // primeiro e o inicio do segundo.
  constexpr uint16_t DOUBLE_BEEP_TONE_MS = 150;
  constexpr uint16_t DOUBLE_BEEP_GAP_MS = 180;
}

void SignalManager::begin() {
  pinMode(ProjectConfig::LED_RED, OUTPUT);
  pinMode(ProjectConfig::LED_GREEN, OUTPUT);
  pinMode(ProjectConfig::LED_YELLOW, OUTPUT);
  pinMode(ProjectConfig::BUZZER, OUTPUT);
  allLedsOff();
  noTone(ProjectConfig::BUZZER);
}

void SignalManager::allLedsOff() {
  digitalWrite(ProjectConfig::LED_RED, LOW);
  digitalWrite(ProjectConfig::LED_GREEN, LOW);
  digitalWrite(ProjectConfig::LED_YELLOW, LOW);
}

void SignalManager::shortBeep() {
  Serial.println("SIGNAL: beep solicitado");
  tone(ProjectConfig::BUZZER, BEEP_FREQUENCY_HZ, BEEP_DURATION_MS);
}

void SignalManager::focusStarted() {
  allLedsOff();
  digitalWrite(ProjectConfig::LED_RED, HIGH);
  shortBeep();
}

void SignalManager::breakStarted() {
  allLedsOff();
  digitalWrite(ProjectConfig::LED_GREEN, HIGH);
  shortBeep();
}

void SignalManager::paused() {
  allLedsOff();
  digitalWrite(ProjectConfig::LED_YELLOW, HIGH);
  shortBeep();
}

void SignalManager::resumed(TimerPhase phase) {
  allLedsOff();
  digitalWrite(phase == TimerPhase::Focus ? ProjectConfig::LED_RED : ProjectConfig::LED_GREEN, HIGH);
}

void SignalManager::startDoubleBeep(uint32_t now) {
  tone(ProjectConfig::BUZZER, BEEP_FREQUENCY_HZ, DOUBLE_BEEP_TONE_MS);
  waitingSecondBeep_ = true;
  // O segundo tom comeca depois do primeiro terminar, mais o intervalo de silencio.
  nextBeepAt_ = now + DOUBLE_BEEP_TONE_MS + DOUBLE_BEEP_GAP_MS;
}

void SignalManager::cycleCompleted() {
  allLedsOff();
  startDoubleBeep(millis());
}

void SignalManager::reset() {
  allLedsOff();
  waitingSecondBeep_ = false;
  noTone(ProjectConfig::BUZZER);
}

void SignalManager::update(uint32_t now) {
  if (waitingSecondBeep_ && (int32_t)(now - nextBeepAt_) >= 0) {
    waitingSecondBeep_ = false;
    tone(ProjectConfig::BUZZER, BEEP_FREQUENCY_HZ, DOUBLE_BEEP_TONE_MS);
  }
}