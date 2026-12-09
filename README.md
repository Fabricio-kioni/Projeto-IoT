# Sistema IoT para Irrigação Inteligente e Proteção de Bombas Hidráulicas

Projeto da disciplina **Objetos Inteligentes Conectados** (Universidade Presbiteriana Mackenzie).
Protótipo de IoT que aciona uma bomba hidráulica conforme a necessidade real do solo e a bloqueia diante de reservatório baixo ou falha de vazão.

- **Autores:** Fabrício de Almeida Silva e Nicholas Lopes Pereira
- **Professor:** Wallace Rodrigues de Santana
- **ODS:** 6 (Água Potável e Saneamento), **Meta 6.4**: aumentar a eficiência do uso da água em todos os setores.
- **Vídeo de demonstração:** [https://youtu.be/86fImkFW8Bs](https://www.youtube.com/watch?v=GhBR0mroZJQ)

## Motivação
A água é um recurso finito e a agricultura irrigada está entre os setores que mais a consomem, como discutimos no artigo. Em muitas hortas, estufas e jardins, a irrigação ainda segue horários fixos ou o palpite de quem a opera, e não a necessidade real do solo. O resultado é água a mais, que escorre e se perde, ou água a menos quando ninguém está por perto.

A bomba que alimenta o sistema também merece atenção. Ela é um equipamento caro e sensível: funcionar com o reservatório vazio (trabalho a seco) ou com a tubulação entupida ou rompida pode danificar o motor e, em caso de vazamento, esvaziar o reservatório sem que ninguém perceba.

Este projeto parte da ideia de que esses dois problemas podem ser tratados com os mesmos dados: **irrigar apenas quando o solo pede e proteger a bomba quando algo dá errado**. Três grandezas simples (umidade do solo, nível do reservatório e vazão), uma regra de decisão com histerese e um alerta ao operador bastam para montar uma solução de baixo custo, com hardware e software livres, ao alcance de pequenos produtores, escolas e hortas urbanas.

A arquitetura é modular de propósito. Campo, reservatório e bomba ficam em lugares diferentes numa instalação real, então cada um foi representado por um dispositivo próprio. Assim, qualquer parte pode ser trocada ou ampliada (por exemplo, por sensores industriais ou comunicação LoRa em propriedades maiores) sem refazer o resto. O histórico guardado em séries temporais e os painéis do Grafana permitem acompanhar, em vez de apenas supor, se a água está sendo usada com eficiência, o que ancora o trabalho na Meta 6.4 do ODS 6.

## Problema e solução
A irrigação sem automação e o funcionamento de bombas sem proteção causam desperdício de água e danos ao equipamento. O protótipo:

1. mede a umidade do solo, o nível do reservatório e a vazão;
2. liga a bomba se a umidade for **< 30%** e a desliga ao atingir **65%** (histerese);
3. bloqueia a bomba se o nível do reservatório for **< 15%** ou se a vazão for **≤ 0,5 L/min** com a bomba ligada. O bloqueio é liberado sozinho quando o nível volta a **25%** (histerese) ou quando a vazão se normaliza;
4. envia alerta pelo WhatsApp, grava os dados no InfluxDB Cloud e exibe os painéis no Grafana.

## Arquitetura
![Topologia lógica](docs/imagens/topologia_logica.png)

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

## Imagens do projeto
Capturas usadas no artigo.

**Dispositivo 1 (campo): umidade do solo**

![Dispositivo 1](docs/imagens/dispositivo1_solo_wokwi.png)

**Dispositivo 2 (reservatório e linha hidráulica): nível e vazão**

![Dispositivo 2](docs/imagens/dispositivo2_reservatorio_wokwi.png)

**Dispositivo 3 (atuador): relé da bomba e LEDs de status**

![Dispositivo 3](docs/imagens/dispositivo3_atuador_wokwi.png)

**Dashboard gerencial no Grafana (seis painéis)**

![Dashboard do Grafana](docs/imagens/dashboard_grafana.png)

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
docs/imagens/        topologia_logica.png, dispositivo1_solo_wokwi.png, dispositivo2_reservatorio_wokwi.png,
                     dispositivo3_atuador_wokwi.png, dashboard_grafana.png
dispositivo1_solo/        sketch.ino, diagram.json, libraries.txt
dispositivo2_reservatorio/ sketch.ino, diagram.json, libraries.txt
dispositivo3_atuador/     sketch.ino, diagram.json, libraries.txt
nodered/fluxo_nodered.json
grafana/dashboard_irrigacao.json
```
