#include "sensores.h"
#include <DHT.h>
#include <IRremoteESP8266.h>
#include <IRsend.h>
#include <ir_Fujitsu.h>

constexpr uint8_t PINO_DHT = 4;
constexpr uint8_t PINO_PIR = 5;
constexpr uint8_t PINO_IR  = 6;

#define TIPO_DHT DHT22

static DHT dht(PINO_DHT, TIPO_DHT);
static IRFujitsuAC ac(PINO_IR, false);
static bool estadoArLigado = false;

void inicializarSensores() {
    pinMode(PINO_PIR, INPUT);
    dht.begin();
    ac.begin();

    ac.setModel(fujitsu_ac_remote_model_t::ARRAH2E);
    ac.setSwing(kFujitsuAcSwingOff);
    ac.setMode(kFujitsuAcModeCool);
    ac.setFanSpeed(kFujitsuAcFanAuto);
}

DadosSensores lerSensores() {
    DadosSensores dados;
    dados.presenca = (digitalRead(PINO_PIR) == HIGH);
    dados.temperatura = dht.readTemperature();
    dados.umidade = dht.readHumidity();
    dados.arLigado = estadoArLigado;
    return dados;
}

void definirEstadoAr(bool ligar, uint8_t temperatura) {
    if (ligar) {
        ac.on();
        ac.setMode(kFujitsuAcModeCool);
        ac.setFanSpeed(kFujitsuAcFanAuto);
        ac.setTemp(temperatura);
        ac.send();
        estadoArLigado = true;
    } else {
        ac.off();
        ac.send();
        estadoArLigado = false;
    }
}

bool obterEstadoAr() {
    return estadoArLigado;
}

const char* obterTextoEstadoAr() {
    return estadoArLigado ? "Ligado" : "Desligado";
}