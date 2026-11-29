#pragma once
#include <Arduino.h>
#include <WebServer.h>
#include "MenuManager.h"
#include "SignalManager.h"
#include "TimerManager.h"
#include "SimonSaysManager.h"
#include "LummiWiFiManager.h"
#include "ProjectConfig.h"

class LummiHttpServer {
public:
  void begin(
    TimerManager& timer,
    SimonSaysManager& simon,
    const LummiWiFiManager& wifi,
    MenuManager& menu,
    SignalManager& signals
  );

  void handleClient();

  bool isRunning() const {
    return running_;
  }

private:
  WebServer server_{ProjectConfig::HTTP_PORT};

  TimerManager* timer_ = nullptr;
  SimonSaysManager* simon_ = nullptr;

  const LummiWiFiManager* wifi_ = nullptr;

  MenuManager* menu_ = nullptr;
  SignalManager* signals_ = nullptr;

  bool running_ = false;

  void handleStatus();
  void handleGetConfig();
  void handlePostConfig();

  void handleTimerStart();
  void handleTimerCancel();
  void handleTimerAddTime();

  void handleSimonStatus();
  void handleSimonConfig();
  void handleSimonStart();

  void handleNotFound();

  void sendJson(
    int code,
    const char* json
  );

  void sendError(
    int code,
    const char* errorCode,
    const char* message
  );
};
