#include "sensores.h"
#include <DHT.h>
#include <IRremoteESP8266.h>
#include <IRsend.h>
#include <ir_Fujitsu.h>

constexpr uint8_t PINO_DHT = 4;
constexpr uint8_t PINO_IR  = 6;

#define TIPO_DHT DHT22

static DHT dht(PINO_DHT, TIPO_DHT);
static IRFujitsuAC ac(PINO_IR);
static bool estadoArLigado = false;
static uint8_t temperaturaAlvoAr = 24;

static float ultimaTemp = NAN;
static float ultimaUmid = NAN;
static unsigned long ultimaLeituraDht_ms = 0;

void inicializarSensores() {
    dht.begin();
    ac.begin();

    ac.setModel(fujitsu_ac_remote_model_t::ARRAH2E);
    ac.setSwing(kFujitsuAcSwingOff);
    ac.setMode(kFujitsuAcModeCool);
    ac.setFanSpeed(kFujitsuAcFanAuto);
}

DadosSensores lerSensores() {
    if (ultimaLeituraDht_ms == 0 || millis() - ultimaLeituraDht_ms >= 2500) {
        ultimaLeituraDht_ms = millis();
        float t = dht.readTemperature();
        float u = dht.readHumidity();
        if (!isnan(t)) ultimaTemp = t;
        if (!isnan(u)) ultimaUmid = u;
    }

    DadosSensores dados;
    dados.temperatura = ultimaTemp;
    dados.umidade = ultimaUmid;
    dados.arLigado = estadoArLigado;
    return dados;
}

void definirEstadoAr(bool ligar, uint8_t temperatura) {
    if (ligar) {
        if (temperatura < 18) temperatura = 18;
        if (temperatura > 30) temperatura = 30;
        temperaturaAlvoAr = temperatura;

        ac.setMode(kFujitsuAcModeCool);
        ac.setFanSpeed(kFujitsuAcFanAuto);
        ac.setTemp(temperaturaAlvoAr);
        ac.on();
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

uint8_t obterTemperaturaAlvoAr() {
    return temperaturaAlvoAr;
}

const char* obterTextoEstadoAr() {
    return estadoArLigado ? "ON" : "OFF";
}