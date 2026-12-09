# REQUISITOS.md — Sistema IoT de Ar-Condicionado Inteligente

**Curso:** Técnico em Desenvolvimento de Sistemas — SENAI  
**Turma: Dev1S**  
**Integrantes: Júlio César, Henrique Jordão, Luy Tellini, Gustavo Anthony, João Pedro**  
**Data:** 07/12/2026

---

## 1. Problema

Nas salas de aula e laboratórios do SENAI, os aparelhos de ar-condicionado frequentemente permanecem ligados em salas vazias, fora do horário de aula, em feriados ou operando em temperaturas muito baixas mesmo quando o clima externo já está ameno. Esse uso sem controle gera desperdício de energia elétrica, desgaste prematuro dos equipamentos e desconforto térmico para alunos e professores.

O sistema resolve esse problema automatizando o monitoramento ambiental e o controle do ar-condicionado com um microcontrolador ESP32 integrado a sensores locais, APIs climáticas/calendário e serviços em nuvem da AWS, garantindo climatização apenas quando há ocupação real e necessidade térmica.

---

## 2. Partes Interessadas

- **Usuários Diretos (Alunos e Docentes):** Utilizam as salas de aula e se beneficiam do conforto térmico automático.
- **Equipe de Manutenção Predial / Infraestrutura SENAI:** Mantém o hardware instalado, acompanha alertas de falha (como queda de eficiência térmica por janela/porta aberta) e monitora o consumo operacional.
- **Gestão Escolar / Coordenação:** Beneficia-se da redução de custos com energia elétrica e dos registros históricos armazenados na nuvem para auditoria.
- **Equipe de Desenvolvimento (Grupo):** Responsável pela montagem do circuito, programação no ESP32, integração com APIs e configuração da arquitetura AWS.

---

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
<<<<<<< HEAD
* **RNF-DISP-01 (Comunicação I2C):** O display deve comunicar com o **ESP32-S3** via protocolo I2C (endereço padrão `0x27`), utilizando os pinos `PIN_SDA` e `PIN_SCL` configurados no firmware.
* **RNF-DISP-02 (Atualização Não Bloqueante):** A temporização de troca de telas e atualização do ecrã deve ser controlada via `millis()` sem o uso de `delay()` bloqueante, garantindo resposta imediata ao botão e aos demais módulos.
* **RNF-DISP-03 (Legibilidade):** As mensagens devem ser formatadas com tamanho fixo (`16 colunas por 2 linhas`) sem cortes de palavras essenciais ou caracteres residuais de telas anteriores.
---
=======
* **RNF-DISP-01 (Comunicação I2C):** O display deve comunicar com o ESP32 via protocolo I2C (endereço padrão `0x27`), utilizando os pinos `GPIO 21` (SDA) e `GPIO 22` (SCL).
* **RNF-DISP-02 (Atualização Não Bloqueante):** A taxa de atualização do ecrã deve ser controlada por temporização via `millis()` (intervalo de 500 ms) para evitar *flickering* e não bloquear a execução dos demais módulos.
* **RNF-DISP-03 (Legibilidade):** As mensagens devem respeitar o limite físico de 16 colunas por 2 linhas sem cortes de palavras essenciais ou caracteres residuais de telas anteriores.
>>>>>>> 7c222c7d98bc77713baaa615e779cb32adf9cfee

## 3. Lista de Materiais (Hardware)

| Componente | Modelo / Especificação | Pino(s) no ESP32-S3 | Função no Sistema |
| :--- | :--- | :--- | :--- |
| Microcontrolador | ESP32-S3 DevKitC-1 | — | Processamento, Wi-Fi e comunicação MQTT com TLS |
| Sensor de Temp. e Umidade | DHT22 | GPIO 4 | Leitura da temperatura e umidade interna da sala |
| Sensor de Presença | PIR HC-SR501 | GPIO 15 | Detecção de presença/ocupação na sala de aula |
| Sensor de Luminosidade | LDR + Resistor 10kΩ | GPIO 1 (ADC) | Identificação de iluminação interna / período noturno |
| Display | LCD 16x2 com módulo I2C | SDA: GPIO 8 / SCL: GPIO 9 | Exibição das leituras, dados da API, status Wi-Fi/AWS e alertas |
| Atuador 1 (Ar-Condicionado) | LED Verde + Resistor 220Ω (ou Módulo Relé) | GPIO 5 | Indica/aciona o estado ligado/desligado do ar-condicionado |
| Atuador 2 (Status / Alerta) | LED Vermelho + Resistor 220Ω | GPIO 6 | Sinalização visual de alerta crítico ou falha de conexão |
| Entrada Manual | Push-Button | GPIO 7 | Alternância de tela no LCD / acionamento manual (override) |

---

## 4. Requisitos Funcionais (RF)

