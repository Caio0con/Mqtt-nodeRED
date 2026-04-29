#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include "DHT.h"

#define DHTPIN 4
#define DHTTYPE DHT22
#define LED_PIN 2

DHT dht(DHTPIN, DHTTYPE);

const char* ssid = "Wokwi-GUEST";
const char* password = "";

const char* mqtt_server = "e681377c59504e5a9ec2a45dc4d28091.s1.eu.hivemq.cloud";
const int mqtt_port = 8883;

const char* mqtt_user = "Caio_Ocon";
const char* mqtt_pass = "C4io@@10";

WiFiClientSecure espClient;
PubSubClient client(espClient);

unsigned long lastSend = 0;
const unsigned long interval = 5000;

// 🔥 Estados
bool ledLigado = false;
bool ventiladorLigado = false;

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);

  dht.begin();

  espClient.setInsecure();

  setup_wifi();

  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);

  // 🔥 AJUSTES IMPORTANTES
  client.setKeepAlive(60);
  client.setSocketTimeout(60);
}

void loop() {

  // 🔁 Reconexão inteligente (sem travar o loop)
  if (!client.connected()) {
    Serial.println("MQTT desconectado, reconectando...");
    reconnect();
  }

  client.loop();

  unsigned long now = millis();

  if (now - lastSend >= interval) {
    lastSend = now;

    float temperatura = dht.readTemperature();

    if (isnan(temperatura)) {
      Serial.println("Erro ao ler DHT22");
      return;
    }

    Serial.print("Temperatura: ");
    Serial.println(temperatura);

    // 📡 Publica temperatura
    // String msg = String(temperatura, 2);
    // client.publish("iot/turma2025/temperatura", msg.c_str());
    String payload = "{";
      payload += "\"temp\": " + String(temperatura, 2);
      payload += ", \"device\": \"esp32_001\"";
      payload += ", \"fan\": " + String(ventiladorLigado ? "true" : "false");
      payload += "}";
    if (client.publish("iot/turma2025/temperatura", payload.c_str())) {
      Serial.println("✅ JSON enviado: " + payload);
      } else {
        Serial.println("❌ Falha ao enviar JSON");
        } 

    // 🧠 Lógica do ventilador
    if (ledLigado) {

      if (temperatura > 30 && !ventiladorLigado) {
        ventiladorLigado = true;
        client.publish("iot/turma2025/ventilador", "ON");
        Serial.println("🔥 VentILADOR LIGADO");
      }

      else if (temperatura <= 30 && ventiladorLigado) {
        ventiladorLigado = false;
        client.publish("iot/turma2025/ventilador", "OFF");
        Serial.println("❄️ VentILADOR DESLIGADO");
      }
    }
  }

  delay(100); // 🔥 evita instabilidade
}

void setup_wifi() {
  WiFi.begin(ssid, password);
  Serial.print("Conectando WiFi...");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi conectado!");
}

void reconnect() {

  if (client.connected()) return;

  Serial.print("Conectando ao MQTT...");

  // 🔥 clientID único (evita queda de conexão)
  String clientId = "esp32_";
  clientId += String(random(0xffff), HEX);

  if (client.connect(clientId.c_str(), mqtt_user, mqtt_pass)) {
    Serial.println("CONECTADO!");

    client.subscribe("iot/turma2025/comando1");

    // 🔥 publica status (mantém conexão ativa)
    client.publish("iot/turma2025/status", "online");

  } else {
    Serial.print("Erro rc=");
    Serial.print(client.state());
    Serial.println(" tentando novamente em 5s...");
    delay(5000);
  }
}

void callback(char* topic, byte* payload, unsigned int length) {
  String msg;

  for (int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }

  String topico = String(topic);

  Serial.println("Mensagem recebida: " + msg);

  if (topico == "iot/turma2025/comando1") {

    if (msg == "LED_ON") {
      digitalWrite(LED_PIN, HIGH);
      ledLigado = true;
      Serial.println("LED LIGADO");

    } else { //if (msg == "LED_OFF")
      digitalWrite(LED_PIN, LOW);
      ledLigado = false;

      ventiladorLigado = false;
      client.publish("iot/turma2025/ventilador", "OFF");

      Serial.println("LED DESLIGADO");
    }
  }
}