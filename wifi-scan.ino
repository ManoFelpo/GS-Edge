#include <WiFi.h>
#include <PubSubClient.h>
#include "DHT.h"

// --------- WiFi ----------
const char* ssid     = "Wokwi-GUEST";
const char* password = "";

// --------- MQTT ----------
const char* mqtt_server = "test.mosquitto.org"; // ou outro broker
const int mqtt_port = 1883;
WiFiClient espClient;
PubSubClient client(espClient);

// --------- DHT ----------
#define DHTPIN 15
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// --------- LDR ----------
#define LDR_PIN 34

// --------- ATUADORES ----------
#define LED_VERDE   2
#define LED_AMARELO 4
#define LED_VERMELHO 5
#define BUZZER_PIN 18
#define BUTTON_PIN 19
#define LDR_PIN 34

unsigned long lastRead = 0;
unsigned long workStart = 0;
const unsigned long intervaloLeitura = 10000;       // 10s
//const unsigned long intervaloPausa = 30UL * 60UL * 1000UL; // 30 min
const unsigned long intervaloPausa = 10UL * 1000UL; // 10 segundos (teste)


void conectaWiFi() {
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }
}

void conectaMQTT() {
  while (!client.connected()) {
    if (client.connect("WorkBalanceESP32")) {
      client.subscribe("workbalance/sala1/atuadores");
    } else {
      delay(2000);
    }
  }
}

void callback(char* topic, byte* payload, unsigned int length) {
  // Se quiser tratar comandos do servidor (ligar buzzer, etc.)
}

void setup() {
  Serial.begin(115200);
  Serial.println("Iniciando ESP32...");

  pinMode(LED_VERDE, OUTPUT);
  pinMode(LED_AMARELO, OUTPUT);
  pinMode(LED_VERMELHO, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LDR_PIN, INPUT);

  dht.begin();

  conectaWiFi();
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
  conectaMQTT();

  workStart = millis();
}

void loop() {
  if (!client.connected()) {
    conectaMQTT();
  }
  client.loop();

  unsigned long agora = millis();

  // Botão: pausa feita
  if (digitalRead(BUTTON_PIN) == LOW) {
    workStart = millis(); // zera contador de trabalho
    String evento = "{\"evento\":\"pausa_realizada\"}";
    client.publish("workbalance/sala1/eventos", evento.c_str());
    delay(500);
  }

  // if (analogRead(LDR_PIN) > 1500) {
  //   Serial.println("ta vindo");
  // }

  // Leituras periódicas
  if (agora - lastRead >= intervaloLeitura) {
    lastRead = agora;

    float temp = dht.readTemperature();
    float umid = dht.readHumidity();
    int luz = analogRead(LDR_PIN);

    if (isnan(temp) || isnan(umid)) return;

    // Lógica de conforto
    digitalWrite(LED_VERDE, LOW);
    digitalWrite(LED_AMARELO, LOW);
    digitalWrite(LED_VERMELHO, LOW);
    digitalWrite(BUZZER_PIN, LOW);

    bool ambienteRuim = (temp > 28.0) || (luz < 1500);

    if (!ambienteRuim) {
      digitalWrite(LED_VERDE, HIGH);
      Serial.println("deu bom");
    } else {
      digitalWrite(LED_AMARELO, HIGH);
    }

    // Verifica tempo continuo de trabalho
    if (agora - workStart >= intervaloPausa) {
      digitalWrite(LED_VERMELHO, HIGH);
      digitalWrite(BUZZER_PIN, HIGH);

      String evento = "{\"evento\":\"pausa_sugerida\"}";
      client.publish("workbalance/sala1/eventos", evento.c_str());
      // não zera o timer, só quando o botão for apertado
    }

    // Envia dados ao broker
    String payload = "{";
    payload += "\"temperatura\":" + String(temp, 1) + ",";
    payload += "\"umidade\":" + String(umid, 1) + ",";
    payload += "\"luz\":" + String(luz) + ",";
    payload += "\"millis\":" + String(agora);
    payload += "}";

    client.publish("workbalance/sala1/sensores", payload.c_str());
  }
}
