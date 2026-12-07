#ifndef SENSORES_H
#define SENSORES_H

#include <Arduino.h>

#define PINO_DHT 4
#define TIPO_DHT DHT22
#define PINO_RELE 26

struct DadosSensores {
    float temperatura;
    float umidade;
    bool arLigado;
};

void inicializarSensores();
DadosSensores lerSensores();
void definirEstadoAr(bool ligar);
bool obterEstadoAr();

#endif