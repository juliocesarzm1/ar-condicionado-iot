#ifndef SECRETS_H
#define SECRETS_H

const char WIFI_SSID[] = "NOME_DA_REDE_WIFI";
const char WIFI_PASSWORD[] = "SENHA_DO_WIFI";

const char AWS_IOT_ENDPOINT[] = "a2akfq9afge8ft-ats.iot.us-east-1.amazonaws.com";
const char DISPOSITIVO[] = "esp32-mesa-peach";

const char TOPICO_TELEMETRIA[] = "senai134/esp32-mesa-peach/telemetria";
const char TOPICO_COMANDO[]    = "senai134/esp32-mesa-peach/comando";
const char TOPICO_RESPOSTA[]   = "senai134/esp32-mesa-peach/resposta";
const char TOPICO_SHADOW_UPD[] = "$aws/things/esp32-mesa-peach/shadow/update";
const char TOPICO_SHADOW_DLT[] = "$aws/things/esp32-mesa-peach/shadow/update/delta";

#endif