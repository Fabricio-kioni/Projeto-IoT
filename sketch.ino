// Dispositivo 1 - Campo: sensor de umidade do solo
// Publica {"umidade_solo": <0-100>} a cada 5 s no broker MQTT.
#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";
const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;

const char* topic_solo = "upm/oic/irrigacao_bombas/sensores/solo";

const int pinoUmidade = 34;

WiFiClient espClient;
PubSubClient client(espClient);

unsigned long ultimoEnvio = 0;

void conectarWiFi() {
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
}

void conectarMQTT() {
  while (!client.connected()) {
    String clientId = "ESP32-Solo-UPM-" + String(random(0xffff), HEX);
    if (client.connect(clientId.c_str())) {
      break;
    }
    delay(2000);
  }
}

void setup() {
  Serial.begin(115200);
  conectarWiFi();
  client.setServer(mqtt_server, mqtt_port);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) conectarWiFi();
  if (!client.connected()) conectarMQTT();
  client.loop();

  unsigned long agora = millis();
  if (agora - ultimoEnvio >= 5000) {
    ultimoEnvio = agora;

    int rawUmidade = analogRead(pinoUmidade);
    float umidadeSolo = (rawUmidade / 4095.0) * 100.0;

    String payload = "{\"umidade_solo\":" + String(umidadeSolo, 1) + "}";

    client.publish(topic_solo, payload.c_str());
    Serial.println("Publicado: " + payload);
  }
}
