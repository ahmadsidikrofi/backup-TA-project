#include "DHT.h"
#include "MAX30100_PulseOximeter.h"

#define DHTPIN D7
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);
PulseOximeter pox;

uint32_t tsLastReport = 0;

void setup() {
  Serial.begin(9600);
  dht.begin();
  
  // Initialize the PulseOximeter instance
  if (!pox.begin()) {
    Serial.println("FAILED to initialize pulse oximeter");
    for(;;);
  } else {
    Serial.println("Pulse oximeter initialized");
  }
  
  // Set the PulseOximeter to report every second
  pox.setOnBeatDetectedCallback(onBeatDetected);
}

void loop() {
  // Read data from DHT11 sensor
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  Serial.print(F("Humidity: "));
  Serial.print(h);
  Serial.print("%\t");
  Serial.print(F("Temperature: "));
  Serial.print(t);
  Serial.println(F("°C"));

  // Update the PulseOximeter instance
  pox.update();

  // Report PulseOximeter data every second
  if (millis() - tsLastReport > 7000) {
    Serial.print(F("Heart rate: "));
    Serial.print(pox.getHeartRate());
    Serial.print(F(" bpm\t"));
    Serial.print(F("SpO2: "));
    Serial.print(pox.getSpO2());
    Serial.println(F(" %"));

    tsLastReport = millis();
  }
    // Delay to avoid overwhelming the serial monitor
}

void onBeatDetected() {
  Serial.println("Beat!");
}
