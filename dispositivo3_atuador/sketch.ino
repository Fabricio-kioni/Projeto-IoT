// Dispositivo 3 - Atuador: rele da bomba e LEDs de status
// Assina o topico de comando: LIGAR | DESLIGAR | BLOQUEIO_SEGURANCA
#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid = "Wokwi-GUEST";
const char* password = "";
const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;

const char* topic_comando = "upm/oic/irrigacao_bombas/atuadores/bomba_principal";

const int pinoReleBomba = 26;
const int ledVerde = 25;
const int ledAmarelo = 27;
const int ledVermelho = 14;

WiFiClient espClient;
PubSubClient client(espClient);

void aplicarEstado(String comando) {
  comando.trim();
  if (comando == "LIGAR") {
    digitalWrite(pinoReleBomba, HIGH);
    digitalWrite(ledVerde, LOW);
    digitalWrite(ledAmarelo, HIGH);
    digitalWrite(ledVermelho, LOW);
  } else if (comando == "BLOQUEIO_SEGURANCA") {
    digitalWrite(pinoReleBomba, LOW);
    digitalWrite(ledVerde, LOW);
    digitalWrite(ledAmarelo, LOW);
    digitalWrite(ledVermelho, HIGH);
  } else { // DESLIGAR
    digitalWrite(pinoReleBomba, LOW);
    digitalWrite(ledVerde, HIGH);
    digitalWrite(ledAmarelo, LOW);
    digitalWrite(ledVermelho, LOW);
  }
  Serial.println("Comando aplicado: " + comando);
}

void callback(char* topic, byte* payload, unsigned int length) {
  String msg = "";
  for (unsigned int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }
  aplicarEstado(msg);
}

void conectarWiFi() {
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
}

void conectarMQTT() {
  while (!client.connected()) {
    String clientId = "ESP32-Atuador-UPM-" + String(random(0xffff), HEX);
    if (client.connect(clientId.c_str())) {
      client.subscribe(topic_comando);
      break;
    }
    delay(2000);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(pinoReleBomba, OUTPUT);
  pinMode(ledVerde, OUTPUT);
  pinMode(ledAmarelo, OUTPUT);
  pinMode(ledVermelho, OUTPUT);
  aplicarEstado("DESLIGAR");

  conectarWiFi();
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) conectarWiFi();
  if (!client.connected()) conectarMQTT();
  client.loop();
}
