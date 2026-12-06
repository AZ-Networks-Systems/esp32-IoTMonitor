#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>

#define DHT_PIN 4
#define DHT_TYPE DHT22
#define LED_GREEN_PIN 26
#define LED_RED_PIN 27
#define BUTTON_PIN 14

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";
const char* MQTT_BROKER = "broker.hivemq.com";
const int MQTT_PORT = 1883;
const char* MQTT_TOPIC = "iotmonitor/Oussama44/temperature";
const char* DEVICE_ID = "esp32-labo-01";

WiFiClient espClient;
PubSubClient mqtt(espClient);
DHT dht(DHT_PIN, DHT_TYPE);

bool modeTestAlerte = false;
int dernierEtatBouton = HIGH;
unsigned long dernierChangementBouton = 0;
const unsigned long delaiAntiRebond = 200;

unsigned long dernierePublication = 0;
const unsigned long intervallePublication = 2000;

void connecterWiFi() {
  Serial.print("Connexion Wi-Fi");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWi-Fi connecté");
}

void connecterMQTT() {
  while (!mqtt.connected()) {
    Serial.print("Connexion MQTT");
    String clientId = "esp32-" + String(random(0, 9999));
    if (mqtt.connect(clientId.c_str())) {
      Serial.println("\nMQTT connecté");
    } else {
      Serial.print(" échec, code : ");
      Serial.println(mqtt.state());
      delay(2000);
    }
  }
}

void verifierBouton() {
  int lecture = digitalRead(BUTTON_PIN);
  if (lecture == LOW && dernierEtatBouton == HIGH && (millis() - dernierChangementBouton > delaiAntiRebond)) {
    modeTestAlerte = !modeTestAlerte;
    dernierChangementBouton = millis();
    Serial.print("Mode changé -> ");
    Serial.println(modeTestAlerte ? "TEST ALERTE" : "SIMULATION NORMALE");
  }
  dernierEtatBouton = lecture;
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_GREEN_PIN, OUTPUT);
  pinMode(LED_RED_PIN, OUTPUT);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  dht.begin();
  connecterWiFi();
  mqtt.setServer(MQTT_BROKER, MQTT_PORT);
}

void loop() {
  if (!mqtt.connected()) {
    connecterMQTT();
  }
  mqtt.loop();
  verifierBouton();

  if (millis() - dernierePublication >= intervallePublication) {
    dernierePublication = millis();

    float humidite = dht.readHumidity();
    float temperature = dht.readTemperature();

    if (isnan(temperature) || isnan(humidite)) {
      Serial.println("Erreur de lecture du capteur DHT22");
      return;
    }

    float tempEffective = modeTestAlerte ? 32.5 : temperature;
    bool alerte = (tempEffective > 30.0);

    Serial.print("Mode : ");
    Serial.print(modeTestAlerte ? "TEST ALERTE" : "NORMAL");
    Serial.print(" | Température : ");
    Serial.print(tempEffective, 1);
    Serial.print(" °C | Humidité : ");
    Serial.print(humidite, 1);
    Serial.println(" %");

    if (alerte) {
      digitalWrite(LED_RED_PIN, HIGH);
      digitalWrite(LED_GREEN_PIN, LOW);
      Serial.println("ALERTE : Température supérieure à 30 °C !");
    } else if (tempEffective >= 20.0 && tempEffective <= 30.0) {
      digitalWrite(LED_GREEN_PIN, HIGH);
      digitalWrite(LED_RED_PIN, LOW);
    } else {
      digitalWrite(LED_GREEN_PIN, LOW);
      digitalWrite(LED_RED_PIN, LOW);
    }

    String payload = "{\"deviceId\":\"" + String(DEVICE_ID) +
                     "\",\"temperature\":" + String(tempEffective, 1) +
                     ",\"unit\":\"C\",\"alert\":" + (alerte ? "true" : "false") + "}";

    mqtt.publish(MQTT_TOPIC, payload.c_str());
    Serial.print("Publié sur ");
    Serial.print(MQTT_TOPIC);
    Serial.print(" : ");
    Serial.println(payload);
  }
}