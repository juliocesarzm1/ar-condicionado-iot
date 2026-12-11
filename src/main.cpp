#include <Arduino.h>
#include <WiFi.h>
#include <time.h>
#include "secrets.h"
#include "sensores.h"
#include "display.h"
#include "aws_mqtt.h"
#include "api_clima.h"

unsigned long ultimoTesteSensor = 0;
const unsigned long INTERVALO_TESTE_MS = 2500;
unsigned long ultimoUpdateClima_ms = 0;
const unsigned long INTERVALO_CLIMA_MS = 300000;
bool climaInicializado = false;
unsigned long ultimoTesteIR = 0;
bool estadoTesteIR = false;
bool testeIRAutomatico = false;

static void preencherHorarioNtp(EstadoSistema &estado) {
    time_t agora = time(nullptr);
    if (agora < 1767225600) {
        estado.turnoNtp = "--";
        estado.horaAtual = "--:--";
        estado.modoNoite = false;
        return;
    }

    struct tm tempoLocal;
    localtime_r(&agora, &tempoLocal);

    char horaBuf[6];
    snprintf(horaBuf, sizeof(horaBuf), "%02d:%02d", tempoLocal.tm_hour, tempoLocal.tm_min);
    estado.horaAtual = horaBuf;

    if (tempoLocal.tm_hour >= 6 && tempoLocal.tm_hour < 12) {
        estado.turnoNtp = "Manha";
        estado.modoNoite = false;
    } else if (tempoLocal.tm_hour >= 12 && tempoLocal.tm_hour < 18) {
        estado.turnoNtp = "Tarde";
        estado.modoNoite = false;
    } else {
        estado.turnoNtp = "Noite";
        estado.modoNoite = true;
    }
}

void setup() {
    Serial.begin(115200);
    delay(1500);

    Serial.println("--- INICIANDO SISTEMA (DHT22 + PIR + IR + LCD + CLIMA + AWS) ---");

    inicializarSensores();
    iniciarDisplay();
    iniciarConexao();
}

void loop() {
    atualizarConexao();

    bool wifiConectado = (WiFi.status() == WL_CONNECTED);
    if (wifiConectado && (!climaInicializado || (millis() - ultimoUpdateClima_ms >= INTERVALO_CLIMA_MS))) {
        ultimoUpdateClima_ms = millis();
        climaInicializado = true;
        atualizarDadosClima();
    }

    DadosSensores dados = lerSensores();
    dadosClima clima = obterDadosClima();

    EstadoSistema estado;
    estado.tempInterna = dados.temperatura;
    estado.umidadeInterna = dados.umidade;
    estado.tempExterna = clima.valido ? clima.temperaturaExterna : NAN;
    estado.tempAlvo = obterTemperaturaAlvoAr();
    estado.modoOperacao = dados.arLigado ? "COOL" : "OFF";
    estado.arLigado = dados.arLigado;
    estado.presencaDetectada = dados.presenca;
    estado.wifiConectado = wifiConectado;
    estado.erroDHT = isnan(dados.temperatura) || isnan(dados.umidade);
    estado.erroAPI = clima.erro && !clima.valido;
    estado.alertaCritico = (!isnan(dados.temperatura) && dados.temperatura >= 35.0f) ||
                           (!isnan(dados.umidade) && dados.umidade >= 85.0f);
    preencherHorarioNtp(estado);

    atualizarDisplay(estado);

    if (millis() - ultimoTesteSensor >= INTERVALO_TESTE_MS) {
        ultimoTesteSensor = millis();
        if (portalEstaAtivo()) {
            Serial.printf("Temp: %.1f C | Umid: %.1f %% | PIR: %s | AC: %s | PORTAL ATIVO: '%s' (http://%s)\n",
                          dados.temperatura,
                          dados.umidade,
                          dados.presenca ? "SIM" : "NAO",
                          obterTextoEstadoAr(),
                          PORTAL_AP_SSID,
                          WiFi.softAPIP().toString().c_str());
        } else {
            Serial.printf("Temp: %.1f C | Umid: %.1f %% | PIR: %s | AC: %s | WiFi: %s (envie 'p' para abrir portal)\n",
                          dados.temperatura,
                          dados.umidade,
                          dados.presenca ? "SIM" : "NAO",
                          obterTextoEstadoAr(),
                          wifiConectado ? WiFi.localIP().toString().c_str() : "desconectado");
        }
    }

    if (Serial.available() > 0) {
        char cmd = Serial.read();
        if (cmd == '1') {
            testeIRAutomatico = false;
            estadoTesteIR = true;
            definirEstadoAr(true, 22);
            Serial.println("[TESTE IR] Sinal enviado: LIGAR Fujitsu 22C");
        } else if (cmd == '0') {
            testeIRAutomatico = false;
            estadoTesteIR = false;
            definirEstadoAr(false, 22);
            Serial.println("[TESTE IR] Sinal enviado: DESLIGAR Fujitsu");
        } else if (cmd == 'p' || cmd == 'P') {
            abrirPortalConfiguracao();
        } else if (cmd == '2') {
            testeIRAutomatico = !testeIRAutomatico;
            ultimoTesteIR = millis();
            if (testeIRAutomatico) {
                estadoTesteIR = !estadoTesteIR;
                definirEstadoAr(estadoTesteIR, 22);
                Serial.printf("[TESTE IR AUTO INICIADO] %s\n",
                              estadoTesteIR ? "LIGAR (22C)" : "DESLIGAR");
            } else {
                Serial.println("[TESTE IR AUTO PARADO]");
            }
        }
    }

    if (testeIRAutomatico && (millis() - ultimoTesteIR >= 5000)) {
        ultimoTesteIR = millis();
        estadoTesteIR = !estadoTesteIR;
        definirEstadoAr(estadoTesteIR, 22);
        Serial.printf("[TESTE IR AUTO - GPIO 6] Comando enviado: %s\n",
                      estadoTesteIR ? "LIGAR (22C)" : "DESLIGAR");
    }
}