#include "display.h"
#include "sensores.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

static unsigned long ultimaTrocaTela = 0;
static unsigned long ultimaAtualizacaoLcd_ms = 0;
static int telaAtual = 0;
static bool forcarAtualizacaoLcd = true;
static const unsigned long INTERVALO_TELA_MS = 4000;
static const unsigned long INTERVALO_REDRAW_LCD_MS = 500;

static bool estadoAtualBotao = HIGH;
static bool ultimoEstadoBotao = HIGH;
static unsigned long ultimoDebounceBotao_ms = 0;
static bool estadoLedVermelho = false;
static bool estadoLedVerde = false;
static bool lcdDisponivel = false;

static void estadoLeds();
static void botaoPressionado();
static void escreverLinhaLcd(uint8_t linha, const char *texto);

void iniciarDisplay()
{
    pinMode(PINO_BOTAO_DISPLAY, INPUT_PULLUP);
    pinMode(LED_VERMELHO, OUTPUT);
    pinMode(LED_VERDE, OUTPUT);

    ultimoEstadoBotao = digitalRead(PINO_BOTAO_DISPLAY);

    Serial.println("[Display] Iniciando barramento I2C...");
    Wire.begin(PIN_SDA, PIN_SCL);

    Wire.beginTransmission(0x27);
    byte erro = Wire.endTransmission();
    if (erro == 0)
    {
        lcdDisponivel = true;
        Serial.println("[Display] LCD I2C (0x27) encontrado com sucesso!");
        lcd.init();
        lcd.backlight();
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("SENAI IoT AC");
        lcd.setCursor(0, 1);
        lcd.print("Iniciando...");
    }
    else
    {
        lcdDisponivel = false;
        Serial.println("[Display] AVISO: LCD nao encontrado em 0x27! Verifique SDA/SCL/VCC/GND.");
    }
}

static void estadoLeds()
{
    if (obterEstadoAr())
    {
        estadoLedVerde = true;
        estadoLedVermelho = false;
    }
    else
    {
        estadoLedVerde = false;
        estadoLedVermelho = true;
    }

    digitalWrite(LED_VERDE, estadoLedVerde ? HIGH : LOW);
    digitalWrite(LED_VERMELHO, estadoLedVermelho ? HIGH : LOW);
}

static void botaoPressionado()
{
    estadoAtualBotao = digitalRead(PINO_BOTAO_DISPLAY);
    if (estadoAtualBotao == LOW && ultimoEstadoBotao == HIGH &&
        (millis() - ultimoDebounceBotao_ms >= 200))
    {
        ultimoDebounceBotao_ms = millis();
        Serial.println("[Display] Botao pressionado!");
        avancarTelaManual();
    }
    ultimoEstadoBotao = estadoAtualBotao;
}

static void escreverLinhaLcd(uint8_t linha, const char *texto)
{
    if (!lcdDisponivel) return;
    char buffer[17];
    snprintf(buffer, sizeof(buffer), "%-16.16s", texto);
    lcd.setCursor(0, linha);
    lcd.print(buffer);
}

void avancarTelaManual()
{
    telaAtual = (telaAtual + 1) % 2;
    ultimaTrocaTela = millis();
    forcarAtualizacaoLcd = true;
}

void atualizarDisplay(const EstadoSistema &estado)
{
    botaoPressionado();
    estadoLeds();

    if (millis() - ultimaTrocaTela >= INTERVALO_TELA_MS)
    {
        telaAtual = (telaAtual + 1) % 2;
        ultimaTrocaTela = millis();
        forcarAtualizacaoLcd = true;
    }

    if (!forcarAtualizacaoLcd && (millis() - ultimaAtualizacaoLcd_ms < INTERVALO_REDRAW_LCD_MS))
    {
        return;
    }
    ultimaAtualizacaoLcd_ms = millis();
    forcarAtualizacaoLcd = false;

    if (estado.erroDHT)
    {
        escreverLinhaLcd(0, "ERRO: SENSOR DHT");
        escreverLinhaLcd(1, "MODO SEGUR. 23C");
        return;
    }

    if (estado.alertaCritico)
    {
        escreverLinhaLcd(0, "ALERTA! VERIFIC.");
        escreverLinhaLcd(1, "CALOR/UMID ALTA");
        return;
    }

    if (!estado.wifiConectado)
    {
        escreverLinhaLcd(0, "AVISO: SEM WIFI");
        escreverLinhaLcd(1, "MODO OFFLINE");
        return;
    }

    if (estado.erroAPI)
    {
        escreverLinhaLcd(0, "AVISO: FALHA API");
        escreverLinhaLcd(1, "CACHE CLIMA ATIV");
        return;
    }

    char linha0[17];
    char linha1[17];

    if (telaAtual == 0)
    {
        char strIn[6];
        char strEx[6];

        if (isnan(estado.tempInterna))
        {
            snprintf(strIn, sizeof(strIn), "--.-");
        }
        else
        {
            snprintf(strIn, sizeof(strIn), "%4.1f", estado.tempInterna);
        }

        if (isnan(estado.tempExterna))
        {
            snprintf(strEx, sizeof(strEx), "--.-");
        }
        else
        {
            snprintf(strEx, sizeof(strEx), "%4.1f", estado.tempExterna);
        }

        snprintf(linha0, sizeof(linha0), "In:%sC Ex:%s", strIn, strEx);

        if (estado.arLigado)
        {
            snprintf(linha1, sizeof(linha1), "AC:LIG Alv:%2.0fC", estado.tempAlvo);
        }
        else
        {
            snprintf(linha1, sizeof(linha1), "AC:DES Alv:--C");
        }
    }
    else
    {
        if (isnan(estado.umidadeInterna))
        {
            snprintf(linha0, sizeof(linha0), "Um:--%%  PIR:%s", estado.presencaDetectada ? "SIM" : "NAO");
        }
        else
        {
            snprintf(linha0, sizeof(linha0), "Um:%3.0f%% PIR:%s", estado.umidadeInterna, estado.presencaDetectada ? "SIM" : "NAO");
        }
        snprintf(linha1, sizeof(linha1), "T:%-5.5s %s", estado.turnoNtp.c_str(), estado.horaAtual.c_str());
    }

    escreverLinhaLcd(0, linha0);
    escreverLinhaLcd(1, linha1);
}