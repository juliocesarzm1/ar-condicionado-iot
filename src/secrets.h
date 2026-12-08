#ifndef SECRETS_H
#define SECRETS_H
#include <Arduino.h>

const char WIFI_SSID[] = "Portal_MesaPeach";
const char* WIFI_PASSWORD = nullptr;

const char AWS_IOT_ENDPOINT[] = "a2akfq9afge8ft-ats.iot.us-east-1.amazonaws.com";
const char DISPOSITIVO[] = "esp32-mesa-peach";
const int PORTA_BROKER = 8883;
const uint32_t INTERVALO_ENVIO_MS = 5000;

#define BASE_TOPICO "senai134/Tellini"

const char *TOPICO_PUB[] = {
    BASE_TOPICO "/telemetria", 
    BASE_TOPICO "/resposta",   
};

const char *TOPICO_SUB[] = {
    BASE_TOPICO "/comando",
};
const char TOPICO_SHADOW_UPD[] = "$aws/things/esp32-mesa-peach/shadow/update";
const char TOPICO_SHADOW_DLT[] = "$aws/things/esp32-mesa-peach/shadow/update/delta";

#endif