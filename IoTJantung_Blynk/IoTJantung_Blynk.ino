#define BLYNK_TEMPLATE_ID "TMPL6okUGIuId"
#define BLYNK_TEMPLATE_NAME "IoT Heartrate For TUBES"
#define BLYNK_AUTH_TOKEN "Gn_z0FFYv61_C8TYue8aenHifSjVEx6t"

#include <WiFiClient.h>
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <DHT.h>
#include <Wire.h>
#include "MAX30100_PulseOximeter.h"

char ssid[] = "DomahLt1"; 
char pass[] = "Suksesselalu";    
char auth[] = BLYNK_AUTH_TOKEN; 

#define DHTPIN D7
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);
PulseOximeter pox;
uint32_t tsLastReport = 0;

void setup() {
  Serial.begin(9600);
  Blynk.begin(auth, ssid, pass);
  dht.begin();

  if (!pox.begin()) {
    Serial.println("SENSOR TIDAK DITEMUKAN, CEK PENGKABELAN");
    while (1);
  }

  WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.println("Connecting.......");
  }

  Serial.println("Terkoneksi WiFi");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

void readSensors() {
  pox.update();
  
  // Read MAX30100 sensor
  int hr = pox.getHeartRate();
  int spo2 = pox.getSpO2();

  // Read DHT sensor
  float temperature = dht.readTemperature();

  // Write data to Blynk
  Blynk.virtualWrite(V3, hr);
  Blynk.virtualWrite(V4, spo2);
  Blynk.virtualWrite(V5, temperature);

  // Print data to Serial Monitor
  Serial.print("SpO2: ");
  Serial.print(spo2);
  Serial.print(" % ");
  Serial.print("\n");
  Serial.print("Hr: ");
  Serial.print(hr);
  Serial.print(" BPM ");
  Serial.print("\n");
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print(" °C ");
  Serial.print("\n");
}

void loop() {
  Blynk.run();

  if (millis() - tsLastReport > 6000) { // Set reporting period to 6000 ms
    tsLastReport = millis();
    readSensors();
  }
}
