#include "LummiHttpServer.h"
#include <ArduinoJson.h>
#include <WiFi.h>
#include "ProjectConfig.h"

namespace {

constexpr size_t JSON_OUT_BYTES = 320;

struct ValidationError {
  const char* code;
  const char* message;
};

const char* stateName(TimerState state) {
  switch (state) {
    case TimerState::Idle:
      return "idle";

    case TimerState::Focus:
      return "focus";

    case TimerState::Break:
      return "break";

    case TimerState::Paused:
      return "paused";
  }

  return "unknown";
}

const char* startErrorCode(StartResult result) {
  switch (result) {
    case StartResult::AlreadyRunning:
      return "already_running";

    case StartResult::BreakActive:
      return "break_active";

    case StartResult::Paused:
      return "paused";

    case StartResult::Accepted:
      return "";
  }

  return "unknown";
}

bool parseConfigBody(
  const char* body,
  size_t len,
  int& focus,
  int& brk,
  ValidationError& err
) {
  if (len == 0) {
    err = {
      "invalid_json",
      "Corpo da requisicao vazio."
    };

    return false;
  }

  JsonDocument doc;

  if (deserializeJson(doc, body, len)) {
    err = {
      "invalid_json",
      "JSON invalido."
    };

    return false;
  }

  if (!doc.is<JsonObject>()) {
    err = {
      "invalid_json",
      "O corpo deve ser um objeto JSON."
    };

    return false;
  }

  JsonVariantConst f = doc["focusMinutes"];
  JsonVariantConst b = doc["breakMinutes"];

  if (f.isNull()) {
    err = {
      "missing_field",
      "Campo focusMinutes ausente."
    };

    return false;
  }

  if (b.isNull()) {
    err = {
      "missing_field",
      "Campo breakMinutes ausente."
    };

    return false;
  }

  if (!f.is<int>()) {
    err = {
      "invalid_type",
      "focusMinutes deve ser um numero inteiro."
    };

    return false;
  }

  if (!b.is<int>()) {
    err = {
      "invalid_type",
      "breakMinutes deve ser um numero inteiro."
    };

    return false;
  }

  const int focusValue = f.as<int>();
  const int breakValue = b.as<int>();

  if (
    focusValue < ProjectConfig::FOCUS_MIN_MINUTES ||
    focusValue > ProjectConfig::FOCUS_MAX_MINUTES
  ) {
    err = {
      "out_of_range",
      "focusMinutes deve estar entre 5 e 120."
    };

    return false;
  }

  if (
    breakValue < ProjectConfig::BREAK_MIN_MINUTES ||
    breakValue > ProjectConfig::BREAK_MAX_MINUTES
  ) {
    err = {
      "out_of_range",
      "breakMinutes deve estar entre 1 e 30."
    };

    return false;
  }

  focus = focusValue;
  brk = breakValue;

  return true;
}

}
void LummiHttpServer::begin(
  TimerManager& timer,
  SimonSaysManager& simon,
  const LummiWiFiManager& wifi,
  MenuManager& menu,
  SignalManager& signals
) {
  timer_ = &timer;
  simon_ = &simon;
  wifi_ = &wifi;
  menu_ = &menu;
  signals_ = &signals;

  server_.on(
    "/api/status",
    HTTP_GET,
    [this]() {
      handleStatus();
    }
  );

  server_.on(
    "/api/config",
    HTTP_GET,
    [this]() {
      handleGetConfig();
    }
  );

  server_.on(
    "/api/config",
    HTTP_POST,
    [this]() {
      handlePostConfig();
    }
  );

  server_.on(
    "/api/timer/start",
    HTTP_POST,
    [this]() {
      handleTimerStart();
    }
  );

  server_.on(
    "/api/timer/cancel",
    HTTP_POST,
    [this]() {
      handleTimerCancel();
    }
  );

  server_.on(
    "/api/timer/add-time",
    HTTP_POST,
    [this]() {
      handleTimerAddTime();
    }
  );

  server_.on(
    "/api/simon/status",
    HTTP_GET,
    [this]() {
      handleSimonStatus();
    }
  );

  server_.on(
    "/api/simon/config",
    HTTP_POST,
    [this]() {
      handleSimonConfig();
    }
  );

  server_.on(
    "/api/simon/start",
    HTTP_POST,
    [this]() {
      handleSimonStart();
    }
  );

  server_.onNotFound(
    [this]() {
      handleNotFound();
    }
  );

  server_.begin();

  running_ = true;

  Serial.print("[HTTP] Servidor iniciado na porta ");
  Serial.print(ProjectConfig::HTTP_PORT);
  Serial.println(" (http://192.168.4.1).");
}

void LummiHttpServer::handleClient() {
  if (!running_) {
    return;
  }

  server_.handleClient();
}

