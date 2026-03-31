#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <DHT.h>
#include <ArduinoJson.h>

#define DHTPIN D1
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

const char* ssid = "emmyson";
const char* password = "12345678900";
const char* url = "http://192.168.137.1/GROUP3/insert.php";

unsigned long previousMillis = 0;
const long interval = 5000; // 10 seconds

void setup() {
  Serial.begin(115200);
  dht.begin();

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected!");
  Serial.println(WiFi.localIP());
}

void loop() {
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    sendData();
  }
}

void sendData() { 
  float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();
    
  if (WiFi.status() == WL_CONNECTED) {

    WiFiClient client;
    HTTPClient http;
  

    if (isnan(temperature) || isnan(humidity)) {
      Serial.println("Sensor error");
      return;
    }

    StaticJsonDocument<200> doc;
    doc["humidity"] = humidity;
    doc["temperature"] = temperature;

    String dataToSend;
    serializeJson(doc,dataToSend);

    
    http.begin(client, url);
    http.addHeader("Content-Type","application/json");
    

    int httpCode = http.POST(dataToSend);
  
      Serial.print("HTTP Response code: ");
      Serial.println(httpCode);
    
    http.end();
  } else {
    Serial.println("WiFi Disconnected");
  }
}
