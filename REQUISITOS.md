# Documento de Requisitos — Sistema IoT de Ar-Condicionado Inteligente

**Turma:**  
**Data:** Dezembro de 2026  

---

## 1. Visão Geral e Objetivo do Projeto
*(Responsável: Julio Cesar — Hardware & Acabamento)*

* **Problema a ser resolvido:** [Descrever o desperdício de energia e desconforto térmico causados pelo controle manual de climatização]
* **Objetivo da solução:** [Explicar como o ESP32 automatiza o ar-condicionado cruzando sensores locais, previsão do tempo e calendário]
* **Cenário de aplicação:** [Ambiente corporativo / sala de aula / residencial]

---

## 2. Levantamento de Hardware e Componentes
*(Responsável: Julio Cesar — Hardware & Acabamento)*

| Componente | Modelo / Especificação | Pino(s) no ESP32 | Função no Sistema |
| :--- | :--- | :--- | :--- |
| Microcontrolador | ESP32 DevKit V1 | — | Processamento, Wi-Fi e comunicação MQTT |
| Sensor de Temp/Umidade | DHT22 | GPIO [X] | Leitura da temperatura e umidade interna |
| Sensor de Presença | PIR HC-SR501 | GPIO [X] | Detecção de ocupação no ambiente |
| Sensor de Luminosidade | LDR + Resistor 10kΩ | GPIO [X] (ADC) | Identificação de período diurno/noturno |
| Display | LCD 16x2 ou 20x4 I2C | SDA: GPIO 21 / SCL: GPIO 22 | Exibição de status local, temperatura e alertas |
| Atuador 1 (Ar-Condicionado) | LED [Cor] + Resistor 220Ω | GPIO [X] | Simula o compressor/estado do ar-condicionado |
| Atuador 2 (Alerta/Status) | LED [Cor] + Resistor 220Ω | GPIO [X] | Sinalização visual de alertas ou modo econômico |
| Entrada Manual | Push-Button | GPIO [X] | Alternância manual de modo / override |

---

## 3. Requisitos Funcionais (RF)
*(Responsável: João Pedro — Display & Tratamento de Falhas)*

* **RF01 — Monitoramento Ambiental Interno:** O sistema deve ler periodicamente a temperatura, umidade, presença e luminosidade do ambiente.
* **RF02 — Consulta de Dados Externos:** O sistema deve consultar a temperatura externa (Open-Meteo) e verificar dias úteis/feriados (BrasilAPI).
* **RF03 — Automação da Climatização:** O sistema deve ligar, desligar ou ajustar o estado do ar-condicionado com base na matriz de regras de negócio.
* **RF04 — Interface Local (Display LCD):** O sistema deve exibir no display LCD as leituras atuais, o estado do ar-condicionado e eventuais mensagens de falha.
* **RF05 — Acionamento Manual (Override):** O sistema deve permitir alternar o modo de operação localmente por meio do botão físico.
* **RF06 — Telemetria em Nuvem (MQTT):** O sistema deve publicar os dados dos sensores e o estado atual no AWS IoT Core.
* **RF07 — Sincronização de Estado (Device Shadow):** O sistema deve manter os estados `reported` e `desired` sincronizados com o AWS IoT Device Shadow.
* **RF08 — Comandos Remotos:** O sistema deve receber comandos via tópico MQTT dedicado e publicar a confirmação de execução.
* **RF09 — Persistência Histórica:** Os dados de telemetria filtrados e enriquecidos devem ser armazenados no Amazon DynamoDB.

---

## 4. Integrações com APIs Externas
*(Responsável: Henrique — APIs & Regras de Negócio)*

* **API 1 — Clima Atual (Open-Meteo):**
  * **Endpoint:** `https://api.open-meteo.com/v1/forecast?latitude=-23.62&longitude=-46.55¤t=temperature_2m`
  * **Dados extraídos:** Temperatura externa atual (`current.temperature_2m`).
  * **Frequência de consulta:** A cada [X] minutos.
* **API 2 — Calendário / Feriados Nacionais (BrasilAPI):**
  * **Endpoint:** `https://brasilapi.com.br/api/feriados/v1/2026`
  * **Dados extraídos:** Lista de datas de feriados nacionais para bloqueio de acionamento automático fora de expediente.
  * **Frequência de consulta:** 1 vez na inicialização / a cada 24 horas.

---

## 5. Regras de Negócio (RN)
*(Responsável: Henrique — APIs & Regras de Negócio)*

* **RN01 (Ocupação):** O ar-condicionado só pode ser ligado automaticamente se houver presença detectada (`PIR == 1`) nos últimos [X] minutos.
* **RN02 (Conforto Térmico):** Com presença ativa, o ar-condicionado liga se a temperatura interna for superior a [24°C] e desliga ao atingir [21°C] (histerese).
* **RN03 (Eficiência Térmica Externa):** Se a temperatura externa for inferior a [18°C], o sistema prioriza ventilação/desligamento do compressor.
* **RN04 (Feriados e Horário):** Em feriados nacionais (BrasilAPI) ou baixa luminosidade noturna (`LDR` abaixo do limiar sem presença), o sistema entra em modo econômico.
* **RN05 (Alerta Inteligente):** Caso a temperatura interna suba continuamente por [X] minutos mesmo com o ar ligado (indicando porta/janela aberta), disparar alerta crítico no LCD e na nuvem.
* **RN06 (Prioridade de Comando Remoto/Manual):** Comandos recebidos via MQTT (`/comando`) ou botão físico sobrescrevem a automação por [X] minutos.

---

## 6. Arquitetura em Nuvem (AWS IoT Core & DynamoDB)
*(Responsável: Luy — AWS & Credenciais)*

* **Autenticação:** Certificados X.509 (Device Certificate, Private Key e Amazon Root CA 1) armazenados exclusivamente em `src/secrets.cpp` (ignorado pelo Git).
* **Tópicos MQTT:**
  * Publicação de telemetria: `iot/ar-condicionado/telemetria`
  * Assinatura de comandos remotos: `iot/ar-condicionado/comando`
  * Publicação de resposta de comando: `iot/ar-condicionado/resposta`
  * Device