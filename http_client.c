#include "http_client.h"
#include <stdio.h>
#include <string.h>

void http_build_request(char* buffer, uint16_t buffer_size, 
                       uint32_t timestamp, int16_t temperature, uint16_t h2_ppm,
                       uint16_t current1, uint16_t current2,
                       victron_device_t* mppt, victron_device_t* inverter, 
                       victron_device_t* bmv) {
    
    // Start HTTP GET request
    strcpy(buffer, "GET /emoncms/input/bulk?data=[[");
    
    // Add sensor data (nodes 0-3)
    append_sensor_data(buffer, "temp", temperature, 0);
    strcat(buffer, "],[");
    append_sensor_data(buffer, "H2", h2_ppm, 1);  
    strcat(buffer, "],[");
    append_sensor_data(buffer, "power1", current1 * 230, 2);  // Convert to power
    strcat(buffer, "],[");
    append_sensor_data(buffer, "power2", current2 * 230, 3);
    strcat(buffer, "],[");
    
    // Add Victron device data (nodes 4-6)
    append_victron_data(buffer, mppt, 4);
    strcat(buffer, "],[");
    append_victron_data(buffer, inverter, 5);
    strcat(buffer, "],[");
    append_victron_data(buffer, bmv, 6);
    
    // Finish request
    strcat(buffer, "]]&time=");
    
    // Add timestamp
    char temp_str[16];
    sprintf(temp_str, "%lu", timestamp - 7200);  // UTC-2 adjustment
    strcat(buffer, temp_str);
    
    strcat(buffer, "&apikey=" API_KEY);
    strcat(buffer, " HTTP/1.1\r\n");
    strcat(buffer, "Host: localhost\r\n");
    strcat(buffer, "User-Agent: AVR-baremetal\r\n");
    strcat(buffer, "Connection: close\r\n\r\n");
}

void append_sensor_data(char* buffer, const char* name, int16_t value, uint8_t node) {
    char temp_str[32];
    
    sprintf(temp_str, "%d,%d,{\"%s\":", NODE_ID, node, name);
    strcat(buffer, temp_str);
    
    if (strcmp(name, "temp") == 0) {
        // Temperature is fixed point (*100)
        sprintf(temp_str, "%d.%02d", value / 100, value % 100);
    } else {
        sprintf(temp_str, "%d", value);
    }
    strcat(buffer, temp_str);
    strcat(buffer, "}");
}

void append_victron_data(char* buffer, victron_device_t* device, uint8_t node) {
    char temp_str[64];
    
    sprintf(temp_str, "%d,%d,{", NODE_ID, node);
    strcat(buffer, temp_str);
    
    // Add key Victron parameters (simplified)
    uint8_t first = 1;
    for (uint8_t i = 3; i < device->num_keywords && i < 8; i++) {  // Skip PID, FW, SER
        if (device->values[i][0] != '\0') {  // Value exists
            if (!first) strcat(buffer, ",");
            
            // Add key-value pair (simplified key names)
            const char* keys[] = {"V", "I", "VPV", "PPV", "CS"};
            if (i-3 < 5) {
                sprintf(temp_str, "\"%s\":%s", keys[i-3], device->values[i]);
                strcat(buffer, temp_str);
                first = 0;
            }
        }
    }
    
    strcat(buffer, "}");
}