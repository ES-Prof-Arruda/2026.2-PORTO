#include "MenuManager.h"
#include "DisplayManager.h"
#include "SignalManager.h"
#include "ProjectConfig.h"
#include "SimonSaysManager.h"

const char* const MenuManager::items_[MenuManager::ITEM_COUNT] = {
  "Foco",
  "Simon Says"
};

const char* const MenuManager::difficulties_[3] = {
  "Facil",
  "Normal",
  "Dificil"
};

void MenuManager::begin() {
  selected_ = 0;
  focusScreenOpen_ = false;
  simonDifficultyOpen_ = false;
  simonGameScreenOpen_ = false;
  simonGameOverOpen_ = false;
  selectedDifficulty_ = 1;
  lastRender_ = 0;
  lastRenderedSecond_ = 0xFFFFFFFFUL;
  feedbackUntil_ = 0;
  feedbackMessage_ = nullptr;
  showBreakFollowup_ = false;
  lastSimonState_ = 255;
  lastSimonScore_ = 0;
  lastSimonSequenceLength_ = 0;
}

void MenuManager::showFeedback(const char* message, uint32_t now) {
  feedbackMessage_ = message;
  feedbackUntil_ = now + ProjectConfig::FEEDBACK_MESSAGE_MS;
  showBreakFollowup_ = false;
  lastRender_ = 0;
}

void MenuManager::applyTransition(TimerState from, TimerState to, bool endedByTimer,
                                  SignalManager& signals, uint32_t now) {
  if (from == TimerState::Idle && to == TimerState::Focus) {
    feedbackMessage_ = nullptr;
    showBreakFollowup_ = false;
    signals.reset();
    signals.focusStarted();
  } else if (from == TimerState::Focus && to == TimerState::Paused) {
    signals.paused();
  } else if (from == TimerState::Break && to == TimerState::Paused) {
    signals.paused();
  } else if (from == TimerState::Paused && to == TimerState::Focus) {
    signals.resumed(TimerPhase::Focus);
    showFeedback("Vamos continuar!", now);
  } else if (from == TimerState::Paused && to == TimerState::Break) {
    signals.resumed(TimerPhase::Break);
    showFeedback("Vamos continuar!", now);
  } else if (from == TimerState::Focus && to == TimerState::Break) {
    signals.breakStarted();
    showFeedback("Hora de descansar", now);
    feedbackMessage_ = "Parabens!";
    feedbackUntil_ = now + 900UL;
    showBreakFollowup_ = true;
  } else if (from == TimerState::Break && to == TimerState::Idle) {
    if (endedByTimer) {
      signals.cycleCompleted();
      showFeedback("Bom trabalho!", now);
    } else {
      feedbackMessage_ = nullptr;
      showBreakFollowup_ = false;
      signals.reset();
    }
  } else if (to == TimerState::Idle) {
    signals.reset();
  }
}

