#include <Wire.h>
#include "MAX30100_PulseOximeter.h"
#include <ESP8266HTTPClient.h>
#include <ESP8266WiFi.h>

#define REPORTING_PERIOD_MS 10000
#define ssid "Wifi kita"
#define pass "mantapbanget123"
PulseOximeter pox;

const byte RATE_SIZE = 4;  // Jumlah detak yang akan dihitung rata-ratanya
byte rates[RATE_SIZE];     // Array untuk menyimpan detak terakhir
byte rateSpot = 0;         // Indeks untuk menyimpan detak terakhir
long lastBeat = 0;

float beatPerMinute;
int beatAvg;

String dataHr;
String dataSpO2;
// String dataNibp;
String dataSuhu;
// const char* server = "192.168.18.8"; //  Didapatkan dari control panel detail network conection
const char* server = "192.168.18.8";  //  Laravel dengan panel detail

void onBeatDetected() {
  Serial.println("Beat detected!");
}


void setup() {
  Serial.begin(115200);
  if (!pox.begin()) {
    Serial.println("SENSOR TIDAK DITEMUKAN, CEK PENGKABELAN");
    while (1);
  }

  Serial.println("Silahkan letakkan jari Anda di atas sensor dengan ditekan sedikit");

  WiFi.begin(ssid, pass);

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Connecting.......");
  } else {
    Serial.println("Terkoneksi WiFi");
    Serial.println("IP address: ");
    Serial.println(WiFi.localIP());

    pox.setOnBeatDetectedCallback(onBeatDetected);
  }
  pox.begin();
}

void kirimdata() {
  WiFiClient client;
  int port = 8080;

  if (!client.connect(server, port)) {
    Serial.println("Tidak terkoneksi dengan server");
    return;
  }

  Serial.println("Terkoneksi dengan server");

  HTTPClient http;
  String Link;

  // Kirim permintaan untuk mendapatkan daftar pasien dari server
  String daftarPasienLink = "/TUGAS-AKHIR/backend_laravel/public/api/patients-data";
  http.begin(server, port, daftarPasienLink);
  int httpCode = http.GET();

  if (httpCode > 0) {
    if (httpCode == HTTP_CODE_OK) {
      String response = http.getString();
      // Serial.println("Response dari server: " + response);

      // Parsing daftar pasien dari respons server
      int index = response.indexOf("[");
      response = response.substring(index);  // Menghapus bagian respons sebelum array JSON

      // Melakukan iterasi melalui setiap karakter dalam respons JSON
      int id_start = -1;
      for (int i = 0; i < response.length(); i++) {
        char c = response[i];
        if (c == '{') {  // Mulai objek JSON
          id_start = response.indexOf("id\":", i);
          if (id_start != -1) {
            id_start += 4;                                 // Menggeser ke posisi setelah ":"
            int id_end = response.indexOf(",", id_start);  // Cari koma setelah id
            if (id_end != -1) {
              String idString = response.substring(id_start, id_end);
              int patient_id = idString.toInt();

              // Buat link untuk mengirim data detak jantung untuk pasien ini
              String putLink = "/TUGAS-AKHIR/backend_laravel/public/api/heartrate?hr=" + dataHr + "&SpO2=" + dataSpO2 + "&temp=" + dataSuhu + "&patient_id=" + String(patient_id);
              http.begin(server, port, putLink);
              int putHttpCode = http.GET();
              if (putHttpCode > 0) {
                if (putHttpCode == HTTP_CODE_OK) {
                  Serial.println("Data detak jantung untuk pasien " + String(patient_id) + " dengan detak " + dataHr + " berhasil dikirim");
                } else {
                  Serial.println("Gagal mengirim data detak jantung untuk pasien " + String(patient_id));
                }
              } else {
                Serial.println("Gagal mengirimkan permintaan ke server");
              }
              http.end();
            }
          }
        }
      }
    } else {
      Serial.printf("[HTTP] GET... code: %d\n", httpCode);
    }
  } else {
    Serial.printf("[HTTP] GET... failed, error: %s\n", http.errorToString(httpCode).c_str());
  }

  http.end();
}

void loop() {
  pox.update();

  if (millis() - lastBeat > REPORTING_PERIOD_MS) {
    lastBeat = millis();

    // Mengambil detak jantung saat ini
    int currentHeartrate = pox.getHeartRate();
    // int nibp = 0;
    float temp = 0.0;

    // if (currentHeartrate <= 40) {
    //   nibp = random(81, 90);
    // } else if (currentHeartrate >= 41 && currentHeartrate <= 50) {
    //   nibp = random(101, 110);
    // } else if (currentHeartrate >= 51 && currentHeartrate <= 90) {
    //   nibp = random(111, 219);
    // } else if (currentHeartrate >= 91 && currentHeartrate <= 110) {
    //   nibp = random(111, 219);
    // } else if (currentHeartrate >= 111 && currentHeartrate <= 130) {
    //   nibp = random(111, 219);
    // } else if (currentHeartrate >= 131) {
    //   nibp = random(220, 250);
    // }

    if (currentHeartrate <= 40) {
      temp = 35.0;
    } else if (currentHeartrate >= 41 && currentHeartrate <= 50) {
      temp = random(351, 360) / 10.0; 
    } else if (currentHeartrate >= 51 && currentHeartrate <= 90) {
      temp = random(361, 380) / 10.0;; 
    } else if (currentHeartrate >= 91 && currentHeartrate <= 110) {
      temp = random(380.0; 1, 390) / 1
    } else if (currentHeartrate >= 111 && currentHeartrate <= 130) {
      temp = random(391, 400) / 10.0; 
    } else if (currentHeartrate >= 131) {
      temp = random(410, 500) / 10.0;
    }

    // Menyimpan detak jantung saat ini ke dalam array
    rates[rateSpot++] = currentHeartrate;

    // Menghitung rata-rata detak jantung
    beatAvg = 0;
    for (byte x = 0; x < RATE_SIZE; x++) {
      beatAvg += rates[x];
    }
    beatAvg /= RATE_SIZE;

    // Menampilkan detak jantung saat ini dan rata-ratanya
    if (currentHeartrate < 20) {
      dataHr = "0";
    } else {
      dataHr = String(currentHeartrate);
      dataSpO2 = pox.getSpO2();
      // dataNibp = String(nibp);
      dataSuhu = String(temp);
    }
    Serial.print("\n");
    Serial.print("Heart rate: ");
    Serial.print(currentHeartrate);
    Serial.print("\n");
    Serial.print("Average heart rate: ");
    Serial.print(beatAvg);
    Serial.print("\n");
    Serial.print("SpO2: ");
    Serial.print(dataSpO2);
    Serial.println("%");
    // Serial.print("nibp: ");
    // Serial.print(nibp);
    Serial.print("\n");
    Serial.print("suhu: ");
    Serial.print(temp);
    Serial.print("\n");

    // Mengatur ulang indeks untuk menyimpan detak terakhir
    if (rateSpot >= RATE_SIZE) {
      rateSpot = 0;
    }
    kirimdata();
  }
}
