
#pragma once
#include <Arduino.h>
#include <WiFi.h>

class LummiWiFiManager {
public:
 bool begin();

  bool isActive() const { return active_; }

  bool isStaConnected() const {
    return WiFi.status() == WL_CONNECTED;
  }

  String staIP() const {
    return WiFi.localIP().toString();
  }

  String apIP() const {
    return WiFi.softAPIP().toString();
  }

  String staSSID() const {
    return isStaConnected() ? WiFi.SSID() : "";
  }

private:
  bool active_ = false;

  void abortAp(const char* message);
};