void LummiHttpServer::handleStatus() {
  JsonDocument doc;

  doc["state"] = stateName(timer_->state());
  doc["remainingSeconds"] = timer_->remainingSeconds(millis());
  doc["focusMinutes"] = timer_->focusMinutes();
  doc["breakMinutes"] = timer_->breakMinutes();
  doc["interruptions"] = timer_->interruptions();

  JsonObject wifi = doc["wifi"].to<JsonObject>();

  wifi["ssid"] = ProjectConfig::WIFI_AP_SSID;
  wifi["ip"] = wifi_->apIP();
  wifi["active"] = wifi_->isActive();

  wifi["apActive"] = wifi_->isActive();
  wifi["apIp"] = wifi_->apIP();

  wifi["staConnected"] = wifi_->isStaConnected();
  wifi["staSsid"] = wifi_->staSSID();

  wifi["staIp"] =
    wifi_->isStaConnected()
      ? wifi_->staIP()
      : "";

  char out[JSON_OUT_BYTES];

  serializeJson(doc, out, sizeof(out));

  sendJson(200, out);
}
void LummiHttpServer::handleGetConfig() {
  JsonDocument doc;

  doc["focusMinutes"] = timer_->focusMinutes();
  doc["breakMinutes"] = timer_->breakMinutes();

  char out[JSON_OUT_BYTES];

  serializeJson(doc, out, sizeof(out));

  sendJson(200, out);
}

void LummiHttpServer::handlePostConfig() {
  const String body = server_.arg("plain");

  if (body.length() > ProjectConfig::HTTP_MAX_BODY_BYTES) {
    sendError(
      413,
      "payload_too_large",
      "Corpo da requisicao excede o limite permitido."
    );

    return;
  }

  int focus = 0;
  int brk = 0;

  ValidationError err{};

  if (
    !parseConfigBody(
      body.c_str(),
      body.length(),
      focus,
      brk,
      err
    )
  ) {
    sendError(400, err.code, err.message);
    return;
  }

  const ConfigResult result =
    timer_->setDurations(
      (uint16_t)focus,
      (uint16_t)brk
    );

  switch (result) {
    case ConfigResult::Accepted: {
      JsonDocument doc;

      doc["focusMinutes"] = timer_->focusMinutes();
      doc["breakMinutes"] = timer_->breakMinutes();

      char out[JSON_OUT_BYTES];

      serializeJson(doc, out, sizeof(out));

      sendJson(200, out);

      return;
    }

    case ConfigResult::SessionActive: {
      JsonDocument doc;

      doc["error"] = "session_active";

      doc["message"] =
        "Nao e possivel alterar configuracoes durante uma sessao ativa.";

      doc["state"] = stateName(timer_->state());

      char out[JSON_OUT_BYTES];

      serializeJson(doc, out, sizeof(out));

      sendJson(409, out);

      return;
    }

    case ConfigResult::FocusOutOfRange:
      sendError(
        400,
        "out_of_range",
        "focusMinutes deve estar entre 5 e 120."
      );

      return;

    case ConfigResult::BreakOutOfRange:
      sendError(
        400,
        "out_of_range",
        "breakMinutes deve estar entre 1 e 30."
      );

      return;
  }
}
void LummiHttpServer::handleTimerStart() {
  char body[JSON_OUT_BYTES];

  if (
    timer_ == nullptr ||
    simon_ == nullptr ||
    menu_ == nullptr ||
    signals_ == nullptr
  ) {
    sendError(
      500,
      "not_ready",
      "Servidor sem dependencias do temporizador."
    );

    return;
  }

  if (menu_->isSimonActive(*simon_)) {
    snprintf(
      body,
      sizeof(body),
      "{\"accepted\":false,\"started\":false,\"state\":\"%s\",\"error\":\"simon_active\"}",
      stateName(timer_->state())
    );

    sendJson(409, body);

    return;
  }

  const StartResult result =
    menu_->startFocusRemotely(
      *timer_,
      *signals_,
      millis()
    );

  if (result == StartResult::Accepted) {
    snprintf(
      body,
      sizeof(body),
      "{\"accepted\":true,\"started\":true,\"state\":\"%s\"}",
      stateName(timer_->state())
    );

    sendJson(200, body);

    return;
  }

  snprintf(
    body,
    sizeof(body),
    "{\"accepted\":false,\"started\":false,\"state\":\"%s\",\"error\":\"%s\"}",
    stateName(timer_->state()),
    startErrorCode(result)
  );

  sendJson(409, body);
}
void LummiHttpServer::handleTimerCancel() {
  if (timer_ == nullptr) {
    sendError(
      500,
      "not_ready",
      "Temporizador nao inicializado."
    );

    return;
  }

  timer_->cancel();

  if (signals_ != nullptr) {
    signals_->reset();
  }

  JsonDocument response;

  response["accepted"] = true;
  response["cancelled"] = true;
  response["state"] = stateName(timer_->state());

  char out[JSON_OUT_BYTES];

  serializeJson(response, out, sizeof(out));

  sendJson(200, out);
}
void LummiHttpServer::handleTimerAddTime() {
  if (timer_ == nullptr) {
    sendError(
      500,
      "not_ready",
      "Temporizador nao inicializado."
    );

    return;
  }

  const AddTimeResult result =
    timer_->addTime(1, millis());

  switch (result) {
    case AddTimeResult::Accepted: {
      JsonDocument response;

      response["accepted"] = true;
      response["addedMinutes"] = 1;
      response["state"] = stateName(timer_->state());
      response["remainingSeconds"] =
        timer_->remainingSeconds(millis());

      char out[JSON_OUT_BYTES];

      serializeJson(response, out, sizeof(out));

      sendJson(200, out);

      return;
    }

    case AddTimeResult::NotInFocus:
      sendError(
        409,
        "not_in_focus",
        "So e possivel adicionar tempo durante a fase de foco."
      );

      return;

    case AddTimeResult::InvalidAmount:
      sendError(
        400,
        "invalid_amount",
        "Quantidade de tempo invalida."
      );

      return;

    case AddTimeResult::Overflow:
      sendError(
        409,
        "time_overflow",
        "Nao foi possivel adicionar esse tempo."
      );

      return;
  }
}
void LummiHttpServer::handleSimonStatus() {
  JsonDocument doc;

  doc["state"] = simon_->stateName();
  doc["difficulty"] = simon_->difficultyName();
  doc["score"] = simon_->score();
  doc["highScore"] = simon_->highScore();
  doc["sequenceLength"] = simon_->sequenceLength();

  char out[JSON_OUT_BYTES];

  serializeJson(doc, out, sizeof(out));

  sendJson(200, out);
}

