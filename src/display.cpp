#include "display.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

unsigned long ultimaTrocaTela = 0;
int telaAtual = 0;
const unsigned long INTERVALO_TELA_MS = 4000;

void iniciarDisplay() {
    Serial.println("[Display] Iniciando barramento I2C...");
    Wire.begin(PIN_SDA, PIN_SCL);
    
   
    Wire.beginTransmission(0x27);
    byte erro = Wire.endTransmission();
    if (erro == 0) {
        Serial.println("[Display] LCD I2C (0x27) encontrado com sucesso!");
    } else {
        Serial.println("[Display] ERRO: LCD nao encontrado em 0x27! Verifique SDA/SCL/VCC/GND.");
    }

    lcd.init();
    lcd.backlight();
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("SENAI IoT AC");
    lcd.setCursor(0, 1);
    lcd.print("Iniciando...");
}

void avancarTelaManual() {
    telaAtual = (telaAtual + 1) % 2;
    ultimaTrocaTela = millis();
}

void atualizarDisplay(const EstadoSistema &estado) {
    if (estado.erroDHT) {
        lcd.setCursor(0, 0);
        lcd.print("ERRO: SENSOR DHT");
        lcd.setCursor(0, 1);
        lcd.print("MODO SEGUR. 23C ");
        return;
    }

    if (estado.alertaCritico) {
        lcd.setCursor(0, 0);
        lcd.print("ALERTA! VERIFIC.");
        lcd.setCursor(0, 1);
        lcd.print("CALOR/UMID ALTA ");
        return;
    }

    if (!estado.wifiConectado) {
        lcd.setCursor(0, 0);
        lcd.print("AVISO: SEM WIFI ");
        lcd.setCursor(0, 1);
        lcd.print("MODO OFFLINE    ");
        return;
    }

    if (estado.erroAPI) {
        lcd.setCursor(0, 0);
        lcd.print("AVISO: FALHA API");
        lcd.setCursor(0, 1);
        lcd.print("CACHE CLIMA ATIV");
        return;
    }

    if (millis() - ultimaTrocaTela >= INTERVALO_TELA_MS) {
        telaAtual = (telaAtual + 1) % 2;
        ultimaTrocaTela = millis();
    }

    char linha0[17];
    char linha1[17];

    if (telaAtual == 0) {
        snprintf(linha0, sizeof(linha0), "In:%4.1fC Ex:%4.1f", estado.tempInterna, estado.tempExterna);
        snprintf(linha1, sizeof(linha1), "%-10s %2.0fC", estado.modoOperacao.c_str(), estado.tempAlvo);
    } else {
        snprintf(linha0, sizeof(linha0), "Umid:%2.0f%%  PIR:%s", estado.umidadeInterna, estado.presencaDetectada ? "SIM" : "NAO");
        snprintf(linha1, sizeof(linha1), "Noite:%s Fer:%s", estado.modoNoite ? "S" : "N", estado.ehFeriado ? "SIM" : "NAO");
    }
    //*99999

    lcd.setCursor(0, 0);
    lcd.print(linha0);
    lcd.setCursor(0, 1);
    lcd.print(linha1);
}