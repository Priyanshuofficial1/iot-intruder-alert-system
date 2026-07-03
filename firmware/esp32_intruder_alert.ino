#include <WiFi.h>
#include <HTTPClient.h>

const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* BOT_TOKEN = "YOUR_TELEGRAM_BOT_TOKEN";
const char* CHAT_ID = "YOUR_CHAT_ID";

const int PIR_PIN = 27;
const int BUZZER_PIN = 26;
const unsigned long ALERT_COOLDOWN_MS = 30000;

unsigned long lastAlertTime = 0;

void sendTelegramAlert(String message) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected. Alert not sent.");
    return;
  }

  HTTPClient http;
  String url = "https://api.telegram.org/bot" + String(BOT_TOKEN)
    + "/sendMessage?chat_id=" + String(CHAT_ID)
    + "&text=" + message;

  http.begin(url);
  int statusCode = http.GET();
  Serial.print("Telegram status: ");
  Serial.println(statusCode);
  http.end();
}

void setup() {
  Serial.begin(115200);
  pinMode(PIR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to WiFi");
}

void loop() {
  int motionDetected = digitalRead(PIR_PIN);
  unsigned long now = millis();

  if (motionDetected == HIGH && now - lastAlertTime > ALERT_COOLDOWN_MS) {
    Serial.println("Motion detected. Sending alert.");
    digitalWrite(BUZZER_PIN, HIGH);
    delay(1000);
    digitalWrite(BUZZER_PIN, LOW);

    sendTelegramAlert("Intruder alert: motion detected by ESP32 security system.");
    lastAlertTime = now;
  }

  delay(200);
}

