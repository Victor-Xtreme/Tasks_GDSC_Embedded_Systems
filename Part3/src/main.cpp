#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <DHT.h>
#include <LittleFS.h>
#include <ESP8266WebServer.h>

#define DHTPIN D3
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

ESP8266WebServer Server(80);

void sendData();

void setup() {
  Serial.begin(115200);
  dht.begin();
  delay(5000);
  
  if (!LittleFS.begin()) {
    Serial.println("LittleFS mount failed");
    return;
  }
  
  Server.serveStatic("/", LittleFS, "/");
  Server.on("/", HTTP_GET, []() {
    Server.sendHeader("Location", "/index.html");
    Server.send(302);
  });
  
  WiFi.mode(WIFI_AP);          // Access Point mode
  WiFi.softAP("ESP_FreeLAN");  // Start hotspot
  
  Server.on("/data", sendData);
  Server.begin();
  
  Serial.println("Hotspot started");
  Serial.print("IP address: ");
  Serial.println(WiFi.softAPIP());
}

void loop() {
  // put your main code here, to run repeatedly:
  Server.handleClient();
}



void sendData() {
  bool state = true;
  float temp = dht.readTemperature();
  float humd = dht.readHumidity();
  if (isnan(temp) || isnan(humd))
    state = false;

  String json = "{\"temperature\" : ";
  json += temp;
  json += ", \"humidity\" : ";
  json += humd;
  json += ", \"state\" : ";
  json += state;
  json += "}";
  Server.send(200, "application/json", json);
}
