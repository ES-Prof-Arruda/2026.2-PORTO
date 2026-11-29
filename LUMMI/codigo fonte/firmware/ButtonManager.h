#pragma once
#include <Arduino.h>

enum class ButtonId : uint8_t { B1 = 0, B2 = 1, B3 = 2 };
enum class ButtonEventType : uint8_t { None, Press, Click, LongPress };

struct ButtonEvent {
  ButtonId button;
  ButtonEventType type;
};

class ButtonManager {
public:
  void begin();
  void update(uint32_t now);
  void setLongPressEnabled(bool enabled);
  bool nextEvent(ButtonEvent& event);

private:
  struct ButtonState {
    uint8_t pin;
    bool rawPressed;
    bool stablePressed;
    bool longPressSent;
    uint32_t lastRawChange;
    uint32_t pressedAt;
  };

  ButtonState states_[3];
  ButtonEvent queue_[8];
  bool longPressEnabled_ = true;
  uint8_t queueHead_ = 0;
  uint8_t queueTail_ = 0;

  void enqueue(ButtonId id, ButtonEventType type);
  void updateOne(uint8_t index, uint32_t now);
};