- **RF01 (Exibição de Leituras Ambientais no LCD):** O display LCD 16x2 deve exibir a temperatura interna (`In`), a temperatura externa (`Ex`), a temperatura alvo definida (`°C`) e a umidade relativa do ar (`%`).
- **RF02 (Alternância Automática e Manual de Telas):** O sistema deve alternar automaticamente a cada 4 segundos entre a tela principal (Temperaturas e Modo/Alvo) e a tela secundária (Umidade, Presença PIR, Modo Noite e Feriado), permitindo também o avanço manual imediato por toque curto no botão físico (`GPIO 7`).
- **RF03 (Estado de Operação e Conectividade):** O visor deve indicar claramente o modo de operação atual do ar-condicionado e o estado de conexão com Wi-Fi e AWS IoT Core.
- **RF04 (Hierarquia de Avisos Críticos e Tratamento de Falhas):** O display deve sobrepor as telas normais para exibir alertas prioritários na seguinte ordem de severidade:
  1. Falha de leitura no sensor DHT (`ERRO: SENSOR DHT` / `MODO SEGUR. 23C`);
  2. Alerta ambiental crítico (`ALERTA! VERIFIC.` / `CALOR/UMID ALTA`);
  3. Perda de conexão com a rede (`AVISO: SEM WIFI` / `MODO OFFLINE`);
  4. Indisponibilidade da API externa (`AVISO: FALHA API` / `CACHE CLIMA ATIV`).
- **RF05:** 
- **RF06:** 
- **RF07:** 
- **RF08:** 
- **RF09:** 
- **RF10:** 

---

## 5. Requisitos Não Funcionais (RNF)

- **RNF01 (Segurança):** 
- **RNF02 (Desempenho e Atualização Não Bloqueante):** A temporização de troca de telas e atualização do display LCD deve ser controlada via `millis()` sem o uso de `delay()` bloqueante, evitando *flickering* e garantindo resposta imediata ao botão e aos demais módulos.
- **RNF03 (Disponibilidade e Tolerância a Falhas):** Em caso de falha nos sensores ou perda de conexão com a internet/API, o sistema deve manter a operação local segura e sinalizar o aviso correspondente no LCD.
- **RNF04 (Usabilidade e Legibilidade):** As mensagens exibidas no LCD devem respeitar o limite físico de 16 colunas por 2 linhas com formatação fixa, sem cortes de palavras essenciais ou caracteres residuais de telas anteriores.
- **RNF05 (Manutenibilidade e Comunicação I2C):** O display deve comunicar com o ESP32-S3 via protocolo I2C (endereço padrão `0x27`) nos pinos `GPIO 8` (SDA) e `GPIO 9` (SCL), permitindo fácil substituição e diagnóstico via monitor serial.
- **RNF06 (Custo):**

## 6. Regras de Negócio (RN)

- **RN01 (Ocupação Obrigatória):** 
- **RN02 (Conforto Térmico com Histerese):** 
- **RN03 (Eficiência Térmica Externa):**
- **RN04 (Bloqueio em Feriados e Período Noturno):**.
- **RN05 (Alerta de Eficiência / Porta Aberta):**
- **RN06 (Prioridade Manual / Remota):** 
---

## 7. Histórias de Usuário

- **US01 — Monitoramento Local em Sala**
  - **Como** docente, **quero** visualizar a temperatura interna, externa e o status do ar-condicionado no display LCD, **para** saber rapidamente se o ambiente está climatizado e conectado.
  - **Critérios de Aceitação:**
    - O LCD exibe temperatura interna, umidade e temperatura externa atualizadas a cada 2,5 segundos.
    - O LCD indica claramente se o Wi-Fi e o AWS IoT Core estão conectados.

- **US02 — Acionamento Manual por Botão**
  - **Como** usuário da sala, **quero** pressionar um botão físico para alternar a tela do LCD ou forçar o estado do ar-condicionado, **para** ter controle imediato em situações excepcionais.
  - **Critérios de Aceitação:**
    - Um toque curto alterna entre as informações exibidas no LCD.
    - Um toque longo (2 segundos) alterna o estado do ar-condicionado manualmente e atualiza o LED indicador.

- **US03 — Economia Automática de Energia**
  - **Como** gestor escolar, **quero** que o ar-condicionado desligue automaticamente quando a sala estiver vazia, em feriados ou quando o clima externo estiver frio, **para** reduzir o consumo de energia elétrica.
  - **Critérios de Aceitação:**
    - Após 10 minutos sem detecção no sensor PIR, o LED/relé do ar-condicionado desliga automaticamente.
    - Em data listada como feriado na BrasilAPI ou com temperatura externa abaixo de 18 °C, o acionamento automático permanece bloqueado.

- **US04 — Registro Histórico e Controle Remoto via AWS**
  - **Como** técnico de manutenção, **quero** consultar o histórico de leituras no DynamoDB e enviar comandos remotos pelo console da AWS, **para** auditar o funcionamento e atuar à distância.
  - **Critérios de Aceitação:**
    - Cada mensagem enviada no tópico `senai134/ar-condicionado/telemetria` é gravada no DynamoDB com chave de partição `dispositivo` e chave de classificação `timestamp`.
    - Ao enviar um comando JSON no tópico `/comando` ou alterar o `desired` no Device Shadow, a placa executa a ação em até 2 segundos e responde em `/resposta`.

---

## 8. Diagrama da Arquitetura