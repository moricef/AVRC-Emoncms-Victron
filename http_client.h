#ifndef HTTP_CLIENT_H
#define HTTP_CLIENT_H

#include <stdint.h>
#include "config.h"

// HTTP request builder
void http_build_request(char* buffer, uint16_t buffer_size, 
                       uint32_t timestamp, int16_t temperature, uint16_t h2_ppm,
                       uint16_t current1, uint16_t current2,
                       victron_device_t* mppt, victron_device_t* inverter, 
                       victron_device_t* bmv);

// Helper functions
void append_sensor_data(char* buffer, const char* name, int16_t value, uint8_t node);
void append_victron_data(char* buffer, victron_device_t* device, uint8_t node);

#endif