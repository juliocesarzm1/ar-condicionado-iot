#include "sensores.h"
#include <DHT.h>

static DHT dht(PINO_DHT, TIPO_DHT);
static bool estadoArAtual = false;
static float ultimaTempValida = 24.0;
static float ultimaUmidValida = 50.0;

void inicializarSensores() {
    dht.begin();
    pinMode(PINO_RELE, OUTPUT);
    digitalWrite(PINO_RELE, LOW);
    estadoArAtual = false;
}

DadosSensores lerSensores() {
    DadosSensores dados;

    float temp = dht.readTemperature();
    float umid = dht.readHumidity();

    if (!isnan(temp)) {
        ultimaTempValida = temp;
    }
    if (!isnan(umid)) {
        ultimaUmidValida = umid;
    }

    dados.temperatura = ultimaTempValida;
    dados.umidade = ultimaUmidValida;
    dados.arLigado = estadoArAtual;

    return dados;
}

void definirEstadoAr(bool ligar) {
    estadoArAtual = ligar;
    digitalWrite(PINO_RELE, ligar ? HIGH : LOW);
}

bool obterEstadoAr() {
    return estadoArAtual;
}

const char* obterTextoEstadoAr() {
    return estadoArAtual ? "Ligado" : "Desligado";
}