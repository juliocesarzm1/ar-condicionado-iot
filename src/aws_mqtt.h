#ifndef AWS_MQTT
#define AWS_MQTT

#include <Arduino.h>
#include "sensores.h"

class aws_mqtt
{
private:
    #define BROKER "a17p8x822d2g7f-ats.iot.us-east-1.amazonaws.com"
    #define PORTA_BROKER 8883
    #define CLIENT_ID "esp32-mesaPeach"
    #define CERT_CA "/certs/AmazonRootCA1_projeto1S.pem"
    #define CERT_DISPOSITIVO "/certs/dispositivo_projeto1S.crt"
    #define CERT_CHAVE "/certs/private_projeto1S.key"
    #define BASE_TOPICO "senai134/mesaPeach"
    const uint32_t INTERVALO_ENVIO_MS = 5000;

public:
    void iniciarConexao();
    void aoConectarMQTT();
    void aoDesconectarMQTT();
    void aoReceberMensagemMQTT(const char *topico, const String &mensagem);
    void enviarTelemetria();
};

#endif
