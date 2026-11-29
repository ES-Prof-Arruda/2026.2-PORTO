#include "SimonSaysManager.h"
#include "ProjectConfig.h"

#include <Preferences.h>
#include <esp_system.h>
#include <cstring>

namespace {
  Preferences simonPreferences;
}

void SimonSaysManager::begin() {
  pinMode(ProjectConfig::LED_RED, OUTPUT);
  pinMode(ProjectConfig::LED_YELLOW, OUTPUT);
  pinMode(ProjectConfig::LED_GREEN, OUTPUT);

  allLedsOff();

  if (!preferencesReady_) {
    preferencesReady_ = simonPreferences.begin("lummi-simon", false);
  }

  if (preferencesReady_) {
    highScore_ = simonPreferences.getUShort("highScore", 0);
  }

  state_ = SimonState::Idle;
  score_ = 0;
  sequenceLength_ = 0;
  inputIndex_ = 0;
  playbackIndex_ = 0;

  ledIsOn_ = false;
  feedbackPending_ = false;
  for (uint8_t i = 0; i < 3; ++i) ignoreClickUntilRelease_[i] = false;
}

bool SimonSaysManager::setDifficulty(const char* difficulty) {
  if (isRunning() || difficulty == nullptr) {
    return false;
  }

  if (strcmp(difficulty, "easy") == 0) {
    difficulty_ = SimonDifficulty::Easy;
  }
  else if (strcmp(difficulty, "normal") == 0) {
    difficulty_ = SimonDifficulty::Normal;
  }
  else if (strcmp(difficulty, "hard") == 0) {
    difficulty_ = SimonDifficulty::Hard;
  }
  else {
    return false;
  }

  return true;
}

uint16_t SimonSaysManager::initialLength() const {
  switch (difficulty_) {
    case SimonDifficulty::Easy:
      return 2;

    case SimonDifficulty::Normal:
      return 3;

    case SimonDifficulty::Hard:
      return 4;
  }

  return 3;
}

uint16_t SimonSaysManager::stepDurationMs() const {
  uint16_t baseDuration;

  switch (difficulty_) {
    case SimonDifficulty::Easy:
      baseDuration = 1200;
      break;

    case SimonDifficulty::Normal:
      baseDuration = 850;
      break;

    case SimonDifficulty::Hard:
      baseDuration = 600;
      break;

    default:
      baseDuration = 850;
      break;
  }

  // A velocidade aumenta a cada rodada concluída.
  const uint32_t reduction =
    (uint32_t)score_ * SPEED_INCREASE_MS;

  if (reduction >= baseDuration ||
      baseDuration - reduction < MIN_STEP_DURATION_MS) {
    return MIN_STEP_DURATION_MS;
  }

  return baseDuration - reduction;
}

const char* SimonSaysManager::difficultyName() const {
  switch (difficulty_) {
    case SimonDifficulty::Easy:
      return "easy";

    case SimonDifficulty::Normal:
      return "normal";

    case SimonDifficulty::Hard:
      return "hard";
  }

  return "normal";
}

const char* SimonSaysManager::stateName() const {
  switch (state_) {
    case SimonState::Idle:
      return "idle";

    case SimonState::ShowingSequence:
      return "showing_sequence";

    case SimonState::PauseBeforeInput:
      return "pause_before_input";

    case SimonState::WaitingInput:
      return "waiting_input";

    case SimonState::RoundTransition:
      return "round_transition";

    case SimonState::GameOver:
      return "game_over";
  }

  return "idle";
}

bool SimonSaysManager::isRunning() const {
  return state_ == SimonState::ShowingSequence ||
         state_ == SimonState::PauseBeforeInput ||
         state_ == SimonState::WaitingInput ||
         state_ == SimonState::RoundTransition;
}

bool SimonSaysManager::start(uint32_t now) {
  if (isRunning()) {
    return false;
  }

  allLedsOff();

  score_ = 0;
  sequenceLength_ = 0;
  inputIndex_ = 0;
  playbackIndex_ = 0;

  feedbackPending_ = false;
  ledIsOn_ = false;
  for (uint8_t i = 0; i < 3; ++i) ignoreClickUntilRelease_[i] = false;

  const uint16_t firstRoundLength = initialLength();

  for (uint16_t i = 0; i < firstRoundLength; i++) {
    appendRandomColor();
  }

  beginSequencePlayback(now);

  return true;
}

void SimonSaysManager::appendRandomColor() {
  if (sequenceLength_ >= MAX_SEQUENCE) {
    return;
  }

  // 0 = vermelho, 1 = amarelo, 2 = verde.
  sequence_[sequenceLength_] =
    (uint8_t)(esp_random() % 3U);

  sequenceLength_++;
}

