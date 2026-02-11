#define USE_MQTT
// #define USE_HTTP

#include <WiFi.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include "DHTesp.h"
#include <PubSubClient.h>
// #include <HTTPClient.h>

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = ""; 

const char* MQTT_BROKER = "broker.hivemq.com";
const int MQTT_PORT = 1883;
const char* MQTT_TOPIC = "freaktard/esp32/weather";
// const char* HTTP_ENDPOINT = "http://example.com/weather";

const int DHT_PIN = 15;
LiquidCrystal_I2C lcd(0x27, 16, 2);
DHTesp dht;

WiFiClient espClient;
PubSubClient mqttClient(espClient);

// Timing Control
unsigned long lastRead = 0;
unsigned long lastMqttAttempt = 0;
const unsigned long READ_INTERVAL = 2000;
const unsigned long MQTT_RETRY_INTERVAL = 5000;

void connectToWiFi() 
{
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  lcd.clear();
  lcd.print("Connecting WiFi");
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) 
  {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  lcd.clear();
  lcd.print("WiFi Connected");
  lcd.setCursor(0, 1);
  lcd.print(WiFi.localIP());
  delay(1500);
}

// MQTT
void connectToMQTT() 
{
  String clientId = "ESP32Weather-" + String(random(0xffff), HEX);
  Serial.print("Connecting to MQTT: ");
  Serial.println(clientId);
  if (mqttClient.connect(clientId.c_str()))
  {
    Serial.println("MQTT connected");
  } 
   else 
  {
    Serial.print("MQTT failed, rc=");
    Serial.println(mqttClient.state());
  }
}

void setup() 
{
  Serial.begin(115200);
  lcd.init();
  lcd.backlight();
  dht.setup(DHT_PIN, DHTesp::DHT22);
  lcd.print("Weather Station");
  delay(1000);
  connectToWiFi();
  randomSeed(micros());

#ifdef USE_MQTT
  mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
#endif
  Serial.println("System Ready");
}

void loop() 
{
 #ifdef USE_MQTT
  mqttClient.loop();
  if (!mqttClient.connected() && millis() - lastMqttAttempt > MQTT_RETRY_INTERVAL) 
  {
    lastMqttAttempt = millis();
    connectToMQTT();
  }
 #endif

  if (millis() - lastRead >= READ_INTERVAL) 
  {
    lastRead = millis();
    TempAndHumidity data = dht.getTempAndHumidity();
    lcd.clear();

    if (isnan(data.temperature) || isnan(data.humidity)) 
    {
      lcd.print("Sensor Error");
      Serial.println("DHT read failed");
      return;
    }
 
    lcd.setCursor(0, 0);
    lcd.print("Temp: ");
    lcd.print(data.temperature);
    lcd.print(" C");

    lcd.setCursor(0, 1);
    lcd.print("Hum: ");
    lcd.print(data.humidity);
    lcd.print(" %");

    Serial.print("Temperature: ");
    Serial.print(data.temperature);
    Serial.println(" C");

    Serial.print("Humidity: ");
    Serial.print(data.humidity);
    Serial.println(" %");

  #ifdef USE_MQTT
    // -------- MQTT Payload (JSON) ----------------
    String payload = "{";
    payload += "\"temperature\": " + String(data.temperature) + ", ";
    payload += "\"humidity\": " + String(data.humidity);
    payload += "}";

    mqttClient.publish(MQTT_TOPIC, payload.c_str(), true);
    Serial.println("MQTT Published");
  #endif

/*
  #ifdef USE_HTTP
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(HTTP_ENDPOINT);
    http.addHeader("Content-Type", "application/json");

    String httpPayload = "{";
    httpPayload += "\"temperature\": " + String(data.temperature) + ", ";
    httpPayload += "\"humidity\": " + String(data.humidity);
    httpPayload += "}";

    int httpResponseCode = http.POST(httpPayload);

    Serial.print("HTTP Response code: ");
    Serial.println(httpResponseCode);

    http.end();
  }
  #endif
*/
  Serial.println("-----------------------");
  }
}



