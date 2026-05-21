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
}

void loop() {
    uart_bridge_poll();
    mqtt_client_loop();
    ota_manager_loop();
    delay(1);
}
