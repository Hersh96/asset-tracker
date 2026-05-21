#include "ota_manager.h"
#include "uart_bridge.h"
#include <HTTPUpdate.h>
#include <HTTPClient.h>
#include <WiFi.h>
#include <ArduinoJson.h>
#include <Arduino.h>

#define BOOT0_PIN 4
#define NRST_PIN  5

void ota_manager_init() {
    pinMode(BOOT0_PIN, OUTPUT);
    pinMode(NRST_PIN,  OUTPUT);
    digitalWrite(BOOT0_PIN, LOW);
    digitalWrite(NRST_PIN,  HIGH);
}

void ota_manager_loop() {}

static void esp32_ota(const char *url) {
    Serial.printf("[OTA] ESP32 updating from %s\n", url);
    WiFiClient client;
    httpUpdate.rebootOnUpdate(true);
    auto result = httpUpdate.update(client, url);
    if (result != HTTP_UPDATE_OK)
        Serial.printf("[OTA] Failed: %d\n", httpUpdate.getLastError());
}

static void stm32_ota(const char *url) {
    Serial.printf("[OTA] STM32 downloading from %s\n", url);
    WiFiClient client;
    HTTPClient http;
    http.begin(client, url);
    int code = http.GET();
    if (code != 200) { Serial.printf("[OTA] HTTP %d\n", code); return; }
    int sz = http.getSize();
    uint8_t *fw = (uint8_t *)malloc(sz);
    if (!fw) { Serial.println("[OTA] OOM"); return; }
    http.getStream().readBytes(fw, sz);
    http.end();

    /* Notify STM32 */
    char meta[32];
    snprintf(meta, sizeof(meta), "{\"size\":%d}", sz);
    UartFrame ready = { .type = UART_MSG_OTA_READY, .len = (uint8_t)strlen(meta) };
    memcpy(ready.payload, meta, ready.len);
    uart_bridge_send(ready);
    delay(200);

    /* Enter STM32 bootloader via BOOT0 + NRST */
    digitalWrite(BOOT0_PIN, HIGH);
    digitalWrite(NRST_PIN, LOW); delay(10);
    digitalWrite(NRST_PIN, HIGH); delay(100);

    /* AN3155 UART bootloader sync */
    Serial2.setTimeout(1000);
    Serial2.write(0x7F);
    if (Serial2.read() != 0x79) {
        Serial.println("[OTA] STM32 bootloader sync failed");
    } else {
        Serial.println("[OTA] STM32 sync OK — implement AN3155 page write per ST AppNote §3.3");
    }
    free(fw);
    digitalWrite(BOOT0_PIN, LOW);
    digitalWrite(NRST_PIN, LOW); delay(10);
    digitalWrite(NRST_PIN, HIGH);
}

void ota_manager_handle_cmd(const char *json) {
    JsonDocument doc;
    if (deserializeJson(doc, json) != DeserializationError::Ok) return;
    const char *cmd    = doc["cmd"];
    const char *target = doc["target"];
    const char *url    = doc["url"];
    if (!cmd || strcmp(cmd, "ota") != 0 || !target || !url) return;
    if (strcmp(target, "esp32") == 0) esp32_ota(url);
    else if (strcmp(target, "stm32") == 0) stm32_ota(url);
}
