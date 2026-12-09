#ifndef SECRETS_H
#define SECRETS_H

const char WIFI_SSID[] = "SENAI EDUCACIONAL";
const char WIFI_PASSWORD[] = "info@134";

const char AWS_IOT_ENDPOINT[] = "a2akfq9afge8ft-ats.iot.us-east-1.amazonaws.com";
const int AWS_IOT_PORT = 8883;
const char DISPOSITIVO[] = "esp32-mesa-peach";

const char CERT_CA_PATH[] = "/certs/AmazonRootCA1_projeto1S.pem";
const char CERT_DISPOSITIVO_PATH[] = "/certs/dispositivo_projeto1S.crt";
const char CERT_CHAVE_PATH[] = "/certs/private_projeto1S.key";

const char TOPICO_TELEMETRIA[] = "senai134/esp32-mesa-peach/telemetria";
const char TOPICO_COMANDO[]    = "senai134/esp32-mesa-peach/comando";
const char TOPICO_RESPOSTA[]   = "senai134/esp32-mesa-peach/resposta";
const char TOPICO_SHADOW_UPD[] = "$aws/things/esp32-mesa-peach/shadow/update";
const char TOPICO_SHADOW_DLT[] = "$aws/things/esp32-mesa-peach/shadow/update/delta";

#endif
