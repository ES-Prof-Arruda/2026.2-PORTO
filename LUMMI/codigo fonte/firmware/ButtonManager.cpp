#include "ButtonManager.h"
#include "ProjectConfig.h"

void ButtonManager::begin() {
  const uint8_t pins[3] = {
    ProjectConfig::BUTTON_B1,
    ProjectConfig::BUTTON_B2,
    ProjectConfig::BUTTON_B3
  };

  for (uint8_t i = 0; i < 3; ++i) {
    pinMode(pins[i], INPUT_PULLUP);
    const bool pressed = (digitalRead(pins[i]) == LOW);
    states_[i] = {pins[i], pressed, pressed, false, millis(), millis()};
  }
}

void ButtonManager::update(uint32_t now) {
  for (uint8_t i = 0; i < 3; ++i) updateOne(i, now);
}

void ButtonManager::setLongPressEnabled(bool enabled) {
  if (longPressEnabled_ == enabled) {
    return;
  }

  longPressEnabled_ = enabled;

  // Evita que uma pressao longa iniciada em outro modo suprima o Click ao entrar no Simon, ou seja disparada imediatamente ao sair dele.
  ButtonState& b2 = states_[static_cast<uint8_t>(ButtonId::B2)];
  if (b2.stablePressed) {
    b2.longPressSent = false;
    b2.pressedAt = millis();
  }
}

void ButtonManager::updateOne(uint8_t index, uint32_t now) {
  ButtonState& state = states_[index];
  const bool rawPressed = (digitalRead(state.pin) == LOW);

  if (rawPressed != state.rawPressed) {
    state.rawPressed = rawPressed;
    state.lastRawChange = now;
  }

  if (state.rawPressed != state.stablePressed &&
      (uint32_t)(now - state.lastRawChange) >= ProjectConfig::BUTTON_DEBOUNCE_MS) {
    state.stablePressed = state.rawPressed;

    if (state.stablePressed) {
      state.pressedAt = now;
      state.longPressSent = false;
      enqueue(static_cast<ButtonId>(index), ButtonEventType::Press);
    } else if (!state.longPressSent) {
      // Clique e emitido na soltura para distinguir clique curto de pressao longa.
      enqueue(static_cast<ButtonId>(index), ButtonEventType::Click);
    }
  }

  // Somente B2 possui acao de pressao longa nesta etapa.
  if (longPressEnabled_ &&
      index == static_cast<uint8_t>(ButtonId::B2) &&
      state.stablePressed && !state.longPressSent &&
      (uint32_t)(now - state.pressedAt) >= ProjectConfig::BUTTON_LONG_PRESS_MS) {
    state.longPressSent = true;
    enqueue(ButtonId::B2, ButtonEventType::LongPress);
  }
}

void ButtonManager::enqueue(ButtonId id, ButtonEventType type) {
  const uint8_t next = (uint8_t)((queueHead_ + 1) % 8);
  if (next == queueTail_) return;
  queue_[queueHead_] = {id, type};
  queueHead_ = next;
}

bool ButtonManager::nextEvent(ButtonEvent& event) {
  if (queueTail_ == queueHead_) return false;
  event = queue_[queueTail_];
  queueTail_ = (uint8_t)((queueTail_ + 1) % 8);
  return true;
}
