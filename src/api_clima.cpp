#include <Arduino.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include <WiFi.h>

const char *nomeRedeWiFi = "SENAI EDUCACIONAL";
const char *senhaRedeWiFi = "info@134";
String enderecoApi = "https://api.open-meteo.com/v1/forecast?latitude=-23.6231&longitude=-46.5511&current=temperature_2m,relative_humidity_2m,apparent_temperature,precipitation,weather_code,wind_speed_10m&daily=temperature_2m_max,temperature_2m_min,precipitation_probability_max&timezone=America%2FSao_Paulo";

void climaInfo(int id);
String pedirDadosClimaApi();

void climaInfo(int id)
{
  randomSeed(esp_random());
  String jsonClima = pedirDadosClimaApi();

  JsonDocument docClima;
  JsonDocument filtroClima;

  filtroClima["current"]["temperature_2m"] = true;
  filtroClima["current"]["relative_humidity_2m"] = true;
  filtroClima["current"]["apparent_temperature"] = true;

  DeserializationError codigoStatusJson = deserializeJson(docClima, jsonClima, DeserializationOption::Filter(filtroClima));

  float temperaturaAtual = docClima["current"]["temperature_2m"] | 0.0f;
  float umidadeDoAr = docClima["current"]["relative_humidity_2m"] | 0.0f;
  float sensaçãoTérmica = docClima["current"]["apparent_temperature"] | 0.0f;

  Serial.printf("\n\r================================\n\r");
  Serial.printf("Temperatura: %.1f", temperaturaAtual);
  Serial.printf("Umidade: %.0f", umidadeDoAr);
  Serial.printf("Sensação Térmica: %.1f", sensaçãoTérmica);

  if (codigoStatusJson)
  {
    Serial.printf("Erro ao desserializar JSON: %s\n\r", codigoStatusJson.c_str());
    return;
  }
}

String pedirDadosClimaApi()
{
    WiFiClientSecure client;
    client.setInsecure();
    HTTPClient httpClima;
    httpClima.begin(client, enderecoApi); 
}