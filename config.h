#ifndef CONFIG_H
#define CONFIG_H

#include <avr/io.h>
#include <avr/pgmspace.h>

// System configuration
#define F_CPU 16000000UL
#define BAUD 19200

// Pin definitions (Arduino Mega)
#define ONEWIRE_PIN PL4     // Pin 49 (Arduino pin 2)
#define MQ8_PIN 0           // ADC0 (A0)
#define RELAY1_PIN PE3      // Pin 5 (Arduino pin 3)  
#define RELAY2_PIN PH4      // Pin 7 (Arduino pin 7)

// CT sensor pins
#define CT1_PIN 0           // ADC0 (A0)
#define CT2_PIN 1           // ADC1 (A1)

// SPI pins (Arduino Mega)
#define SS_SD PB0           // Pin 53 (SD card)
#define SS_ETH PB4          // Pin 10 (Ethernet)

// Network configuration
#define IP_ADDR {192, 168, 5, 53}
#define SUBNET {255, 255, 255, 0}
#define GATEWAY {192, 168, 5, 1}
#define DNS_SERVER {88, 202, 50, 3}
#define MAC_ADDR {0x90, 0xA2, 0xDA, 0x00, 0x69, 0xD5}

// Server configuration
#define SERVER_IP {192, 168, 5, 51}
#define SERVER_PORT 80

// API configuration
#define API_KEY "8bbd25e3b62b4245fea52c4534637ea8"
#define NODE_ID 34

// Sensor thresholds
#define TEMP_MAX 2700       // 27.0°C * 100 (fixed point)
#define H2_MAX 41000        // 41000 ppm

// Buffer sizes (optimized)
#define UART_BUFFER_SIZE 64
#define HTTP_BUFFER_SIZE 256
#define MAX_KEYWORDS 28     // BMV700 has most keywords

// Victron device configurations
typedef struct {
    const char* const* keywords;  // Pointer to keyword array
    uint8_t num_keywords;
    volatile uint8_t rx_head;
    volatile uint8_t rx_tail;
    char rx_buffer[UART_BUFFER_SIZE];
    char values[MAX_KEYWORDS][16];  // Reduced from 33 to 16
} victron_device_t;

// MPPT 150/35 keywords (17 keywords)
extern const char* const mppt_keywords[] PROGMEM;
extern const uint8_t MPPT_NUM_KEYWORDS;

// Phoenix Inverter keywords (11 keywords) 
extern const char* const inverter_keywords[] PROGMEM;
extern const uint8_t INVERTER_NUM_KEYWORDS;

// BMV700 keywords (28 keywords)
extern const char* const bmv_keywords[] PROGMEM;
extern const uint8_t BMV_NUM_KEYWORDS;

// Timing
#define DATA_INTERVAL 10000  // 10 seconds in ms

#endif