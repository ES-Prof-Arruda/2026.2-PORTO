#pragma once
#include <Arduino.h>
#include "ProjectSecrets.h"

namespace ProjectConfig {
  constexpr uint8_t OLED_SDA = 21;
  constexpr uint8_t OLED_SCL = 22;

  constexpr uint8_t BUTTON_B1 = 32;
  constexpr uint8_t BUTTON_B2 = 33;
  constexpr uint8_t BUTTON_B3 = 26;

  constexpr uint8_t LED_RED = 18;
  constexpr uint8_t LED_GREEN = 19;
  constexpr uint8_t LED_YELLOW = 23;
  constexpr uint8_t BUZZER = 4;

  constexpr uint8_t OLED_I2C_ADDRESS = 0x3C;
  constexpr uint8_t OLED_WIDTH = 128;
  constexpr uint8_t OLED_HEIGHT = 64;
  constexpr int8_t OLED_RESET = -1;

  // Limites do temporizador (minutos).
  constexpr uint16_t FOCUS_MIN_MINUTES = 5;
  constexpr uint16_t FOCUS_MAX_MINUTES = 120;
  constexpr uint16_t BREAK_MIN_MINUTES = 1;
  constexpr uint16_t BREAK_MAX_MINUTES = 30;
  constexpr uint8_t DEFAULT_FOCUS_MINUTES = 25;
  constexpr uint8_t DEFAULT_BREAK_MINUTES = 5;

  // Rede propria LUMMI; STA e configurada em ProjectSecrets.h.
  constexpr char WIFI_AP_SSID[] = "LUMMI";
  constexpr const char* WIFI_AP_PASSWORD = ProjectSecrets::WIFI_AP_PASSWORD;
  constexpr uint8_t WIFI_AP_IP[4] = {192, 168, 4, 1};
  constexpr uint8_t WIFI_AP_GATEWAY[4] = {192, 168, 4, 1};
  constexpr uint8_t WIFI_AP_SUBNET[4] = {255, 255, 255, 0};

  constexpr uint16_t HTTP_PORT = 80;
  constexpr size_t HTTP_MAX_BODY_BYTES = 256;

  constexpr uint32_t SERIAL_BAUD = 115200;
  constexpr uint32_t BUTTON_DEBOUNCE_MS = 40;
  constexpr uint32_t BUTTON_LONG_PRESS_MS = 2000;
  constexpr uint32_t DISPLAY_REFRESH_MS = 150;
  constexpr uint32_t FEEDBACK_MESSAGE_MS = 1800;
}