void SimonSaysManager::showColor(uint8_t color) {
  allLedsOff();

  if (color == 0) {
    digitalWrite(ProjectConfig::LED_RED, HIGH);
  }
  else if (color == 1) {
    digitalWrite(ProjectConfig::LED_YELLOW, HIGH);
  }
  else if (color == 2) {
    digitalWrite(ProjectConfig::LED_GREEN, HIGH);
  }
}

void SimonSaysManager::allLedsOff() {
  digitalWrite(ProjectConfig::LED_RED, LOW);
  digitalWrite(ProjectConfig::LED_YELLOW, LOW);
  digitalWrite(ProjectConfig::LED_GREEN, LOW);
}

void SimonSaysManager::beginSequencePlayback(uint32_t now) {
  if (sequenceLength_ == 0) {
    finishGame();
    return;
  }

  state_ = SimonState::ShowingSequence;

  playbackIndex_ = 0;
  inputIndex_ = 0;

  feedbackPending_ = false;

  ledIsOn_ = true;

  showColor(sequence_[playbackIndex_]);

  nextStepAt_ = now + LED_ON_MS;
}

void SimonSaysManager::update(uint32_t now) {
  if (feedbackPending_ &&
      (int32_t)(now - feedbackOffAt_) >= 0) {
    feedbackPending_ = false;
    allLedsOff();

    if (state_ == SimonState::RoundTransition) {
      beginSequencePlayback(now);
      return;
    }
  }

  // Pausa de 1,5 s entre o fim da demonstracao e a vez do jogador.
  if (state_ == SimonState::PauseBeforeInput) {
    if ((int32_t)(now - nextStepAt_) >= 0) {
      state_ = SimonState::WaitingInput;
      inputIndex_ = 0;
    }
    return;
  }

  if (state_ != SimonState::ShowingSequence) {
    return;
  }

  if ((int32_t)(now - nextStepAt_) < 0) {
    return;
  }

  if (ledIsOn_) {
    allLedsOff();

    ledIsOn_ = false;

    const uint16_t duration = stepDurationMs();

    const uint16_t gap =
      duration > LED_ON_MS
        ? duration - LED_ON_MS
        : 50;

    nextStepAt_ = now + gap;

    return;
  }

  playbackIndex_++;

  // A sequência terminou: aguarda a resposta do jogador.
  if (playbackIndex_ >= sequenceLength_) {
    allLedsOff();
    state_ = SimonState::PauseBeforeInput;
    inputIndex_ = 0;
    nextStepAt_ = now + INPUT_START_DELAY_MS;
    return;
  }

  showColor(sequence_[playbackIndex_]);

  ledIsOn_ = true;

  nextStepAt_ = now + LED_ON_MS;
}

void SimonSaysManager::handleButton(
  const ButtonEvent& event,
  uint32_t now
) {
  const uint8_t buttonIndex = static_cast<uint8_t>(event.button);
  if (buttonIndex >= 3) {
    return;
  }

  // resposta e reconhecida no Press (apos o debounce de 40 ms).
  // O Click correspondente a soltura e descartado para evitar duplicidade.
  if (event.type == ButtonEventType::Press) {
    ignoreClickUntilRelease_[buttonIndex] = true;

    // Pressionar durante a demonstracao ou pausa nao vale como resposta.
    if (state_ != SimonState::WaitingInput) {
      return;
    }

    uint8_t pressedColor;
    if (event.button == ButtonId::B1) {
      pressedColor = 0;
    } else if (event.button == ButtonId::B2) {
      pressedColor = 1;
    } else {
      pressedColor = 2;
    }

    feedbackPending_ = false;
    showColor(pressedColor);

    // Resposta incorreta: encerra a partida.
    if (inputIndex_ >= sequenceLength_ ||
        pressedColor != sequence_[inputIndex_]) {
      finishGame();
      return;
    }

    feedbackPending_ = true;
    feedbackOffAt_ = now + FEEDBACK_MS;

    inputIndex_++;

    if (inputIndex_ >= sequenceLength_) {
      score_++;
      updateHighScore();

      if (sequenceLength_ >= MAX_SEQUENCE) {
        finishGame();
        return;
      }

      appendRandomColor();
      state_ = SimonState::RoundTransition;
    }
    return;
  }

  if (event.type == ButtonEventType::Click) {
    if (ignoreClickUntilRelease_[buttonIndex]) {
      ignoreClickUntilRelease_[buttonIndex] = false;
    }
    return;
  }

  // LongPress nao participa do Simon Says. O ButtonManager tambem tem essa emissao desabilitada enquanto a tela do jogo estiver ativa.
}

void SimonSaysManager::finishGame() {
  allLedsOff();

  feedbackPending_ = false;
  ledIsOn_ = false;
  state_ = SimonState::GameOver;

  updateHighScore();
}

void SimonSaysManager::updateHighScore() {
  if (score_ > highScore_) {
    highScore_ = score_;

    if (preferencesReady_) {
      simonPreferences.putUShort("highScore", highScore_);
    }
  }
}
