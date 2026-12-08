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

## 3. Lista de Materiais (Hardware)

| Componente | Modelo / Especificação | Pino(s) no ESP32-S3 | Função no Sistema |
| :--- | :--- | :--- | :--- |
| Microcontrolador | ESP32-S3 DevKitC-1 | — | Processamento, Wi-Fi e comunicação MQTT com TLS |
| Sensor de Temp. e Umidade | DHT22 | GPIO 4 | Leitura da temperatura e umidade interna da sala |
| Sensor de Presença | PIR HC-SR501 | GPIO 15 | Detecção de presença/ocupação na sala de aula | WIP
| Sensor de Luminosidade | LDR + Resistor 10kΩ | GPIO 1 (ADC) | Identificação de iluminação interna / período noturno | WIP
| Display | LCD 16x2 com módulo I2C | SDA: GPIO 8 / SCL: GPIO 9 | Exibição das leituras, dados da API, status Wi-Fi/AWS e alertas |
| Atuador 1 (Ar-Condicionado) | LED Verde + Resistor 220Ω (ou Módulo Relé) | GPIO 5 | Indica/aciona o estado ligado/desligado do ar-condicionado |
| Atuador 2 (Status / Alerta) | LED Vermelho + Resistor 220Ω | GPIO 6 | Sinalização visual de alerta crítico ou falha de conexão |
| Entrada Manual | Push-Button | GPIO 7 | Alternância de tela no LCD / acionamento manual (override) |

---

## 4. Requisitos Funcionais (RF)

- **RF01:** 
- **RF02:** 
- **RF03:**
- **RF04:** 
- **RF05:** 
- **RF06:**
- **RF07:**
- **RF08:** 
- **RF09:**
- **RF10:** 

---

## 5. Requisitos Não Funcionais (RNF)

- **RNF01 (Segurança):** 
- **RNF02 (Desempenho):**
- **RNF03 (Disponibilidade e Tolerância a Falhas):*
- **RNF04 (Usabilidade):** A
- **RNF05 (Manutenibilidade):**
- **RNF06 (Custo):**
---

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