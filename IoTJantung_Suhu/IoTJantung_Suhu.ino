#include <Wire.h>
#include <Adafruit_MLX90614.h>

#define SDA_PIN D2
#define SCL_PIN D1

Adafruit_MLX90614 mlx = Adafruit_MLX90614();
float suhu;

const unsigned long INTERVAL = 1000;
unsigned long lastReadTime = 0;

void setup() {
  Serial.begin(115200);  // UART untuk komunikasi dengan ESP8266 #1
  Wire.begin(SDA_PIN, SCL_PIN);

  if (!mlx.begin()) {
    Serial.println("ERROR:MLX90614");
    while(1);
  }
}

void loop() {
  if (millis() - lastReadTime >= INTERVAL) {
    suhu = mlx.readObjectTempC();
    
    if (suhu > 0 && suhu < 50) {
      Serial.printf("MLX:%0.1f\n", suhu);
    }
    
    lastReadTime = millis();
  }

  // Terima data dari ESP8266 #1 dan teruskan ke komputer
  if (Serial.available()) {
    String data = Serial.readStringUntil('\n');
    Serial.println(data);
  }
}