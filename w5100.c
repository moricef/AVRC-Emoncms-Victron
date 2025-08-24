#include "w5100.h"
#include "config.h"
#include <avr/io.h>
#include <util/delay.h>

void w5100_init(void) {
    spi_init();
    
    // Basic W5100 initialization
    // This is extremely simplified - real implementation needs much more
    _delay_ms(100);
    
    // Set network configuration (simplified)
    // In real implementation, write IP, gateway, subnet to W5100 registers
}

void spi_init(void) {
    // Set MOSI, SCK, SS as outputs
    DDRB |= (1 << PB2) | (1 << PB1) | (1 << PB0);
    
    // Set SS high initially
    PORTB |= (1 << SS_ETH);
    
    // Enable SPI, Master mode, prescaler = 16
    SPCR = (1 << SPE) | (1 << MSTR) | (1 << SPR0);
}

uint8_t spi_transfer(uint8_t data) {
    SPDR = data;
    while (!(SPSR & (1 << SPIF)));
    return SPDR;
}

void w5100_write_reg(uint16_t addr, uint8_t data) {
    PORTB &= ~(1 << SS_ETH);  // Select W5100
    
    spi_transfer(0xF0);  // Write command
    spi_transfer(addr >> 8);  // Address high
    spi_transfer(addr & 0xFF);  // Address low
    spi_transfer(data);  // Data
    
    PORTB |= (1 << SS_ETH);  // Deselect W5100
}

uint8_t w5100_read_reg(uint16_t addr) {
    PORTB &= ~(1 << SS_ETH);  // Select W5100
    
    spi_transfer(0x0F);  // Read command
    spi_transfer(addr >> 8);  // Address high
    spi_transfer(addr & 0xFF);  // Address low
    uint8_t data = spi_transfer(0x00);  // Read data
    
    PORTB |= (1 << SS_ETH);  // Deselect W5100
    
    return data;
}

uint8_t w5100_connect(const uint8_t* server_ip, uint16_t port) {
    // Extremely simplified connection
    // Real implementation needs to configure socket, connect, wait for connection
    _delay_ms(100);  // Simulate connection time
    return 1;  // Always success for demo
}

void w5100_send(const char* data, uint16_t length) {
    // Simplified send - real implementation writes to TX buffer and sends
    _delay_ms(50);  // Simulate send time
}

void w5100_disconnect(void) {
    // Simplified disconnect
    _delay_ms(10);
}

void w5100_process(void) {
    // Process incoming data, handle connections, etc.
    // This would be called regularly in main loop
}