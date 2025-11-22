#include <Wire.h>
#include "MAX30100_PulseOximeter.h"
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include "DHT.h"

#define DHTPIN D7
#define DHTTYPE DHT11

#define REPORTING_PERIOD_MS 5000

DHT dht(DHTPIN, DHTTYPE);

PulseOximeter pox;

float BPM, SpO2;
float Temperature;
uint32_t tsLastReport = 0;

// Wi-Fi dan ThingSpeak
const char* WIFI_SSID = "DomahLt1"; // WIFI NAME
const char* WIFI_PASS = "Suksesselalu"; // WIFI PASSWORD
const char* API_KEY = "NNGSPJMBN1C1PNN6"; // Write API KEY
const char* HOST = "api.thingspeak.com";


// Callback untuk mendeteksi detak jantung
void onBeatDetected() {
    Serial.println("Beat Detected!");
}

void setup() {
    Serial.begin(9600);
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    dht.begin();

    Serial.print("Connecting to Wi-Fi");
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }
    Serial.println("Connected!");

    // Inisialisasi sensor MAX30100
    Serial.print("Initializing Pulse Oximeter..");
    if (!pox.begin()) {
        Serial.println("FAILED");
        for (;;);
    } else {
        Serial.println("SUCCESS");
        pox.setOnBeatDetectedCallback(onBeatDetected);
    }
}

void loop() {
    WiFiClient client;
    pox.update();
    Temperature = dht.readTemperature();
    BPM = pox.getHeartRate();
    SpO2 = pox.getSpO2();

    if (millis() - tsLastReport > REPORTING_PERIOD_MS) {
        Serial.print("Temperature:");
        Serial.print(Temperature);
        Serial.print('\n');
        Serial.print("Heart rate:");
        Serial.print(BPM);
        Serial.print(" bpm / SpO2:");
        Serial.print(SpO2);
        Serial.println(" %");

        if (WiFi.status() == WL_CONNECTED) {
            HTTPClient http;
            String url = String("http://") + HOST + "/update?api_key=" + API_KEY + "&field1=" + String(BPM) + "&field2=" + String(SpO2) + "&field3=" + String(Temperature);

            http.begin(client, url);
            int httpCode = http.GET();

            if (httpCode > 0) {
                Serial.printf("HTTP GET... code: %d\n", httpCode);
                if (httpCode == HTTP_CODE_OK) {
                    String payload = http.getString();
                    Serial.println("Response: " + payload);
                }
            } else {
                Serial.printf("HTTP GET... failed, error: %s\n", http.errorToString(httpCode).c_str());
            }

            http.end();
        }

        tsLastReport = millis();
    }
}
