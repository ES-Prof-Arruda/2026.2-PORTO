
#include "LummiWiFiManager.h"
#include <WiFi.h>
#include "ProjectConfig.h"
#include "ProjectSecrets.h"

bool LummiWiFiManager::begin() {
  active_ = false;

  Serial.println();
  Serial.println("[WiFi] Iniciando modo AP + STA...");

  if (!WiFi.mode(WIFI_AP_STA)) {
    Serial.println("[WiFi] ERRO: nao foi possivel ativar AP + STA.");
    return false;
  }


  const IPAddress localIp(
    ProjectConfig::WIFI_AP_IP[0],
    ProjectConfig::WIFI_AP_IP[1],
    ProjectConfig::WIFI_AP_IP[2],
    ProjectConfig::WIFI_AP_IP[3]
  );

  const IPAddress gateway(
    ProjectConfig::WIFI_AP_GATEWAY[0],
    ProjectConfig::WIFI_AP_GATEWAY[1],
    ProjectConfig::WIFI_AP_GATEWAY[2],
    ProjectConfig::WIFI_AP_GATEWAY[3]
  );

  const IPAddress subnet(
    ProjectConfig::WIFI_AP_SUBNET[0],
    ProjectConfig::WIFI_AP_SUBNET[1],
    ProjectConfig::WIFI_AP_SUBNET[2],
    ProjectConfig::WIFI_AP_SUBNET[3]
  );

  if (!WiFi.softAPConfig(localIp, gateway, subnet)) {
    abortAp("[WiFi] ERRO ao configurar o IP do AP.");
    return false;
  }

  if (!WiFi.softAP(
        ProjectConfig::WIFI_AP_SSID,
        ProjectConfig::WIFI_AP_PASSWORD
      )) {
    abortAp("[WiFi] ERRO ao criar a rede LUMMI.");
    return false;
  }

  active_ = true;

  Serial.println("[WiFi] Rede propria LUMMI ativa.");
  Serial.print("[WiFi] SSID AP: ");
  Serial.println(ProjectConfig::WIFI_AP_SSID);
  Serial.print("[WiFi] IP AP: ");
  Serial.println(WiFi.softAPIP());

  Serial.println("[WiFi] Conectando ao roteador externo...");

  WiFi.begin(
    ProjectSecrets::WIFI_STA_SSID,
    ProjectSecrets::WIFI_STA_PASSWORD
  );

  const unsigned long inicio = millis();
  const unsigned long tempoLimite = 15000;

  while (
    WiFi.status() != WL_CONNECTED &&
    millis() - inicio < tempoLimite
  ) {
    delay(250);
    Serial.print(".");
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("[WiFi] Conectado ao roteador externo!");
    Serial.print("[WiFi] SSID STA: ");
    Serial.println(WiFi.SSID());
    Serial.print("[WiFi] IP STA: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("[WiFi] Nao foi possivel conectar ao roteador.");
    Serial.println("[WiFi] A rede propria LUMMI continua ativa.");
  }

  return active_;
}

void LummiWiFiManager::abortAp(const char* message) {
  Serial.println(message);
  WiFi.softAPdisconnect(true);
  active_ = false;
  Serial.println("[WiFi] Rede propria LUMMI desligada.");
}
