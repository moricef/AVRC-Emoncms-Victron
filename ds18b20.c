#include "ds18b20.h"
#include "config.h"
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

// OneWire pin macros
#define OW_DDR   DDRL
#define OW_PORT  PORTL
#define OW_PIN   PINL
#define OW_BIT   ONEWIRE_PIN

#define OW_LOW()    (OW_DDR |= (1 << OW_BIT))
#define OW_HIGH()   (OW_DDR &= ~(1 << OW_BIT))
#define OW_READ()   (OW_PIN & (1 << OW_BIT))

// DS18B20 commands
#define DS18B20_CMD_CONVERT     0x44
#define DS18B20_CMD_READ_SCRATCH 0xBE
#define DS18B20_CMD_SKIP_ROM    0xCC

void ds18b20_init(void) {
    // Configure pin as input with pull-up
    OW_HIGH();
    OW_PORT |= (1 << OW_BIT);  // Enable pull-up
}

int16_t ds18b20_read_temp(void) {
    uint8_t data[9];
    int16_t temp_raw;
    
    // Reset and check presence
    if (!onewire_reset()) {
        return -32768;  // Error: no device present
    }
    
    // Skip ROM and start conversion
    onewire_write_byte(DS18B20_CMD_SKIP_ROM);
    onewire_write_byte(DS18B20_CMD_CONVERT);
    
    // Wait for conversion (750ms max for 12-bit)
    _delay_ms(750);
    
    // Reset and read scratchpad
    if (!onewire_reset()) {
        return -32768;  // Error: device disappeared
    }
    
    onewire_write_byte(DS18B20_CMD_SKIP_ROM);
    onewire_write_byte(DS18B20_CMD_READ_SCRATCH);
    
    // Read 9 bytes from scratchpad
    for (uint8_t i = 0; i < 9; i++) {
        data[i] = onewire_read_byte();
    }
    
    // Check CRC
    if (onewire_crc8(data, 8) != data[8]) {
        return -32767;  // CRC error
    }
    
    // Extract temperature (16-bit signed)
    temp_raw = (data[1] << 8) | data[0];
    
    // Convert to temperature * 100
    // DS18B20 resolution is 0.0625°C per LSB
    // temp_raw * 0.0625 * 100 = temp_raw * 6.25 = temp_raw * 25 / 4
    return (temp_raw * 25) / 4;
}

uint8_t onewire_reset(void) {
    uint8_t presence;
    
    cli();  // Disable interrupts for timing
    
    // Pull line low for 480µs minimum
    OW_LOW();
    _delay_us(480);
    
    // Release line and wait 70µs
    OW_HIGH();
    _delay_us(70);
    
    // Check for presence pulse
    presence = !OW_READ();
    
    // Wait for end of presence pulse
    _delay_us(410);
    
    sei();  // Re-enable interrupts
    
    return presence;
}

void onewire_write_bit(uint8_t bit) {
    cli();
    
    // Pull line low
    OW_LOW();
    
    if (bit) {
        // Write '1': short low pulse
        _delay_us(6);
        OW_HIGH();
        _delay_us(64);
    } else {
        // Write '0': long low pulse  
        _delay_us(60);
        OW_HIGH();
        _delay_us(10);
    }
    
    sei();
}

uint8_t onewire_read_bit(void) {
    uint8_t bit;
    
    cli();
    
    // Pull line low for 3µs
    OW_LOW();
    _delay_us(3);
    
    // Release line and wait 10µs
    OW_HIGH();
    _delay_us(10);
    
    // Read bit
    bit = OW_READ() ? 1 : 0;
    
    // Wait for end of timeslot
    _delay_us(53);
    
    sei();
    
    return bit;
}

void onewire_write_byte(uint8_t data) {
    for (uint8_t i = 0; i < 8; i++) {
        onewire_write_bit(data & 0x01);
        data >>= 1;
    }
}

uint8_t onewire_read_byte(void) {
    uint8_t data = 0;
    
    for (uint8_t i = 0; i < 8; i++) {
        data >>= 1;
        if (onewire_read_bit()) {
            data |= 0x80;
        }
    }
    
    return data;
}

uint8_t onewire_crc8(uint8_t* data, uint8_t len) {
    uint8_t crc = 0;
    
    for (uint8_t i = 0; i < len; i++) {
        uint8_t inbyte = data[i];
        for (uint8_t j = 0; j < 8; j++) {
            uint8_t mix = (crc ^ inbyte) & 0x01;
            crc >>= 1;
            if (mix) crc ^= 0x8C;
            inbyte >>= 1;
        }
    }
    
    return crc;
}