#include "aws_mqtt.h"
#include <ConectividadeESP32.h>
#include <ArduinoJson.h>
#include <time.h>
#include <math.h>
#include "secrets.h"
#include "sensores.h"

// ===== PROTOTIPOS INTERNOS =====
static void aoSalvarPortal(const String &ssid);
static void aoConectarWiFi();
static void aoDesconectarWiFi();
static void verificarBotao();
static void aoConectarMQTT();
static void aoDesconectarMQTT();
static void aoReceberMensagemMQTT(const char *topico, const String &mensagem);
static time_t tempoAgora_posix();

const uint8_t QNT_FALHAS_ABRIR_PORTAL = 3;
const uint32_t TEMPO_PORTAL_SEG = 120;

// ===== AWS IOT CORE (LittleFS) =====
#define CERT_CA "/certs/AmazonRootCA1.pem"
#define CERT_DISPOSITIVO "/certs/dispositivo.crt"
#define CERT_CHAVE "/certs/private.key"

// ===== RELOGIO =====
#define FUSO_HORARIO_LOCAL "<-03>3"
#define SERVIDOR_NTP_1 "pool.ntp.org"
#define SERVIDOR_NTP_2 "time.google.com"
const time_t TIMESTAMP_MINIMO = 1767225600;

const char *TOPICO_PUB[2] = {
    BASE_TOPICO "/telemetria",
    BASE_TOPICO "/resposta",
};

const char *TOPICO_SUB[2] = {
    BASE_TOPICO "/comando",
    TOPICO_SHADOW_DLT,
};

ConfigTopicos topicos = {TOPICO_PUB, 2, TOPICO_SUB, 2};

// ===== CONFIGURAÇÕES DE HARDWARE =====
const int PINO_BOOT = 0;
const uint32_t TEMPO_BOTAO_ABRIR_PORTAL_MS = 3000;

static bool interpretarPower(JsonVariantConst obj, bool &novoEstado)
{
  const char *chaves[] = {"power", "Power", "ligar", "arLigado", "ar_ligado", "comando", "estado"};
  for (const char *chave : chaves)
  {
    JsonVariantConst v = obj[chave];
    if (v.isNull())
      continue;

    if (v.is<bool>())
    {
      novoEstado = v.as<bool>();
      return true;
    }
    if (v.is<int>())
    {
      novoEstado = (v.as<int>() != 0);
      return true;
    }
    if (v.is<const char *>())
    {
      String s = v.as<const char *>();
      s.trim();
      s.toLowerCase();
      if (s == "on" || s == "ligar" || s == "ligado" || s == "true" || s == "1")
      {
        novoEstado = true;
        return true;
      }
      if (s == "off" || s == "desligar" || s == "desligado" || s == "false" || s == "0")
      {
        novoEstado = false;
        return true;
      }
    }
  }
  return false;
}

static bool interpretarTemperatura(JsonVariantConst obj, uint8_t &novaTemp)
{
  const char *chaves[] = {"temperatura", "temp", "Temperatura_AC"};
  for (const char *chave : chaves)
  {
    JsonVariantConst v = obj[chave];
    if (v.isNull())
      continue;

    if (v.is<int>() || v.is<float>() || v.is<double>())
    {
      int t = v.as<int>();
      if (t < 18) t = 18;
      if (t > 30) t = 30;
      novaTemp = (uint8_t)t;
      return true;
    }
  }
  return false;
}

void iniciarConexao()
{
  pinMode(PINO_BOOT, INPUT_PULLUP);

  conectividade.configurarBufferMQTT(512);
  conectividade.definirPortalAutomatico(true, PORTAL_AP_SSID, PORTAL_AP_PASSWORD, QNT_FALHAS_ABRIR_PORTAL);

  conectividade.registrarCallbackPortalSalvo(aoSalvarPortal);
  conectividade.registrarCallbackWiFiConectado(aoConectarWiFi);
  conectividade.registrarCallbackWiFiDesconectado(aoDesconectarWiFi);

  conectividade.registrarCallbackMQTTConectado(aoConectarMQTT);
  conectividade.registrarCallbackMQTTDesconectado(aoDesconectarMQTT);
  conectividade.configurarStatus(BASE_TOPICO "/status", "online", "offline");
  conectividade.registrarCallbackMensagem(aoReceberMensagemMQTT);

  ConfigAWS confAWS = {AWS_IOT_ENDPOINT, PORTA_BROKER, DISPOSITIVO, CERT_CA, CERT_DISPOSITIVO, CERT_CHAVE};
  conectividade.beginAWS({WIFI_SSID, WIFI_PASSWORD}, confAWS, topicos);
}

void atualizarConexao()
{
  conectividade.update();
  verificarBotao();

  static uint32_t ultimoEnvio_ms = 0;
  if (millis() - ultimoEnvio_ms >= INTERVALO_ENVIO_MS)
  {
    ultimoEnvio_ms = millis();
    enviarTelemetria();
  }
}

static void aoSalvarPortal(const String &ssid)
{
  Serial.printf("Rede selecionada no portal: %s\n", ssid.c_str());
}

