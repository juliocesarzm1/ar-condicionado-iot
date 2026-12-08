#include <Arduino.h>
#include <ConectividadeESP32.h>
#include <ArduinoJson.h>
#include <time.h>
#include <PubSubClient.h>
#include "secrets.h"
#include "sensores.cpp"
#include "api_clima.cpp"

// ===== PROTOTIPOS FUNÇÕES =====
void iniciarConexao();
void aoSalvarPortal(const String &ssid);
void aoConectarWiFi();
void aoDesconectarWiFi();
void verificarBotao();
void aoConectarMQTT();
void aoDesconectarMQTT();
void aoReceberMensagemMQTT(const char *topico, const String &mensagem);
void enviarTelemetria();
time_t tempoAgora_posix();

const uint8_t QNT_FALHAS_ABRIR_PORTAL = 3;
const uint32_t TEMPO_PORTAL_SEG = 120;

// ===== AWS IOT CORE =====
#define CERT_CA "/certs/AmazonRootCA1.pem"
#define CERT_DISPOSITIVO "/certs/dispositivo.crt"
#define CERT_CHAVE "/certs/private.key"

const uint32_t INTERVALO_ENVIO_MS = 5000;

// ===== RELOGIO =====
#define FUSO_HORARIO_LOCAL "<-03>3"
#define SERVIDOR_NTP_1 "pool.ntp.org"
#define SERVIDOR_NTP_2 "time.google.com"
const time_t TIMESTAMP_MINIMO = 1767225600; 

ConfigTopicos topicos = {TOPICO_PUB, 1, TOPICO_SUB, 1};

// ===== CONFIGURAÇÕES DE HARDWARE =====
const int PINO_BOOT = 0;
const uint32_t TEMPO_BOTAO_ABRIR_PORTAL_MS = 3000;

void setup()
{
  Serial.begin(115200);
  pinMode(PINO_BOOT, INPUT_PULLUP);
  pinMode(48, OUTPUT);
  iniciarConexao();
}

void loop()
{
  conectividade.update();
  verificarBotao();
  
  static uint32_t ultimoEnvio_ms = 0;
  if (millis() - ultimoEnvio_ms > INTERVALO_ENVIO_MS)
  {
    ultimoEnvio_ms = millis();
    enviarTelemetria();
  }
}

void iniciarConexao()
{
  conectividade.definirPortalAutomatico(true, WIFI_SSID, WIFI_PASSWORD, QNT_FALHAS_ABRIR_PORTAL);

  conectividade.registrarCallbackPortalSalvo(aoSalvarPortal);         
  conectividade.registrarCallbackWiFiConectado(aoConectarWiFi);       
  conectividade.registrarCallbackWiFiDesconectado(aoDesconectarWiFi);  

  conectividade.registrarCallbackMQTTConectado(aoConectarMQTT);
  conectividade.registrarCallbackMQTTDesconectado(aoDesconectarMQTT);
  conectividade.configurarStatus(BASE_TOPICO, "/status");
  conectividade.registrarCallbackMensagem(aoReceberMensagemMQTT);

  ConfigAWS confAWS = {AWS_IOT_ENDPOINT, PORTA_BROKER, DISPOSITIVO, CERT_CA, CERT_DISPOSITIVO, CERT_CHAVE};
  conectividade.beginAWS(WIFI_SALVO, confAWS, topicos);
}

void aoSalvarPortal(const String &ssid)
{
  Serial.printf("Rede selecionada: %s\n", ssid.c_str());
}

void aoConectarWiFi()
{
  Serial.printf("Conectado a %s - IP %s\n\r", conectividade.ssidAtual().c_str(), WiFi.localIP().toString().c_str());
  configTzTime(FUSO_HORARIO_LOCAL, SERVIDOR_NTP_1, SERVIDOR_NTP_2);
}

void aoDesconectarWiFi()
{
  Serial.printf("WiFi desconectado - tentando reconectar. \n");
}

void aoConectarMQTT()
{
  Serial.printf("Conectado ao Broker %s:%d como %s\n\r", AWS_IOT_ENDPOINT, PORTA_BROKER, DISPOSITIVO);
}

void aoDesconectarMQTT()
{
  Serial.println("Broker desconectado - as mensagens vão ser salvas em fila");
}

void aoReceberMensagemMQTT(const char *topico, const String &mensagem)
{
  Serial.printf("Recebido em %s: %s\n\r", topico, mensagem.c_str());
}

void enviarTelemetria()
{
  JsonDocument doc;
  doc["Power"] = obterTextoEstadoAr;
  doc["Temperatura_AC"] = "";
  doc["Temperatura_Ambiente"] = "";
  doc["timestamp"] = (uint32_t)tempoAgora_posix();
  doc["modo"] = "";

  String Json;
  serializeJson(doc, Json);

  bool enviouMsg = conectividade.publicar(0, Json);

  Serial.printf("Telemetria %s: %s\n\r", enviouMsg ? "enviada" : "Na fila", Json.c_str());
}

time_t tempoAgora_posix()
{
  time_t agora = time(nullptr);

  //* Guarda 1: antes do servidor NTP responder não aceitar tempo inferior ao minimo
  if (agora < TIMESTAMP_MINIMO)
    return 0;

  return agora;
}

void verificarBotao()
{
  static uint32_t tempoInicioAperto_ms = 0;

  bool estadoBotao = digitalRead(PINO_BOOT);

  //* Guarda 1: Botão solto zera a contagem e sai
  if (estadoBotao == HIGH)
  {
    tempoInicioAperto_ms = 0;
    return;
  }

  if (tempoInicioAperto_ms == 0)
  {
    tempoInicioAperto_ms = millis();
  }

  //* Guarda 2: Ainda não deu o tempo necessario para exexutar a ação
  uint32_t duracaoAperto = millis() - tempoInicioAperto_ms;
  if (duracaoAperto < TEMPO_BOTAO_ABRIR_PORTAL_MS)
    return;

  //* Guarda 3: Portal já está aberto
  if (conectividade.portalAtivo())
    return;

  conectividade.iniciarPortalConfiguracao(WIFI_SSID, WIFI_PASSWORD, TEMPO_PORTAL_SEG);
}