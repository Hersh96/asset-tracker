#include "wifi_manager.h"
#include <WiFi.h>

static const char *SSID     = "YOUR_SSID";
static const char *PASSWORD = "YOUR_PASSWORD";

void wifi_manager_init() {
    WiFi.mode(WIFI_STA);
    WiFi.begin(SSID, PASSWORD);
    Serial.print("[WiFi] Connecting");
    uint8_t retries = 0;
    while (WiFi.status() != WL_CONNECTED && retries++ < 30) {
        delay(500);
        Serial.print('.');
    }
    if (WiFi.status() == WL_CONNECTED) {
        Serial.printf("\n[WiFi] Connected, IP: %s\n", WiFi.localIP().toString().c_str());
    } else {
        Serial.println("\n[WiFi] Failed — rebooting in 5s");
        delay(5000);
        ESP.restart();
    }
}

bool wifi_manager_connected() {
    return WiFi.status() == WL_CONNECTED;
}