static void aoConectarWiFi()
{
  Serial.printf("Wi-Fi conectado a %s - IP %s\n", conectividade.ssidAtual().c_str(), WiFi.localIP().toString().c_str());
  configTzTime(FUSO_HORARIO_LOCAL, SERVIDOR_NTP_1, SERVIDOR_NTP_2);
}

static void aoDesconectarWiFi()
{
  Serial.println("Wi-Fi desconectado - tentando reconectar.");
}

static void aoConectarMQTT()
{
  Serial.printf("Conectado ao Broker %s:%d como %s\n", AWS_IOT_ENDPOINT, PORTA_BROKER, DISPOSITIVO);
  enviarTelemetria();
}

static void aoDesconectarMQTT()
{
  Serial.println("Broker desconectado - mensagens serão salvas em fila.");
}

static void aoReceberMensagemMQTT(const char *topico, const String &mensagem)
{
  Serial.printf("Recebido em %s: %s\n", topico, mensagem.c_str());

  JsonDocument doc;
  DeserializationError err = deserializeJson(doc, mensagem);
  if (err)
  {
    Serial.printf("Erro ao ler comando JSON: %s\n", err.c_str());
    return;
  }

  // Suporta tanto payload direto (/comando) quanto Device Shadow delta ({"state": {...}})
  JsonVariantConst payload = doc["state"].is<JsonObjectConst>() ? doc["state"].as<JsonVariantConst>()
                                                                : doc.as<JsonVariantConst>();

  bool novoEstado = obterEstadoAr();
  uint8_t novaTemp = obterTemperaturaAlvoAr();

  bool temPower = interpretarPower(payload, novoEstado);
  bool temTemp = interpretarTemperatura(payload, novaTemp);

  if (!temPower && !temTemp)
  {
    Serial.println("Comando JSON sem campos reconhecidos (power/temperatura).");
    return;
  }

  // Se recebeu apenas temperatura, garante envio do comando IR mantendo/ligando o estado
  if (!temPower && temTemp && !obterEstadoAr())
  {
    novoEstado = true;
  }

  Serial.printf(">> MQTT -> IR Fujitsu: %s (%u C)\n", novoEstado ? "LIGAR" : "DESLIGAR", novaTemp);
  definirEstadoAr(novoEstado, novaTemp);

  JsonDocument resp;
  resp["dispositivo"] = DISPOSITIVO;
  resp["status"] = "ok";
  resp["ar_ligado"] = obterEstadoAr();
  resp["Power"] = obterTextoEstadoAr();
  resp["temperatura"] = obterTemperaturaAlvoAr();
  resp["timestamp"] = (uint32_t)tempoAgora_posix();

  String respJson;
  serializeJson(resp, respJson);
  conectividade.publicar(1, respJson);

  if (strcmp(topico, TOPICO_SHADOW_DLT) == 0)
  {
    JsonDocument shadowDoc;
    shadowDoc["state"]["reported"]["power"] = obterEstadoAr();
    shadowDoc["state"]["reported"]["temperatura"] = obterTemperaturaAlvoAr();
    String shadowJson;
    serializeJson(shadowDoc, shadowJson);
    conectividade.publicar(TOPICO_SHADOW_UPD, shadowJson);
  }

  enviarTelemetria();
}

void enviarTelemetria()
{
  DadosSensores dados = lerSensores();

  JsonDocument doc;
  doc["dispositivo"] = DISPOSITIVO;
  doc["Power"] = obterTextoEstadoAr();
  doc["ar_ligado"] = dados.arLigado;
  doc["Temperatura_AC"] = obterTemperaturaAlvoAr();

  if (isnan(dados.temperatura))
    doc["Temperatura_Ambiente"] = nullptr;
  else
    doc["Temperatura_Ambiente"] = dados.temperatura;

  if (isnan(dados.umidade))
    doc["Umidade_Ambiente"] = nullptr;
  else
    doc["Umidade_Ambiente"] = dados.umidade;

  doc["Presenca"] = dados.presenca;
  doc["timestamp"] = (uint32_t)tempoAgora_posix();
  doc["modo"] = dados.arLigado ? "Cool" : "Off";

  String json;
  serializeJson(doc, json);

  bool enviouMsg = conectividade.publicar(0, json);
  Serial.printf("Telemetria %s: %s\n", enviouMsg ? "enviada" : "na fila", json.c_str());
}

static time_t tempoAgora_posix()
{
  time_t agora = time(nullptr);
  if (agora < TIMESTAMP_MINIMO)
    return 0;
  return agora;
}

static void verificarBotao()
{
  static uint32_t tempoInicioAperto_ms = 0;

  bool estadoBotao = digitalRead(PINO_BOOT);
  if (estadoBotao == HIGH)
  {
    tempoInicioAperto_ms = 0;
    return;
  }

  if (tempoInicioAperto_ms == 0)
  {
    tempoInicioAperto_ms = millis();
  }

  if (millis() - tempoInicioAperto_ms < TEMPO_BOTAO_ABRIR_PORTAL_MS)
    return;

  if (conectividade.portalAtivo())
    return;

  conectividade.iniciarPortalConfiguracao(PORTAL_AP_SSID, PORTAL_AP_PASSWORD, TEMPO_PORTAL_SEG);
}
