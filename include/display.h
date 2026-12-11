#ifndef DISPLAY_H
#define DISPLAY_H

#include <Arduino.h>

#ifndef PIN_SDA
#define PIN_SDA 8
#endif

#ifndef PIN_SCL
#define PIN_SCL 9
#endif

constexpr uint8_t PINO_BOTAO_DISPLAY = 16;
constexpr uint8_t LED_VERMELHO = 2;
constexpr uint8_t LED_VERDE = 15;

struct EstadoSistema {
    float tempInterna = NAN;
    float umidadeInterna = NAN;
    float tempExterna = NAN;
    float tempAlvo = 24.0;
    String modoOperacao = "OFF";
    bool arLigado = false;
    bool presencaDetectada = false;
    bool modoNoite = false;
    bool wifiConectado = false;
    bool erroDHT = false;
    bool erroAPI = false;
    bool alertaCritico = false;
    String turnoNtp = "--";
    String horaAtual = "--:--";
};

void iniciarDisplay();
void avancarTelaManual();
void atualizarDisplay(const EstadoSistema &estado);

#endif