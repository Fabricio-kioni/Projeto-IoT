// Dispositivo 2 - Reservatorio e linha hidraulica: nivel (HC-SR04) e vazao
// Publica {"nivel_reservatorio": <0-100>, "vazao_lmin": <0-25>} a cada 5 s.
#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";
const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;

const char* topic_reservatorio = "upm/oic/irrigacao_bombas/sensores/reservatorio";

const int pinoVazao = 35;
const int pinoTrig = 5;
const int pinoEcho = 18;

WiFiClient espClient;
PubSubClient client(espClient);

unsigned long ultimoEnvio = 0;

float lerNivelReservatorioPercentual() {
  digitalWrite(pinoTrig, LOW);
  delayMicroseconds(2);
  digitalWrite(pinoTrig, HIGH);
  delayMicroseconds(10);
  digitalWrite(pinoTrig, LOW);

  long duracao = pulseIn(pinoEcho, HIGH, 30000);
  if (duracao == 0) return 0.0;
  float distanciaCm = (duracao * 0.0343) / 2.0;

  // Reservatório de 100 cm (10 cm = 100% cheio, 100 cm = 0% vazio)
  float nivel = ((100.0 - distanciaCm) / 90.0) * 100.0;
  if (nivel < 0.0) nivel = 0.0;
  if (nivel > 100.0) nivel = 100.0;
  return nivel;
}

void conectarWiFi() {
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
}

void conectarMQTT() {
  while (!client.connected()) {
    String clientId = "ESP32-Reservatorio-UPM-" + String(random(0xffff), HEX);
    if (client.connect(clientId.c_str())) {
      break;
    }
    delay(2000);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(pinoTrig, OUTPUT);
  pinMode(pinoEcho, INPUT);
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

    int rawVazao = analogRead(pinoVazao);
    float vazaoLmin = (rawVazao / 4095.0) * 25.0; // 0 a 25 L/min
    float nivelReservatorio = lerNivelReservatorioPercentual();

    String payload = "{";
    payload += "\"nivel_reservatorio\":" + String(nivelReservatorio, 1) + ",";
    payload += "\"vazao_lmin\":" + String(vazaoLmin, 1);
    payload += "}";

    client.publish(topic_reservatorio, payload.c_str());
    Serial.println("Publicado: " + payload);
  }
}
