

#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>   

const char* WIFI_SSID     = "YOUR_WIFI_SSID";     
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";  

const char* URL = "http://wttr.in/Istanbul?format=j1";

const unsigned long UPDATE_INTERVAL_MS = 60000UL;  

const int PIN_RED    = 25;
const int PIN_YELLOW = 26;
const int PIN_BLUE   = 27;

const float TEMP_COLD = 10.0f;
const float TEMP_HOT  = 25.0f;

unsigned long lastUpdate = 0;

void ledsOff() {
  digitalWrite(PIN_RED,    LOW);
  digitalWrite(PIN_YELLOW, LOW);
  digitalWrite(PIN_BLUE,   LOW);
}

void setTemperatureLED(float tempC) {
  ledsOff();
  if (tempC < TEMP_COLD) {
    digitalWrite(PIN_BLUE, HIGH);
    Serial.printf("🔵 Mavi LED  – Soğuk (%.1f °C)\n", tempC);
  } else if (tempC < TEMP_HOT) {
    digitalWrite(PIN_YELLOW, HIGH);
    Serial.printf("🟡 Sarı LED  – Ilık  (%.1f °C)\n", tempC);
  } else {
    digitalWrite(PIN_RED, HIGH);
    Serial.printf("🔴 Kırmızı LED – Sıcak (%.1f °C)\n", tempC);
  }
}

void blinkError() {
  for (int i = 0; i < 3; i++) {
    digitalWrite(PIN_RED,    HIGH);
    digitalWrite(PIN_YELLOW, HIGH);
    digitalWrite(PIN_BLUE,   HIGH);
    delay(200);
    ledsOff();
    delay(200);
  }
}

float fetchTemperature() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("⚠️  WiFi bağlantısı yok!");
    return -999.0f;
  }

  HTTPClient http;
  http.begin(URL);
  http.addHeader("User-Agent", "ESP32WeatherStation/1.0");
  http.setTimeout(10000);

  Serial.println("📡 wttr.in'den veri çekiliyor...");
  int httpCode = http.GET();

  if (httpCode != HTTP_CODE_OK) {
    Serial.printf("❌ HTTP hatası: %d\n", httpCode);
    http.end();
    return -999.0f;
  }

  String payload = http.getString();
  http.end();

  DynamicJsonDocument doc(8192);
  DeserializationError err = deserializeJson(doc, payload);

  if (err) {
    Serial.print("❌ JSON hatası: ");
    Serial.println(err.f_str());
    return -999.0f;
  }

  const char* tempStr  = doc["current_condition"][0]["temp_C"];
  const char* feelStr  = doc["current_condition"][0]["FeelsLikeC"];
  const char* humidity = doc["current_condition"][0]["humidity"];
  const char* desc     = doc["current_condition"][0]["weatherDesc"][0]["value"];

  float temp = atof(tempStr);

  Serial.println("─────────────────────────────────");
  Serial.printf("🌆 Şehir     : Istanbul\n");
  Serial.printf("🌡  Sıcaklık : %s °C\n", tempStr);
  Serial.printf("🤔 Hissedilen: %s °C\n", feelStr);
  Serial.printf("💧 Nem       : %s%%\n", humidity);
  Serial.printf("☁️  Durum     : %s\n", desc);
  Serial.println("─────────────────────────────────");

  return temp;
}

void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(PIN_RED,    OUTPUT);
  pinMode(PIN_YELLOW, OUTPUT);
  pinMode(PIN_BLUE,   OUTPUT);
  ledsOff();

  Serial.printf("\n📶 WiFi'ya bağlanıyor: %s\n", WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 40) {
    digitalWrite(PIN_BLUE, !digitalRead(PIN_BLUE));
    delay(500);
    Serial.print(".");
    attempts++;
  }
  ledsOff();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.printf("\n✅ WiFi bağlandı! IP: %s\n", WiFi.localIP().toString().c_str());
    digitalWrite(PIN_BLUE,   HIGH); delay(300); ledsOff();
    digitalWrite(PIN_YELLOW, HIGH); delay(300); ledsOff();
    digitalWrite(PIN_RED,    HIGH); delay(300); ledsOff();
  } else {
    Serial.println("\n❌ WiFi bağlanamadı!");
    blinkError();
  }

  lastUpdate = millis() - UPDATE_INTERVAL_MS;
}


void loop() {
  if (millis() - lastUpdate >= UPDATE_INTERVAL_MS) {
    lastUpdate = millis();

    float temp = fetchTemperature();

    if (temp > -999.0f) {
      setTemperatureLED(temp);
    } else {
      blinkError();
    }
  }

  delay(100);
}
