#include <Arduino.h>
#include "sensores.h"

void setup() {
    Serial.begin(115200);
    delay(1500);
    Serial.println("\n--- INICIANDO TESTE DHT22 ---");

    inicializarSensores();
}

void loop() {
    DadosSensores dados = lerSensores();

    Serial.printf("Temp: %.1f C | Umid: %.1f %%\n",
                  dados.temperatura,
                  dados.umidade);

    delay(2500);
}