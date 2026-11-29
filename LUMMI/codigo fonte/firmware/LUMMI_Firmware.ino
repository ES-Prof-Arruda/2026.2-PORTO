#include <Arduino.h>
#include <soc/soc.h>
#include <soc/rtc_cntl_reg.h>

#include "ProjectConfig.h"
#include "ButtonManager.h"
#include "DisplayManager.h"
#include "MenuManager.h"
#include "TimerManager.h"
#include "SignalManager.h"
#include "LummiWiFiManager.h"
#include "LummiHttpServer.h"
#include "SimonSaysManager.h"

ButtonManager buttons;
DisplayManager display;
MenuManager menu;
TimerManager timer;
SignalManager signals;
LummiWiFiManager wifi;
LummiHttpServer httpServer;
SimonSaysManager simon;

void setup() {

#if defined(RTC_CNTL_BROWN_OUT_REG)
  WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0);
#endif

  Serial.begin(ProjectConfig::SERIAL_BAUD);

#if defined(RTC_CNTL_BROWN_OUT_REG)
  Serial.println("[AVISO] Detector de Brownout DESATIVADO nesta build experimental.");
#else
  Serial.println("[AVISO] Registrador de Brownout nao encontrado nesta placa/core.");
#endif

  wifi.begin();

  buttons.begin();
  display.begin();
  timer.begin();
  signals.begin();
  simon.begin();
  menu.begin();

  if (wifi.isActive()) {

    httpServer.begin(
      timer,
      simon,
      wifi,
      menu,
      signals
    );

  } else {
    Serial.println("[HTTP] Servidor nao iniciado: Access Point inativo.");
  }
}

void loop() {

  const uint32_t now = millis();

  buttons.update(now);

  menu.update(
    buttons,
    display,
    timer,
    signals,
    simon,
    now
  );

  httpServer.handleClient();
}