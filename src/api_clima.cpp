#include <Arduino.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include <WiFi.h>
#include "api_clima.h"

String enderecoApi = "https://api.open-meteo.com/v1/forecast?latitude=-23.6231&longitude=-46.5511&current=temperature_2m,relative_humidity_2m,apparent_temperature,precipitation,weather_code,wind_speed_10m&daily=temperature_2m_max,temperature_2m_min,precipitation_probability_max&timezone=America%2FSao_Paulo";

void climaInfo(int id) {
    randomSeed(esp_random());
    String jsonClima = pedirDadosClimaApi();

    if (jsonClima.isEmpty()) {
        Serial.println("Erro: resposta vazia da API de clima.");
        return;
    }

    JsonDocument docClima;
    JsonDocument filtroClima;

    filtroClima["current"]["temperature_2m"] = true;
    filtroClima["current"]["relative_humidity_2m"] = true;
    filtroClima["current"]["apparent_temperature"] = true;

    DeserializationError codigoStatusJson = deserializeJson(docClima, jsonClima, DeserializationOption::Filter(filtroClima));

    if (codigoStatusJson) {
        Serial.printf("Erro ao desserializar JSON: %s\n", codigoStatusJson.c_str());
        return;
    }

    float temperaturaAtual = docClima["current"]["temperature_2m"] | 0.0f;
    float umidadeDoAr = docClima["current"]["relative_humidity_2m"] | 0.0f;
    float sensacaoTermica = docClima["current"]["apparent_temperature"] | 0.0f;

    Serial.println("\n================================");
    Serial.printf("Temperatura: %.1f C\n", temperaturaAtual);
    Serial.printf("Umidade: %.0f %%\n", umidadeDoAr);
    Serial.printf("Sensacao Termica: %.1f C\n", sensacaoTermica);
}

String pedirDadosClimaApi() {
    WiFiClientSecure client;
    client.setInsecure();
    HTTPClient httpClima;
    httpClima.begin(client, enderecoApi);

    int httpCode = httpClima.GET();
    String payload = "";

    if (httpCode > 0) {
        payload = httpClima.getString();
    } else {
        Serial.printf("Falha HTTP API Clima: %d\n", httpCode);
    }

    httpClima.end();
    return payload;
}