```mermaid
flowchart LR
    subgraph Wokwi["Wokwi (Simulação ESP32 / Wi-Fi)"]
        ESP1["ESP32 Sensores<br/>(Umidade, HC-SR04, Vazão)"]
        ESP2["ESP32 Atuador<br/>(Relé + LEDs)"]
    end

    subgraph CloudMQTT["Nuvem - Broker MQTT"]
        MQTT["HiveMQ<br/>FQDN: broker.hivemq.com<br/>IP: 35.158.130.181<br/>TCP 1883"]
    end

    subgraph Local["Ambiente Local (PC)"]
        NR["Node-RED<br/>FQDN: localhost<br/>IP: 127.0.0.1<br/>TCP 1880"]
    end

    subgraph CloudServices["Serviços em Nuvem"]
        GAPI["WhatsApp / Green API<br/>FQDN: 7107.api.greenapi.com<br/>IP: 157.245.27.77<br/>TCP 443"]
        INFLUX["InfluxDB Cloud<br/>FQDN: us-east-1-1.aws.cloud2.influxdata.com<br/>IP: 54.152.148.101<br/>TCP 443"]
        GRAFANA["Grafana Cloud<br/>FQDN: fabriciokioni.grafana.net<br/>IP: 104.18.12.97 / 104.18.13.97<br/>TCP 443"]
    end

    ESP1 -- "MQTT Pub (telemetria)" --> MQTT
    MQTT -- "MQTT Sub (telemetria)" --> NR
    NR -- "MQTT Pub (comandos)" --> MQTT
    MQTT -- "MQTT Sub (comandos)" --> ESP2

    NR -- "HTTP POST (JSON)" --> GAPI
    NR -- "Escrita Séries Temporais" --> INFLUX
    INFLUX -- "Consulta de Dados" --> GRAFANA
```
