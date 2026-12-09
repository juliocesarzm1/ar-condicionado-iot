#include <Arduino.h>
#include <ConectividadeESP32.h>
#include "sensores.h"
#include "aws_mqtt.h"
#include "api_clima.h"

static unsigned long ultimoLog = 0;

void setup() {
    Serial.begin(115200);
    delay(1500);

    configurarDebug(DEBUG_INFO);
    inicializarSensores();
    iniciarConexao();

    Serial.println("\n=== CONTROLE AC FUJITSU: DHT22 + PIR + IR + AWS MQTT ===");
    Serial.println("Comandos no Serial (digite o numero e aperte Enter):");
    Serial.println("  [1] Ligar AC Fujitsu (22 C, Cool)");
    Serial.println("  [2] Ligar AC Fujitsu (24 C, Cool)");
    Serial.println("  [0] Desligar AC Fujitsu");
    Serial.println("========================================================\n");
}

void loop() {
    atualizarConexao();

    if (Serial.available() > 0) {
        char cmd = Serial.read();

        if (cmd == '1') {
            Serial.println(">> Enviando IR: LIGAR Fujitsu em 22 C...");
            definirEstadoAr(true, 22);
            enviarTelemetria();
        } else if (cmd == '2') {
            Serial.println(">> Enviando IR: LIGAR Fujitsu em 24 C...");
            definirEstadoAr(true, 24);
            enviarTelemetria();
        } else if (cmd == '0') {
            Serial.println(">> Enviando IR: DESLIGAR Fujitsu...");
            definirEstadoAr(false);
            enviarTelemetria();
        }
    }

    if (millis() - ultimoLog >= 5000) {
        ultimoLog = millis();
        DadosSensores dados = lerSensores();

        Serial.printf("PIR: %-11s | Temp: %.1f C | Umid: %.1f %% | AC: %-9s (%u C) | WiFi: %s | MQTT: %s\n",
                      dados.presenca ? "DETECTADO" : "SEM MOVIM.",
                      dados.temperatura,
                      dados.umidade,
                      dados.arLigado ? "LIGADO" : "DESLIGADO",
                      obterTemperaturaAlvoAr(),
                      conectividade.wifiConectado() ? "OK" : "OFF",
                      conectividade.mqttConectado() ? "OK" : "OFF");
    }
}
