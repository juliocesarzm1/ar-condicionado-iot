#ifndef AWS_MQTT
#define AWS_MQTT

#include <Arduino.h>
#include "secrets.h"
#include "sensores.h"

class aws_mqtt
{
private:
    #define CERT_CA "/certs/AmazonRootCA1_projeto1S.pem"
    #define CERT_DISPOSITIVO "/certs/dispositivo_projeto1S.crt"
    #define CERT_CHAVE "/certs/private_projeto1S.key"
    #define NOME_PORTAL "Portal_Tellini"
    #define SENHA_PORTAL nullptr
   
public:
    void iniciarConexao();
    void aoConectarMQTT();
    void aoDesconectarMQTT();
    void aoReceberMensagemMQTT(const char *topico, const String &mensagem);
    void enviarTelemetria();
};

#endif
