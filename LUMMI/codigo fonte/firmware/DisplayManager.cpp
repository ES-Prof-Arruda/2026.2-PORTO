#include "DisplayManager.h"
#include "ProjectConfig.h"
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

namespace {
  Adafruit_SSD1306 oled(
    ProjectConfig::OLED_WIDTH,
    ProjectConfig::OLED_HEIGHT,
    &Wire,
    ProjectConfig::OLED_RESET
  );
}

bool DisplayManager::begin() {
  Wire.begin(ProjectConfig::OLED_SDA, ProjectConfig::OLED_SCL);
  if (!oled.begin(SSD1306_SWITCHCAPVCC, ProjectConfig::OLED_I2C_ADDRESS)) {
    available_ = false;
    Serial.println("[OLED] Inicializacao falhou. Verifique controlador, endereco e ligacoes.");
    return false;
  }

  available_ = true;
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.println("LUMMI");
  oled.println("Firmware modular");
  oled.println("Inicializado");
  oled.display();
  return true;
}

void DisplayManager::showMenu(const char* const* items, uint8_t count, uint8_t selected) {
  if (!available_) return;
  if (lastScreen_ == 0 && lastSelected_ == selected && lastCount_ == count) return;

  lastScreen_ = 0;
  lastSelected_ = selected;
  lastCount_ = count;
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.println("LUMMI - MENU");
  oled.drawFastHLine(0, 12, ProjectConfig::OLED_WIDTH, SSD1306_WHITE);

  for (uint8_t i = 0; i < count; ++i) {
    const int16_t y = 17 + (int16_t)i * 11;
    if (i == selected) {
      oled.fillRect(0, y - 1, ProjectConfig::OLED_WIDTH, 10, SSD1306_WHITE);
      oled.setTextColor(SSD1306_BLACK);
    } else {
      oled.setTextColor(SSD1306_WHITE);
    }
    oled.setCursor(4, y);
    oled.print(items[i]);
  }
  oled.setTextColor(SSD1306_WHITE);
  oled.drawFastHLine(0, 54, ProjectConfig::OLED_WIDTH, SSD1306_WHITE);
  oled.setCursor(0, 56);
  oled.print("B1:abrir B2/B3:mover");
  oled.display();
}

void DisplayManager::showMessage(const char* title, const char* message) {
  if (!available_) return;
  lastScreen_ = 1;
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.println(title);
  oled.drawFastHLine(0, 12, ProjectConfig::OLED_WIDTH, SSD1306_WHITE);
  oled.setCursor(0, 25);
  oled.println(message);
  oled.setCursor(0, 56);
  oled.print("B3: voltar ao menu");
  oled.display();
}

void DisplayManager::showFeedback(const char* message) {
  if (!available_) return;
  lastScreen_ = 3;
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.println("LUMMI");
  oled.drawFastHLine(0, 14, ProjectConfig::OLED_WIDTH, SSD1306_WHITE);
  oled.setTextSize(2);
  oled.setCursor(0, 27);
  oled.println(message);
  oled.display();
}

void DisplayManager::showTimer(TimerState state, uint32_t remainingSeconds,
                               uint16_t interruptions) {
  if (!available_) return;
  lastScreen_ = 2;
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.print("LUMMI - ");
  oled.print(state == TimerState::Break ? "DESCANSO" : "FOCO");
  oled.drawFastHLine(0, 10, ProjectConfig::OLED_WIDTH, SSD1306_WHITE);

  oled.setCursor(0, 12);
  oled.print(state == TimerState::Break ? "TEMPO DE DESCANSO" : "TEMPO DE FOCO");

  oled.setTextSize(2);
  oled.setCursor(20, 21);
  const uint32_t minutes = remainingSeconds / 60UL;
  const uint32_t seconds = remainingSeconds % 60UL;
  if (minutes < 10) oled.print("0");
  oled.print(minutes);
  oled.print(":");
  if (seconds < 10) oled.print("0");
  oled.print(seconds);

  oled.setTextSize(1);
  oled.setCursor(0, 39);
  switch (state) {
    case TimerState::Idle: oled.print("PRONTO PARA COMECAR"); break;
    case TimerState::Focus: oled.print("FOCO EM ANDAMENTO"); break;
    case TimerState::Break: oled.print("MOMENTO DE DESCANSO"); break;
    case TimerState::Paused: oled.print("SESSAO PAUSADA"); break;
  }

  oled.setCursor(0, 48);
  oled.print("Interrupcoes: ");
  oled.print(interruptions);

  oled.setCursor(0, 56);
  if (state == TimerState::Idle) {
    oled.print("B1:inicia B3:menu");
  } else if (state == TimerState::Focus) {
    oled.print("B1:pausa B2:canc");
  } else if (state == TimerState::Paused) {
    oled.print("B1:retoma B2:canc");
  } else {
    oled.print("B1:pausa B2:canc");
  }
  oled.display();
}

void DisplayManager::showSimonDifficulty(uint8_t selected) {
  if (!available_) return;
  static const char* const options[] = {"Facil", "Normal", "Dificil"};
  if (selected > 2) selected = 1;

  lastScreen_ = 4;
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.println("SIMON SAYS");
  oled.drawFastHLine(0, 12, ProjectConfig::OLED_WIDTH, SSD1306_WHITE);
  oled.setCursor(0, 17);
  oled.println("Escolha a dificuldade:");

  for (uint8_t i = 0; i < 3; ++i) {
    const int16_t y = 29 + (int16_t)i * 10;
    if (i == selected) {
      oled.fillRect(0, y - 1, ProjectConfig::OLED_WIDTH, 10, SSD1306_WHITE);
      oled.setTextColor(SSD1306_BLACK);
    } else {
      oled.setTextColor(SSD1306_WHITE);
    }
    oled.setCursor(5, y);
    oled.print(options[i]);
  }

  oled.setTextColor(SSD1306_WHITE);
  oled.setCursor(0, 55);
  oled.print("B1:confirmar B2/B3:mover");
  oled.display();
}

void DisplayManager::showSimonStatus(bool waitingInput, uint16_t score,
                                     uint16_t sequenceLength) {
  if (!available_) return;
  lastScreen_ = 5;
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setCursor(0, 0);
  oled.println("SIMON SAYS");
  oled.drawFastHLine(0, 12, ProjectConfig::OLED_WIDTH, SSD1306_WHITE);

  oled.setTextSize(2);
  oled.setCursor(0, 18);
  oled.println(waitingInput ? "SUA VEZ!" : "MEMORIZE!");
  oled.setTextSize(1);
  oled.setCursor(0, 43);
  oled.print(waitingInput ? "Repita a sequencia" : "Observe os LEDs");
  oled.setCursor(0, 54);
  oled.print("Pontos:");
  oled.print(score);
  oled.print("  Rodada:");
  oled.print(sequenceLength);
  oled.display();
}

void DisplayManager::showSimonGameOver(uint16_t score, uint16_t highScore) {
  if (!available_) return;
  lastScreen_ = 6;
  oled.clearDisplay();
  oled.setTextSize(2);
  oled.setCursor(0, 0);
  oled.println("GAME OVER");
  oled.drawFastHLine(0, 20, ProjectConfig::OLED_WIDTH, SSD1306_WHITE);
  oled.setTextSize(1);
  oled.setCursor(0, 26);
  oled.print("Pontuacao: ");
  oled.println(score);
  oled.setCursor(0, 37);
  oled.print("Recorde: ");
  oled.println(highScore);
  oled.setCursor(0, 54);
  oled.print("B2:REPETIR  B3:MENU");
  oled.display();
}
