#include "DHT.h"
#include "BluetoothSerial.h"

#define DHTPIN 4           // DHT11 sensörü GPIO4'e bağlı
#define DHTTYPE DHT11      // DHT11 sensör tipi
#define FAN_PIN 2          // Fan GPIO2 üzerinden röle ile bağlı
#define BUZZER_PIN 5       // Buzzer GPIO5'e bağlı
#define LED_PIN 25         // Ekstra LED GPIO25'e bağlı

DHT dht(DHTPIN, DHTTYPE);
BluetoothSerial SerialBT;  // Bluetooth serial tanımlama

void setup() {
  pinMode(FAN_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  
  digitalWrite(FAN_PIN, LOW);  // Fan başlangıçta kapalı
  digitalWrite(BUZZER_PIN, LOW); // Buzzer başlangıçta kapalı
  digitalWrite(LED_PIN, LOW);  // LED başlangıçta kapalı

  Serial.begin(9600);
  SerialBT.begin("ESP32-Smart-Greenhouse");  // Bluetooth cihaz adı
  Serial.println("Initializing...");
  dht.begin();
  delay(2000);
}

void loop() {
  float temperature = dht.readTemperature();
  
  if (isnan(temperature)) {
    Serial.println("Sensor error!");
    SerialBT.println("Sensor error!");
    delay(2000);
    return;
  }

  // Seri monitöre ve Bluetooth'a sıcaklık yazdırma
  Serial.print("Temp: ");
  Serial.print(temperature);
  Serial.println(" C");
  SerialBT.print("Temp: ");
  SerialBT.print(temperature);
  SerialBT.println(" C");

  if (temperature < 21) {
    Serial.println("State: Cold");
    SerialBT.println("State: Cold");
    digitalWrite(LED_PIN, LOW);  // LED kapalı
  } else if (temperature <= 28) {
    Serial.println("State: Perfect");
    SerialBT.println("State: Perfect");
    digitalWrite(LED_PIN, HIGH); // LED açık
  } else {
    Serial.println("State: Too Hot");
    SerialBT.println("State: Too Hot");
    digitalWrite(FAN_PIN, HIGH);  // Fanı aç
    if (temperature > 32) {
      digitalWrite(BUZZER_PIN, HIGH);  // Buzzerı aç
    } else {
      digitalWrite(BUZZER_PIN, LOW);   // Buzzerı kapat
    }
  }

  if (temperature <= 28) {
    digitalWrite(FAN_PIN, LOW);   // Fanı kapat
    digitalWrite(BUZZER_PIN, LOW);  // Buzzerı kapat
  }

  delay(2000);  // Sonraki okuma için 2 saniye bekle
}