void LummiHttpServer::handleSimonConfig() {
  const String body = server_.arg("plain");

  JsonDocument doc;

  if (
    body.length() == 0 ||
    deserializeJson(doc, body) ||
    !doc.is<JsonObject>()
  ) {
    sendError(
      400,
      "invalid_json",
      "Envie um objeto JSON com o campo difficulty."
    );

    return;
  }

  const char* difficulty = doc["difficulty"] | "";

  if (timer_->state() != TimerState::Idle) {
    sendError(
      409,
      "focus_session_active",
      "Finalize o modo Foco antes de iniciar o Simon Says."
    );

    return;
  }

  if (!simon_->setDifficulty(difficulty)) {
    sendError(
      400,
      "invalid_difficulty",
      "Dificuldade deve ser easy, normal ou hard; o jogo nao pode estar em andamento."
    );

    return;
  }

  JsonDocument response;

  response["accepted"] = true;
  response["difficulty"] = simon_->difficultyName();

  char out[JSON_OUT_BYTES];

  serializeJson(response, out, sizeof(out));

  sendJson(200, out);
}

void LummiHttpServer::handleSimonStart() {
  if (timer_->state() != TimerState::Idle) {
    sendError(
      409,
      "focus_session_active",
      "Finalize o modo Foco antes de iniciar o Simon Says."
    );

    return;
  }

  if (!simon_->start(millis())) {
    sendError(
      409,
      "game_active",
      "Ja existe uma partida em andamento."
    );

    return;
  }

  JsonDocument response;

  response["started"] = true;
  response["difficulty"] = simon_->difficultyName();
  response["state"] = simon_->stateName();

  char out[JSON_OUT_BYTES];

  serializeJson(response, out, sizeof(out));

  sendJson(200, out);
}
void LummiHttpServer::handleNotFound() {
  const String path = server_.uri();

  if (path == "/api/status") {
    server_.sendHeader("Allow", "GET");

    sendError(
      405,
      "method_not_allowed",
      "Metodo nao permitido para esta rota."
    );
  }
  else if (path == "/api/config") {
    server_.sendHeader("Allow", "GET, POST");

    sendError(
      405,
      "method_not_allowed",
      "Metodo nao permitido para esta rota."
    );
  }
  else if (
    path == "/api/timer/start" ||
    path == "/api/timer/cancel" ||
    path == "/api/timer/add-time"
  ) {
    server_.sendHeader("Allow", "POST");

    sendError(
      405,
      "method_not_allowed",
      "Use POST nesta rota."
    );
  }
  else if (path.startsWith("/api/simon/")) {
    server_.sendHeader("Allow", "GET, POST");

    sendError(
      405,
      "method_not_allowed",
      "Metodo nao permitido para esta rota."
    );
  }
  else {
    sendError(
      404,
      "not_found",
      "Rota nao encontrada."
    );
  }
}
void LummiHttpServer::sendJson(
  int code,
  const char* json
) {
  server_.send(
    code,
    "application/json",
    String(json)
  );
}

void LummiHttpServer::sendError(
  int code,
  const char* errorCode,
  const char* message
) {
  JsonDocument doc;

  doc["error"] = errorCode;
  doc["message"] = message;

  char out[JSON_OUT_BYTES];

  serializeJson(doc, out, sizeof(out));

  sendJson(code, out);
}
