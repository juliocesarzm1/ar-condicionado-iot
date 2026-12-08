#include <Arduino.h>

#include "api_clima.h"

void apiClima::climaInfo(int id)
{
    String jsonClima = pedirDadosClimaApi();

    JsonDocument docClima;
    JsonDocument filtroClima;

    filtroClima["current"]["temperature_2m"] = true;
    filtroClima["current"]["relative_humidity_2m"] = true;

    DeserializationError codigoStatusJson = deserializeJson(docClima, jsonClima, DeserializationOption::Filter(filtroClima));

    float temperaturaAtual = docClima["current"]["temperature_2m"] | 0.0f;
    float umidadeDoAr = docClima["current"]["relative_humidity_2m"] | 0.0f;

    Serial.printf("\n\r================================\n\r");
    Serial.printf("Temperatura: %.1f", temperaturaAtual);
    Serial.printf("Umidade: %.0f", umidadeDoAr);

    if (codigoStatusJson)
    {
        Serial.printf("Erro ao desserializar JSON: %s\n\r", codigoStatusJson.c_str());
        return;
    }
}

String apiClima::pedirDadosClimaApi()
{
    String resposta = "";

    WiFiClientSecure client;
    client.setInsecure();

    HTTPClient httpClima;

    httpClima.begin(client, enderecoApi);

    int HTTPCode = httpClima.GET();

    if (HTTPCode != 200)
    {
        resposta = "Erro ao consultar a URL: " + String(HTTPCode);
        httpClima.end();
        return resposta;
    }

    resposta = httpClima.getString();
    httpClima.end();
    return resposta;
}