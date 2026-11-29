#pragma once
#include <Arduino.h>
#include "ButtonManager.h"

enum class SimonDifficulty : uint8_t {
  Easy,
  Normal,
  Hard
};

enum class SimonState : uint8_t {
  Idle,
  ShowingSequence,
  PauseBeforeInput,
  WaitingInput,
  RoundTransition,
  GameOver
};

class SimonSaysManager {
public:
  void begin();

  bool setDifficulty(const char* difficulty);
  bool start(uint32_t now);

  void update(uint32_t now);
  void handleButton(const ButtonEvent& event, uint32_t now);

  bool isRunning() const;
  SimonState state() const { return state_; }

  uint16_t score() const { return score_; }
  uint16_t highScore() const { return highScore_; }
  uint16_t sequenceLength() const { return sequenceLength_; }

  const char* difficultyName() const;
  const char* stateName() const;

private:
  static constexpr uint16_t MAX_SEQUENCE = 64;
  static constexpr uint16_t LED_ON_MS = 300;
  static constexpr uint16_t SPEED_INCREASE_MS = 50;
  static constexpr uint16_t MIN_STEP_DURATION_MS = 350;
  static constexpr uint16_t FEEDBACK_MS = 250;
  static constexpr uint16_t INPUT_START_DELAY_MS = 1500;

  SimonDifficulty difficulty_ = SimonDifficulty::Normal;
  SimonState state_ = SimonState::Idle;

  uint8_t sequence_[MAX_SEQUENCE] = {};

  uint16_t sequenceLength_ = 0;
  uint16_t inputIndex_ = 0;
  uint16_t score_ = 0;
  uint16_t highScore_ = 0;

  uint16_t playbackIndex_ = 0;

  uint32_t nextStepAt_ = 0;
  uint32_t feedbackOffAt_ = 0;

  bool ledIsOn_ = false;
  bool feedbackPending_ = false;
  bool preferencesReady_ = false;
  bool ignoreClickUntilRelease_[3] = {false, false, false};

  uint16_t initialLength() const;
  uint16_t stepDurationMs() const;

  void appendRandomColor();
  void showColor(uint8_t color);
  void allLedsOff();

  void beginSequencePlayback(uint32_t now);
  void finishGame();
  void updateHighScore();
};
