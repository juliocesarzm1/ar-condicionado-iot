#ifndef DISPLAY_H
#define DISPLAY_H

#include <Arduino.h>

#ifndef PIN_SDA
#define PIN_SDA 21
#endif

#ifndef PIN_SCL
#define PIN_SCL 22
#endif


struct EstadoSistema {
    float tempInterna = 0.0;
    float umidadeInterna = 0.0;
    float tempExterna = 0.0;
    float tempAlvo = 23.0;
    String modoOperacao = "OFF";
    bool presencaDetectada = false;
    bool modoNoite = false;
    bool ehFeriado = false;
    bool wifiConectado = false;
    bool erroDHT = false;
    bool erroAPI = false;
    bool alertaCritico = false;
};

void iniciarDisplay();
void avancarTelaManual();
void atualizarDisplay(const EstadoSistema &estado);

#endif