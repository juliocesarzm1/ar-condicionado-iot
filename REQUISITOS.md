# Documento de Requisitos — Sistema IoT de Ar-Condicionado Inteligente

**Turma:**  
**Data:** Dezembro de 2026  

---

## 1. Visão Geral e Objetivo do Projeto
*(Responsável: Pessoa 1 — Hardware & Acabamento)*

* **Problema a ser resolvido:** [Descrever o desperdício de energia e desconforto térmico causados pelo controle manual de climatização]
* **Objetivo da solução:** [Explicar como o ESP32 automatiza o ar-condicionado cruzando sensores locais, previsão do tempo e calendário]
* **Cenário de aplicação:** [Ambiente corporativo / sala de aula / residencial]

---

## 2. Levantamento de Hardware e Componentes
*(Responsável: Pessoa 1 — Hardware & Acabamento)*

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

## 3. Requisitos do Módulo de Interface Local (Display LCD I2C)
### Requisitos Funcionais (RF)
* **RF-DISP-01 (Exibição de Leituras Ambientais):** O display LCD 16x2 deve exibir a temperatura interna (`In`), a temperatura externa (`Ex`), a temperatura alvo definida (`°C`) e a umidade relativa do ar (`%`).
* **RF-DISP-02 (Alternância Automática e Manual de Telas):** O sistema deve alternar automaticamente a cada 4 segundos entre a tela principal (Temperaturas e Modo/Alvo) e a tela secundária (Umidade, Presença PIR, Modo Noite e Feriado), permitindo também o avanço manual imediato através de um botão físico.
* **RF-DISP-03 (Hierarquia de Avisos Críticos):** O display deve sobrepor as telas normais para exibir alertas prioritários na seguinte ordem de severidade:
  1. Falha de leitura no sensor DHT (`ERRO: SENSOR DHT` / `MODO SEGUR. 23C`);
  2. Alerta ambiental crítico (`ALERTA! VERIFIC.` / `CALOR/UMID ALTA`);
  3. Perda de conexão com a rede (`AVISO: SEM WIFI` / `MODO OFFLINE`);
  4. Indisponibilidade da API externa (`AVISO: FALHA API` / `CACHE CLIMA ATIV`).
* **RF-DISP-04 (Estado de Operação):** O visor deve indicar claramente o modo de operação atual do ar-condicionado na linha inferior da tela principal.

### Requisitos Não Funcionais (RNF)
* **RNF-DISP-01 (Comunicação I2C):** O display deve comunicar com o **ESP32-S3** via protocolo I2C (endereço padrão `0x27`), utilizando os pinos `PIN_SDA` e `PIN_SCL` configurados no firmware.
* **RNF-DISP-02 (Atualização Não Bloqueante):** A temporização de troca de telas e atualização do ecrã deve ser controlada via `millis()` sem o uso de `delay()` bloqueante, garantindo resposta imediata ao botão e aos demais módulos.
* **RNF-DISP-03 (Legibilidade):** As mensagens devem ser formatadas com tamanho fixo (`16 colunas por 2 linhas`) sem cortes de palavras essenciais ou caracteres residuais de telas anteriores.
---

## 4. Integrações com APIs Externas
*(Responsável: Pessoa 3 — APIs & Regras de Negócio)*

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
*(Responsável: Pessoa 3 — APIs & Regras de Negócio)*

* **RN01 (Ocupação):** O ar-condicionado só pode ser ligado automaticamente se houver presença detectada (`PIR == 1`) nos últimos [X] minutos.
* **RN02 (Conforto Térmico):** Com presença ativa, o ar-condicionado liga se a temperatura interna for superior a [24°C] e desliga ao atingir [21°C] (histerese).
* **RN03 (Eficiência Térmica Externa):** Se a temperatura externa for inferior a [18°C], o sistema prioriza ventilação/desligamento do compressor.
* **RN04 (Feriados e Horário):** Em feriados nacionais (BrasilAPI) ou baixa luminosidade noturna (`LDR` abaixo do limiar sem presença), o sistema entra em modo econômico.
* **RN05 (Alerta Inteligente):** Caso a temperatura interna suba continuamente por [X] minutos mesmo com o ar ligado (indicando porta/janela aberta), disparar alerta crítico no LCD e na nuvem.
* **RN06 (Prioridade de Comando Remoto/Manual):** Comandos recebidos via MQTT (`/comando`) ou botão físico sobrescrevem a automação por [X] minutos.

---

## 6. Arquitetura em Nuvem (AWS IoT Core & DynamoDB)
*(Responsável: Pessoa 4 — AWS & Credenciais)*

* **Autenticação:** Certificados X.509 (Device Certificate, Private Key e Amazon Root CA 1) armazenados exclusivamente em `src/secrets.cpp` (ignorado pelo Git).
* **Tópicos MQTT:**
  * Publicação de telemetria: `iot/ar-condicionado/telemetria`
  * Assinatura de comandos remotos: `iot/ar-condicionado/comando`
  * Publicação de resposta de comando: `iot/ar-condicionado/resposta`
  * Device