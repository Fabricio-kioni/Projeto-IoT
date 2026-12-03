# Sistema IoT para Irrigação Inteligente e Proteção de Bombas Hidráulicas

Projeto da disciplina **Objetos Inteligentes Conectados** (Universidade Presbiteriana Mackenzie).
Protótipo de IoT que aciona uma bomba hidráulica conforme a necessidade real do solo e a bloqueia diante de reservatório baixo ou falha de vazão.

- **Autores:** Fabrício de Almeida Silva e Nicholas Lopes Pereira
- **Professor:** Wallace Rodrigues de Santana
- **ODS:** 6 (Água Potável e Saneamento), **Meta 6.4**: aumentar a eficiência do uso da água em todos os setores.
- **Vídeo de demonstração:** https://youtu.be/86fImkFW8Bs

## Problema e solução
A irrigação sem automação e o funcionamento de bombas sem proteção causam desperdício de água e danos ao equipamento. O protótipo:

1. mede a umidade do solo, o nível do reservatório e a vazão;
2. liga a bomba se a umidade for **< 30%** e a desliga ao atingir **65%** (histerese);
3. bloqueia a bomba se o nível do reservatório for **< 15%** ou se a vazão for **≤ 0,5 L/min** com a bomba ligada;
4. envia alerta pelo WhatsApp, grava os dados no InfluxDB Cloud e exibe os painéis no Grafana.

## Arquitetura
![Topologia lógica](docs/topologia_logica.png)

| Elemento | Onde roda | FQDN | IP | Porta |
|---|---|---|---|---|
| Dispositivos 1, 2 e 3 (ESP32) | Simulador Wokwi | wokwi.com | - | - |
| Broker MQTT (HiveMQ) | Nuvem | broker.hivemq.com | 35.158.130.181 | 1883 |
| Node-RED | Computador do grupo | localhost | 127.0.0.1 | 1880 |
| API WhatsApp (Green API) | Nuvem | 7107.api.greenapi.com | 157.245.27.77 | 443 |
| InfluxDB Cloud | Nuvem | us-east-1-1.aws.cloud2.influxdata.com | 54.152.148.101 | 443 |
| Grafana Cloud | Nuvem | fabriciokioni.grafana.net | 104.18.12.97 / 104.18.13.97 | 443 |

## Dispositivos (Wokwi, ESP32 DevKit C v4)
| Dispositivo | Pasta | Componentes | Pinos | Publica/assina |
|---|---|---|---|---|
| 1 - Campo | `dispositivo1_solo` | Umidade do solo (potenciômetro) | SIG=GPIO34 | publica `upm/oic/irrigacao_bombas/sensores/solo` |
| 2 - Reservatório | `dispositivo2_reservatorio` | HC-SR04 e vazão (potenciômetro) | TRIG=GPIO5, ECHO=GPIO18, vazão=GPIO35 | publica `upm/oic/irrigacao_bombas/sensores/reservatorio` |
| 3 - Atuador | `dispositivo3_atuador` | Relé e LEDs verde/amarelo/vermelho | Relé=GPIO26, LEDs=25/27/14 | assina `upm/oic/irrigacao_bombas/atuadores/bomba_principal` |

Payloads: `{"umidade_solo":47.3}` e `{"nivel_reservatorio":82.1,"vazao_lmin":12.4}`. Comandos do atuador: `LIGAR`, `DESLIGAR`, `BLOQUEIO_SEGURANCA`.

## Como reproduzir
1. **Wokwi:** crie três projetos ESP32 (Arduino). Em cada um, copie `sketch.ino`, `diagram.json` e `libraries.txt` da pasta correspondente e clique em Play.
2. **InfluxDB Cloud:** crie a organização e o bucket `irrigacao_iot` e um token com permissão de escrita e leitura.
3. **Node-RED:** instale (`npm install -g node-red`), adicione o nó `node-red-contrib-influxdb`, importe `nodered/fluxo_nodered.json` e preencha, nos nós:
   - InfluxDB: URL, organização e token;
   - `Enviar Alerta WhatsApp`: `SEU_HOST`, `SEU_ID_INSTANCIA` e `SEU_TOKEN` da Green API;
   - `function 2`: o número do operador.
4. **Grafana:** crie o data source InfluxDB (linguagem **Flux**, organização e bucket `irrigacao_iot`) e importe `grafana/dashboard_irrigacao.json`.

## Dados no InfluxDB
| Measurement | Campos |
|---|---|
| `telemetria_irrigacao` | `umidade_solo`, `nivel_reservatorio`, `vazao_lmin` |
| `estado_bomba` | `estado` (0 = desligada, 1 = irrigando, 2 = bloqueio) |

## Segurança
Tokens, identificadores de instância e números de telefone foram removidos deste repositório. Não publique credenciais.

## Estrutura
```
README.md
docs/topologia_logica.png
dispositivo1_solo/        sketch.ino, diagram.json, libraries.txt
dispositivo2_reservatorio/ sketch.ino, diagram.json, libraries.txt
dispositivo3_atuador/     sketch.ino, diagram.json, libraries.txt
nodered/fluxo_nodered.json
grafana/dashboard_irrigacao.json
```
