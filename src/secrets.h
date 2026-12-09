#ifndef SECRETS_H
#define SECRETS_H
#include <Arduino.h>

// Preencha com o SSID e a senha da sua rede Wi-Fi
const char WIFI_SSID[] = "SUA_REDE_WIFI";
const char WIFI_PASSWORD[] = "SUA_SENHA_WIFI";

// Credenciais do portal AP de emergencia (caso o Wi-Fi configurado falhe)
const char PORTAL_AP_SSID[] = "Portal_MesaPeach";
const char* const PORTAL_AP_PASSWORD = nullptr;

const char AWS_IOT_ENDPOINT[] = "a2akfq9afge8ft-ats.iot.us-east-1.amazonaws.com";
const char DISPOSITIVO[] = "esp32-mesa-peach";
const int PORTA_BROKER = 8883;
const uint32_t INTERVALO_ENVIO_MS = 5000;

#define BASE_TOPICO "senai134/Tellini"

extern const char *TOPICO_PUB[2];
extern const char *TOPICO_SUB[2];

const char TOPICO_SHADOW_UPD[] = "$aws/things/esp32-mesa-peach/shadow/update";
const char TOPICO_SHADOW_DLT[] = "$aws/things/esp32-mesa-peach/shadow/update/delta";

#endif