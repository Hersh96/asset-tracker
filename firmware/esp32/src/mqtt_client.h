#pragma once
#include <stdint.h>

void mqtt_client_init();
void mqtt_client_loop();
bool mqtt_client_publish(const char *topic, const char *payload);
void mqtt_client_set_cmd_callback(void (*cb)(const char *payload));
