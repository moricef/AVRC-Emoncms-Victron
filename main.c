#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/wdt.h>
#include <util/delay.h>
#include <string.h>
#include <stdio.h>

#include "config.h"
#include "uart.h"
#include "w5100.h"
#include "ds18b20.h"
#include "mq8.h"
#include "rtc.h"
#include "sd.h"
#include "victron_parser.h"
#include "http_client.h"

// Global device instances
victron_device_t mppt_device;
victron_device_t inverter_device; 
victron_device_t bmv_device;

// Sensor data
static int16_t temperature = 0;    // Temperature * 100 (fixed point)
static uint16_t h2_ppm = 0;        // H2 concentration in ppm
static uint16_t current1 = 0;      // Current 1 in mA
static uint16_t current2 = 0;      // Current 2 in mA

// Timing
static uint32_t last_reading = 0;
static uint32_t system_ticks = 0;

// Forward declarations
void init_system(void);
void init_gpio(void);
void read_sensors(void);
void control_ventilation(void);
void process_data(void);
uint32_t millis(void);

// System tick interrupt (every 1ms)
ISR(TIMER0_COMPA_vect) {
    system_ticks++;
}

int main(void) {
    // Initialize system
    init_system();
    
    uart_puts_P(PSTR("Victron Monitor v2.0 - Bare Metal\r\n"));
    uart_puts_P(PSTR("Free RAM: "));
    
    // Main loop
    while (1) {
        wdt_reset();  // Reset watchdog
        
        // Process incoming Victron data
        victron_process_uart(&mppt_device, 0);     // UART1
        victron_process_uart(&inverter_device, 1); // UART2  
        victron_process_uart(&bmv_device, 2);      // UART3
        
        // Read sensors and process data every 10 seconds
        if ((millis() - last_reading) >= DATA_INTERVAL) {
            read_sensors();
            control_ventilation();
            process_data();
            last_reading = millis();
        }
        
        // Handle network communication
        w5100_process();
    }
    
    return 0;
}

void init_system(void) {
    // Disable watchdog during initialization
    wdt_disable();
    
    // Initialize GPIO
    init_gpio();
    
    // Initialize timer for millis()
    TCCR0A = (1 << WGM01);  // CTC mode
    TCCR0B = (1 << CS01) | (1 << CS00);  // Prescaler 64
    OCR0A = 249;  // 1ms interrupt at 16MHz
    TIMSK0 = (1 << OCIE0A);  // Enable interrupt
    
    // Initialize peripherals
    uart_init();
    w5100_init();
    ds18b20_init();
    mq8_init();
    rtc_init();
    sd_init();
    
    // Initialize Victron parsers
    victron_init_device(&mppt_device, mppt_keywords, MPPT_NUM_KEYWORDS);
    victron_init_device(&inverter_device, inverter_keywords, INVERTER_NUM_KEYWORDS);
    victron_init_device(&bmv_device, bmv_keywords, BMV_NUM_KEYWORDS);
    
    // Enable interrupts
    sei();
    
    // Enable watchdog (8 seconds)
    wdt_enable(WDTO_8S);
}

void init_gpio(void) {
    // Set relay pins as outputs
    DDRE |= (1 << RELAY1_PIN);
    DDRH |= (1 << RELAY2_PIN);
    
    // Initialize relays (ventilation OFF)
    PORTE &= ~(1 << RELAY1_PIN);  // Relay 1 OFF
    PORTH |= (1 << RELAY2_PIN);   // Relay 2 ON
    
    // Set SS pins as outputs for SPI devices
    DDRB |= (1 << SS_SD) | (1 << SS_ETH);
    PORTB |= (1 << SS_SD) | (1 << SS_ETH);  // Deselect both
}

void read_sensors(void) {
    // Read temperature
    temperature = ds18b20_read_temp();
    
    // Read H2 concentration
    h2_ppm = mq8_read_ppm();
    
    // Read current sensors (simplified ADC read)
    ADMUX = (1 << REFS0) | CT1_PIN;  // AVCC reference, CT1 pin
    ADCSRA |= (1 << ADSC);  // Start conversion
    while (ADCSRA & (1 << ADSC));  // Wait for completion
    current1 = ADC;
    
    ADMUX = (1 << REFS0) | CT2_PIN;  // AVCC reference, CT2 pin  
    ADCSRA |= (1 << ADSC);  // Start conversion
    while (ADCSRA & (1 << ADSC));  // Wait for completion
    current2 = ADC;
    
    // Convert ADC to current (simplified)
    // Original: Irms = emon.calcIrms(1480) with calibration 29
    current1 = (current1 * 29) / 100;  // Approximate conversion
    current2 = (current2 * 29) / 100;
}

void control_ventilation(void) {
    // Check if ventilation should be activated
    // temperature is in 0.01°C, TEMP_MAX is 2700 (27.00°C)
    if (temperature >= TEMP_MAX || h2_ppm >= H2_MAX) {
        // Activate ventilation
        PORTE |= (1 << RELAY1_PIN);   // Relay 1 ON
        PORTH &= ~(1 << RELAY2_PIN);  // Relay 2 OFF
    } else {
        // Deactivate ventilation
        PORTE &= ~(1 << RELAY1_PIN);  // Relay 1 OFF  
        PORTH |= (1 << RELAY2_PIN);   // Relay 2 ON
    }
}

void process_data(void) {
    char buffer[HTTP_BUFFER_SIZE];
    uint32_t timestamp = rtc_get_timestamp();
    uint8_t server_ip[] = SERVER_IP;
    
    // Print sensor data to UART for debugging
    uart_puts_P(PSTR("Temperature: "));
    uart_print_int(temperature / 100);
    uart_putc('.');
    uart_print_int(temperature % 100);
    uart_puts_P(PSTR("C\r\n"));
    
    uart_puts_P(PSTR("H2: "));
    uart_print_int(h2_ppm);
    uart_puts_P(PSTR(" ppm\r\n"));
    
    // Build HTTP request
    http_build_request(buffer, sizeof(buffer), timestamp, 
                       temperature, h2_ppm, current1, current2,
                       &mppt_device, &inverter_device, &bmv_device);
    
    // Try to send data
    if (w5100_connect(server_ip, SERVER_PORT)) {
        w5100_send(buffer, strlen(buffer));
        w5100_disconnect();
        uart_puts_P(PSTR("Data sent to server\r\n"));
    } else {
        // Save to SD card if network fails
        sd_write_data(buffer);
        uart_puts_P(PSTR("Data saved to SD card\r\n"));
    }
}

uint32_t millis(void) {
    uint32_t ticks;
    cli();
    ticks = system_ticks;
    sei();
    return ticks;
}