#include <WiFi.h>
#include <PubSubClient.h>

WiFiClient wifi;
PubSubClient mqtt(wifi);
const unsigned long interval = 5000;
unsigned long lastAttempt = 0;
unsigned long lastPublish = 0;

void publishPot(const char* topic, int pin, const char* name) {
  int moisture = (analogRead(pin) * 100L + 2047) / 4095;
  char value[5];
  snprintf(value, sizeof(value), "%d", moisture);
  bool sent = mqtt.publish(topic, value);
  Serial.printf("%s: %s / 100 (%s)\n", name, value, sent ? "sent" : "failed");
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  WiFi.mode(WIFI_STA);
  WiFi.begin("Wokwi-GUEST", "", 6);
  mqtt.setServer("broker.hivemq.com", 1883);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    delay(100);
    return;
  }
  unsigned long now = millis();
  if (!mqtt.connected()) {
    if (now - lastAttempt < interval) {
      delay(50);
      return;
    }
    lastAttempt = now;
    char id[24];
    snprintf(id, sizeof(id), "greenhouse-%08lx", (unsigned long)esp_random());
    if (!mqtt.connect(id)) {
      Serial.printf("MQTT retry: %d\n", mqtt.state());
      return;
    }
    Serial.println("MQTT connected");
    lastPublish = now - interval;
  }
  mqtt.loop();
  if (now - lastPublish >= interval) {
    lastPublish = now;
    publishPot("greenhouse-demo/e272870-b7d93e21/pot-a", 34, "Pot A");
    publishPot("greenhouse-demo/e272870-b7d93e21/pot-b", 35, "Pot B");
  }
  delay(20);
}
