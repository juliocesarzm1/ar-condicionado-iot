#ifndef API_CLIMA
#define API_CLIMA

#include <Arduino.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include <WiFi.h>

class apiClima
{
    public: 
    String enderecoApi = "https://api.open-meteo.com/v1/forecast?latitude=-23.6231&longitude=-46.5511&current=temperature_2m,relative_humidity_2m,apparent_temperature,precipitation,weather_code,wind_speed_10m&daily=temperature_2m_max,temperature_2m_min,precipitation_probability_max&timezone=America%2FSao_Paulo";
    void climaInfo(int id);

    private:
    String pedirDadosClimaApi();
};

#endif