void MenuManager::update(ButtonManager& buttons, DisplayManager& display,
                         TimerManager& timer, SignalManager& signals,
                         SimonSaysManager& simon, uint32_t now) {
  bool changed = false;

  const TimerState stateBeforeTimer = timer.state();
  timer.update(now);
  const TimerState stateAfterTimer = timer.state();
  if (stateBeforeTimer != stateAfterTimer) {
    applyTransition(stateBeforeTimer, stateAfterTimer, true, signals, now);
    changed = true;
  }

  if (simon.isRunning() && !simonGameScreenOpen_) {
    simonDifficultyOpen_ = false;
    simonGameOverOpen_ = false;
    simonGameScreenOpen_ = true;
    changed = true;
  }
  // B2 volta a ser um botao comum durante a partida e na tela de fim de jogo (onde tambem pode ser usado para reiniciar).
  buttons.setLongPressEnabled(
    !(simon.isRunning() || simonGameScreenOpen_ || simonGameOverOpen_)
  );

  const bool gameWasActive = simon.isRunning();
  ButtonEvent event;

  while (buttons.nextEvent(event)) {
    if (gameWasActive || simonGameScreenOpen_) {
      simon.handleButton(event, now);
      continue;
    }

    if (simonGameOverOpen_) {
      if (event.type == ButtonEventType::Click && event.button == ButtonId::B2) {
        simonGameOverOpen_ = false;
        simonGameScreenOpen_ = simon.start(now);
        buttons.setLongPressEnabled(!simonGameScreenOpen_);
        changed = true;
      } else if (event.type == ButtonEventType::Click && event.button == ButtonId::B3) {
        simonGameOverOpen_ = false;
        simonGameScreenOpen_ = false;
        buttons.setLongPressEnabled(true);
        selected_ = 1;
        changed = true;
      }
      continue;
    }

    if (simonDifficultyOpen_) {
      if (event.type != ButtonEventType::Click) continue;

      if (event.button == ButtonId::B2) {
        selectedDifficulty_ = (uint8_t)((selectedDifficulty_ + 1) % 3);
        changed = true;
      } else if (event.button == ButtonId::B3) {
        selectedDifficulty_ = (uint8_t)((selectedDifficulty_ + 2) % 3);
        changed = true;
      } else if (event.button == ButtonId::B1) {
        const char* difficulty = selectedDifficulty_ == 0 ? "easy" :
                                 selectedDifficulty_ == 1 ? "normal" : "hard";
        if (timer.state() != TimerState::Idle) {
          showFeedback("Finalize o foco primeiro", now);
        } else if (simon.setDifficulty(difficulty) && simon.start(now)) {
          simonDifficultyOpen_ = false;
          simonGameScreenOpen_ = true;
          buttons.setLongPressEnabled(false);
          lastSimonState_ = 255;
          changed = true;
        }
      }
      continue;
    }

    if (focusScreenOpen_) {
      if (event.button == ButtonId::B1 && event.type == ButtonEventType::Click) {
        timer.startOrPause(now);
        changed = true;
      } else if (event.button == ButtonId::B2 && event.type == ButtonEventType::LongPress &&
                 timer.state() != TimerState::Idle) {
        timer.reset();
        signals.reset();
        feedbackMessage_ = nullptr;
        changed = true;
      } else if (event.button == ButtonId::B3 && event.type == ButtonEventType::Click &&
                 timer.isRunningFocus()) {
        timer.registerInterruption();
        changed = true;
      } else if (event.button == ButtonId::B3 && event.type == ButtonEventType::Click &&
                 timer.state() == TimerState::Idle) {
        focusScreenOpen_ = false;
        changed = true;
      }
      continue;
    }

    if (event.type != ButtonEventType::Click) continue;
    if (event.button == ButtonId::B2) {
      selected_ = (uint8_t)((selected_ + 1) % ITEM_COUNT);
      changed = true;
    } else if (event.button == ButtonId::B3) {
      selected_ = (uint8_t)((selected_ + ITEM_COUNT - 1) % ITEM_COUNT);
      changed = true;
    } else if (event.button == ButtonId::B1) {
      if (selected_ == 0) {
        focusScreenOpen_ = true;
        timer.reset();
      } else {
        simonDifficultyOpen_ = true;
      }
      changed = true;
    }
  }

  const TimerState currentState = timer.state();
  if (stateAfterTimer != currentState) {
    applyTransition(stateAfterTimer, currentState, false, signals, now);
    changed = true;
  }

  signals.update(now);
  const SimonState previousSimonState = simon.state();
  simon.update(now);

  if (simonGameScreenOpen_ && simon.state() == SimonState::GameOver) {
    simonGameScreenOpen_ = false;
    simonGameOverOpen_ = true;
    buttons.setLongPressEnabled(false);
    changed = true;
  }

  if (feedbackMessage_ != nullptr && (int32_t)(now - feedbackUntil_) < 0) {
    if (lastRender_ == 0 || (uint32_t)(now - lastRender_) >= 150UL) {
      display.showFeedback(feedbackMessage_);
      lastRender_ = now;
    }
    return;
  }

  if (feedbackMessage_ != nullptr && (int32_t)(now - feedbackUntil_) >= 0) {
    if (showBreakFollowup_) {
      showBreakFollowup_ = false;
      showFeedback("Hora de descansar", now);
      display.showFeedback(feedbackMessage_);
      lastRender_ = now;
      return;
    }
    feedbackMessage_ = nullptr;
  }

  if (simonDifficultyOpen_) {
    if (changed || (uint32_t)(now - lastRender_) >= 1000UL) {
      display.showSimonDifficulty(selectedDifficulty_);
      lastRender_ = now;
    }
  } else if (simonGameScreenOpen_) {
    const uint8_t stateValue = (uint8_t)simon.state();
    if (changed || stateValue != lastSimonState_ ||
        simon.score() != lastSimonScore_ ||
        simon.sequenceLength() != lastSimonSequenceLength_ ||
        previousSimonState != simon.state()) {
      display.showSimonStatus(
        simon.state() == SimonState::WaitingInput,
        simon.score(),
        simon.sequenceLength()
      );
      lastSimonState_ = stateValue;
      lastSimonScore_ = simon.score();
      lastSimonSequenceLength_ = simon.sequenceLength();
      lastRender_ = now;
    }
  } else if (simonGameOverOpen_) {
    if (changed || (uint32_t)(now - lastRender_) >= 1000UL) {
      display.showSimonGameOver(simon.score(), simon.highScore());
      lastRender_ = now;
    }
  } else if (focusScreenOpen_) {
    const uint32_t second = timer.remainingSeconds(now);
    if (changed || second != lastRenderedSecond_ ||
        (uint32_t)(now - lastRender_) >= 1000UL) {
      renderFocus(display, timer, now);
      lastRenderedSecond_ = second;
      lastRender_ = now;
    }
  } else if (changed || (uint32_t)(now - lastRender_) >= 1000UL) {
    renderMenu(display);
    lastRender_ = now;
  }
}

void MenuManager::renderMenu(DisplayManager& display) {
  display.showMenu(items_, ITEM_COUNT, selected_);
}

void MenuManager::renderFocus(DisplayManager& display, TimerManager& timer, uint32_t now) {
  display.showTimer(timer.state(), timer.remainingSeconds(now), timer.interruptions());
}

StartResult MenuManager::startFocusRemotely(
  TimerManager& timer,
  SignalManager& signals,
  uint32_t now
) {
  const TimerState before = timer.state();
  const StartResult result = timer.startFocus(now);

  if (result != StartResult::Accepted) {
    return result;
  }

  applyTransition(before, timer.state(), false, signals, now);

  focusScreenOpen_ = true;

  lastRenderedSecond_ = 0xFFFFFFFFUL;
  lastRender_ = 0;

  return result;
}

bool MenuManager::isSimonActive(
  const SimonSaysManager& simon
) const {
  return simon.isRunning() ||
         simonDifficultyOpen_ ||
         simonGameScreenOpen_ ||
         simonGameOverOpen_;
}
