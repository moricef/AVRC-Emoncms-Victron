#include "rtc.h"
#include <avr/io.h>
#include <util/delay.h>

void rtc_init(void) {
    i2c_init();
}

void i2c_init(void) {
    // Set SCL frequency to 100kHz with 16MHz system clock
    TWSR = 0x00;  // Prescaler = 1
    TWBR = 0x48;  // 100kHz
    
    // Enable TWI
    TWCR = (1 << TWEN);
}

void i2c_start(void) {
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)));
}

void i2c_stop(void) {
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
}

void i2c_write(uint8_t data) {
    TWDR = data;
    TWCR = (1 << TWINT) | (1 << TWEN);
    while (!(TWCR & (1 << TWINT)));
}

uint8_t i2c_read(uint8_t ack) {
    if (ack) {
        TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWEA);
    } else {
        TWCR = (1 << TWINT) | (1 << TWEN);
    }
    while (!(TWCR & (1 << TWINT)));
    return TWDR;
}

uint32_t rtc_get_timestamp(void) {
    uint8_t seconds, minutes, hours, day, month;
    uint16_t year;
    
    // Read time from DS1307
    i2c_start();
    i2c_write((DS1307_ADDR << 1) | 0);  // Write mode
    i2c_write(0x00);  // Start at register 0 (seconds)
    
    i2c_start();  // Repeated start
    i2c_write((DS1307_ADDR << 1) | 1);  // Read mode
    
    seconds = bcd_to_dec(i2c_read(1) & 0x7F);
    minutes = bcd_to_dec(i2c_read(1));
    hours = bcd_to_dec(i2c_read(1));
    i2c_read(1);  // Skip day of week
    day = bcd_to_dec(i2c_read(1));
    month = bcd_to_dec(i2c_read(1));
    year = bcd_to_dec(i2c_read(0)) + 2000;
    
    i2c_stop();
    
    // Simple timestamp calculation (days since epoch * 86400 + time)
    // This is a simplified version - for production use a proper algorithm
    uint32_t days = (year - 1970) * 365 + (month - 1) * 30 + day;
    return days * 86400UL + hours * 3600UL + minutes * 60UL + seconds;
}

uint8_t bcd_to_dec(uint8_t bcd) {
    return ((bcd >> 4) * 10) + (bcd & 0x0F);
}

uint8_t dec_to_bcd(uint8_t dec) {
    return ((dec / 10) << 4) | (dec % 10);
}