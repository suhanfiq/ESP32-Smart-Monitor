// ESP32 Smart Monitor - suhu, kelembapan, dan gerakan ke Blynk
// Isi tiga nilai di bawah dari Blynk (jangan commit nilai asli).
#define BLYNK_TEMPLATE_ID "ISI_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "ISI_TEMPLATE_NAME"
#define BLYNK_AUTH_TOKEN "ISI_AUTH_TOKEN"

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <DHT.h>

#define DHTPIN 15
#define DHTTYPE DHT22
#define PIRPIN 14

DHT dht(DHTPIN, DHTTYPE);
char ssid[] = "Wokwi-GUEST";  // WiFi bawaan simulator Wokwi
char pass[] = "";

void setup() {
  Serial.begin(115200);
  dht.begin();
  pinMode(PIRPIN, INPUT);
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop() {
  Blynk.run();
  float suhu = dht.readTemperature();
  float lembap = dht.readHumidity();
  int gerak = digitalRead(PIRPIN);

  Blynk.virtualWrite(V0, suhu);
  Blynk.virtualWrite(V1, lembap);
  Blynk.virtualWrite(V2, gerak);

  Serial.printf("Suhu: %.1f C, Lembap: %.1f%%, Gerak: %d\n", suhu, lembap, gerak);
  delay(2000);
}
