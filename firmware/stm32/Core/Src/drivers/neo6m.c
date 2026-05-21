#include "drivers/neo6m.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

void neo6m_init(Neo6mHandle_t *dev, UART_HandleTypeDef *huart) {
    dev->huart     = huart;
    dev->line_pos  = 0;
    dev->fix_ready = false;
    memset(&dev->latest, 0, sizeof(dev->latest));
    HAL_UART_Receive_DMA(huart, dev->dma_buf, NEO6M_DMA_BUF_SIZE);
}

/* Convert NMEA DDMM.MMMMM to decimal degrees */
static float nmea_to_deg(const char *field) {
    float raw = atof(field);
    int   deg = (int)(raw / 100);
    float min = raw - deg * 100.0f;
    return deg + min / 60.0f;
}

/* Parse a single null-terminated NMEA sentence */
static void parse_sentence(Neo6mHandle_t *dev, char *line) {
    /* Validate checksum */
    char *star = strrchr(line, '*');
    if (!star) return;
    *star = '\0';
    uint8_t chk = 0;
    for (char *p = line + 1; *p; p++) chk ^= (uint8_t)*p;
    if (chk != (uint8_t)strtol(star + 1, NULL, 16)) return;

    char *tok = strtok(line, ",");
    if (!tok) return;

    if (strcmp(tok, "$GPRMC") == 0 || strcmp(tok, "$GNRMC") == 0) {
        /* Field 1: time, 2: status, 3: lat, 4: N/S, 5: lon, 6: E/W, 7: speed_knots */
        char *fields[10];
        for (int i = 0; i < 10; i++) fields[i] = strtok(NULL, ",");
        if (!fields[1] || fields[1][0] != 'A') return; /* no fix */
        dev->latest.lat        = nmea_to_deg(fields[2]);
        if (fields[3] && fields[3][0] == 'S') dev->latest.lat = -dev->latest.lat;
        dev->latest.lon        = nmea_to_deg(fields[4]);
        if (fields[5] && fields[5][0] == 'W') dev->latest.lon = -dev->latest.lon;
        dev->latest.speed_kmh  = atof(fields[6]) * 1.852f;
        dev->latest.valid      = true;
        dev->fix_ready         = true;
    } else if (strcmp(tok, "$GPGGA") == 0 || strcmp(tok, "$GNGGA") == 0) {
        /* Field 7: sats, 8: hdop */
        char *fields[10];
        for (int i = 0; i < 10; i++) fields[i] = strtok(NULL, ",");
        if (fields[6]) dev->latest.sats = (uint8_t)atoi(fields[6]);
        if (fields[7]) dev->latest.hdop = atof(fields[7]);
    }
}

void neo6m_process_dma(Neo6mHandle_t *dev, uint16_t dma_pos) {
    static uint16_t last_pos = 0;
    uint16_t sz = NEO6M_DMA_BUF_SIZE;
    while (last_pos != dma_pos) {
        uint8_t byte = dev->dma_buf[last_pos];
        last_pos = (last_pos + 1) % sz;
        if (byte == '\n') {
            if (dev->line_pos > 0) {
                dev->line_buf[dev->line_pos] = '\0';
                parse_sentence(dev, dev->line_buf);
                dev->line_pos = 0;
            }
        } else if (byte != '\r' && dev->line_pos < 127) {
            dev->line_buf[dev->line_pos++] = (char)byte;
        }
    }
}

bool neo6m_get_fix(Neo6mHandle_t *dev, GpsFix_t *out) {
    if (!dev->fix_ready) return false;
    *out = dev->latest;
    dev->fix_ready = false;
    return true;
}
