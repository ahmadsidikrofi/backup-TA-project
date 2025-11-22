#define BLYNK_TEMPLATE_ID "TMPL6okUGIuId"
#define BLYNK_TEMPLATE_NAME "IoT Heartrate For TUBES"
#define BLYNK_AUTH_TOKEN "Gn_z0FFYv61_C8TYue8aenHifSjVEx6t"

#include <Wire.h>
#include "MAX30100_PulseOximeter.h"
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
 
#define REPORTING_PERIOD_MS 1000

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "DomahLt1"; 
char pass[] = "Suksesselalu";  

PulseOximeter pox;

float BPM, SpO2;
uint32_t tsLastReport = 0;

void onBeatDetected()
{
    Serial.println("Beat Detected!");
}
 

void setup()
{
    Serial.begin(115200);
    
    pinMode(19, OUTPUT);
    Blynk.begin(auth, ssid, pass);
 
    Serial.print("Initializing Pulse Oximeter..");
 
    if (!pox.begin())
    {
         Serial.println("FAILED");
         for(;;);
    }
    else
    {
         Serial.println("SUCCESS");
         pox.setOnBeatDetectedCallback(onBeatDetected);
    }
 
}

BLYNK_WRITE(V3) {   
  String value = param.asStr();
  Serial.print("V3 = 'Selamat datang");
  Serial.print(value);
  Serial.println("'");    
}

void loop()
{
    pox.update();
    Blynk.run();
 
    BPM = pox.getHeartRate();
    SpO2 = pox.getSpO2();
    if (millis() - tsLastReport > REPORTING_PERIOD_MS)
    {
        Serial.print("Heart rate:");
        Serial.print(BPM);
        Serial.print(" bpm / SpO2:");
        Serial.print(SpO2);
        Serial.println(" %");
 
        Blynk.virtualWrite(V3, BPM);
        Blynk.virtualWrite(V4, SpO2);
 
        tsLastReport = millis();
    }
}
