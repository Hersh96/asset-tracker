#include "mqtt_client.h"
#include <PubSubClient.h>
#include <WiFi.h>
#include <Arduino.h>

static const char *MQTT_HOST = "192.168.1.100";
static const int   MQTT_PORT = 1883;
static const char *DEVICE_ID = "tracker-01";

static WiFiClient   s_wifi;
static PubSubClient s_mqtt(s_wifi);
static void       (*s_cmd_cb)(const char *) = nullptr;

static void on_message(char *topic, byte *payload, unsigned int len) {
    char buf[256] = {0};
    memcpy(buf, payload, len < 255 ? len : 255);
    Serial.printf("[MQTT] cmd: %s\n", buf);
    if (s_cmd_cb) s_cmd_cb(buf);
}

static void reconnect() {
    while (!s_mqtt.connected()) {
        Serial.print("[MQTT] Connecting...");
        if (s_mqtt.connect(DEVICE_ID)) {
            s_mqtt.subscribe("tracker/cmd");
            Serial.println(" connected");
        } else {
            Serial.printf(" failed rc=%d, retry in 5s\n", s_mqtt.state());
            delay(5000);
        }
    }
}

void mqtt_client_init() {
    s_mqtt.setServer(MQTT_HOST, MQTT_PORT);
    s_mqtt.setCallback(on_message);
    s_mqtt.setBufferSize(512);
}

void mqtt_client_loop() {
    if (!s_mqtt.connected()) reconnect();
    s_mqtt.loop();
}

bool mqtt_client_publish(const char *topic, const char *payload) {
    return s_mqtt.publish(topic, payload);
}

void mqtt_client_set_cmd_callback(void (*cb)(const char *)) { s_cmd_cb = cb; }
