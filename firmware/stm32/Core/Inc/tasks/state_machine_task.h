#pragma once
void StateMachine_Task(void *pvParameters);

/* Geofence center — set at compile time, overridable via CMD message */
extern float g_geofence_lat;
extern float g_geofence_lon;
extern float g_geofence_radius_m;
