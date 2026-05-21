#include <Arduino.h>
#include "wifi_manager.h"
#include "mqtt_client.h"
#include "uart_bridge.h"
#include "ota_manager.h"

void setup() {
    Serial.begin(115200);
    Serial2.begin(115200, SERIAL_8N1, 16, 17); // RX=GPIO16, TX=GPIO17
    wifi_manager_init();
    mqtt_client_init();
    uart_bridge_init();
    ota_manager_init();

    mqtt_client_set_cmd_callback([](const char *payload) {
        ota_manager_handle_cmd(payload);
    });
    uart_bridge_set_callback([](const UartFrame &f) {
        if (f.type == UART_MSG_TELEMETRY) {
            char json[256] = {0};
            memcpy(json, f.payload, f.len < sizeof(json) - 1 ? f.len : sizeof(json) - 1);
            mqtt_client_publish("tracker/telemetry", json);
        }
    });
}

void loop() {
    uart_bridge_poll();
    mqtt_client_loop();
    ota_manager_loop();
    delay(1);
}
