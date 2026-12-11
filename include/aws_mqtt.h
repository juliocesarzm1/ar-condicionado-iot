#ifndef AWS_MQTT_H
#define AWS_MQTT_H

#include <Arduino.h>

void iniciarConexao();
void atualizarConexao();
void enviarTelemetria();
void abrirPortalConfiguracao();
bool portalEstaAtivo();

#endif
