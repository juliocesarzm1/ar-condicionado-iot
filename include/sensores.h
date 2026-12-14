#ifndef SENSORES_H
#define SENSORES_H

#include <Arduino.h>

struct DadosSensores {
    float temperatura;
    float umidade;
    bool arLigado;
};

void inicializarSensores();
DadosSensores lerSensores();
void definirEstadoAr(bool ligar, uint8_t temperatura = 24);
bool obterEstadoAr();
uint8_t obterTemperaturaAlvoAr();
const char* obterTextoEstadoAr();

#endif