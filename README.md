# ar-condicionado-iot
Sistema IoT com ESP32 para automação inteligente de ar-condicionado baseado em sensores ambientais, API de clima e AWS IoT Core.

## Funcionalidades

### Climatização e Automação
- **Monitoramento ambiental em tempo real:** Leitura de temperatura e umidade interna via sensor **DHT22** (GPIO 4).
- **Previsão do tempo externa:** Consulta periódica à API **Open-Meteo** (sem necessidade de chave de API) para cruzar o clima externo com o ambiente interno.
- **Controle Infravermelho (Fujitsu):** Envio de comandos IR (GPIO 6) com disparo apenas na mudança de estado, evitando acionamentos repetitivos.
- **Modos inteligentes com prioridade manual:** Alternância automática entre *Turbo* (Cool 21 °C), *Eco* (Cool 24 °C), *Seco* (Dry) e *Desligado*, com trava automática quando um comando manual é enviado via MQTT.
- **Interface local:** Exibição de temperatura interna, umidade, clima externo, status de conexão e modo ativo no **display**.

## Diagrama do Projeto

```text
ar-condicionado-iot/
├── platformio.ini                
├── data/
│   └── certs/                      ← Gravado na flash via "Upload Filesystem Image" (NUNCA vai para o GitHub)
│       ├── AmazonRootCA1.pem
│       ├── certificate.pem.crt
│       └── private.pem.key
├── include/
│   ├── secrets.h                   ← Credenciais Wi-Fi, endpoint AWS e tópicos (NUNCA vai para o GitHub)
│   ├── sensores.h                  ← Protótipos do DHT22 e controle IR Fujitsu
│   ├── display.h                   ← Protótipos de atualização da tela
│   ├── aws_mqtt.h                  ← Protótipos de conexão MQTT, Shadow e fila offline
│   └── api_clima.h                 ← Protótipos da consulta à API Open-Meteo
└── src/
    ├── main.cpp                    ← Loop principal não-bloqueante e lógica dos modos do ar-condicionado
    ├── sensores.cpp                ← Implementação da leitura do DHT22 e emissão IR
    ├── display.cpp                 ← Renderização dos dados e status no display
    ├── aws_mqtt.cpp                ← Gerenciamento Wi-Fi, Portal AP, mTLS AWS IoT e callbacks MQTT
    └── api_clima.cpp               ← Requisições HTTP/JSON para clima externo
