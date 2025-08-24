#ifndef DS18B20_H
#define DS18B20_H

#include <stdint.h>

// Return codes
#define DS18B20_OK          0
#define DS18B20_NO_SENSOR   1
#define DS18B20_CRC_ERROR   2
#define DS18B20_INVALID     3

// Function prototypes
void ds18b20_init(void);
int16_t ds18b20_read_temp(void);  // Returns temperature * 100 (e.g. 2543 = 25.43°C)

// Low-level OneWire functions
uint8_t onewire_reset(void);
void onewire_write_bit(uint8_t bit);
uint8_t onewire_read_bit(void);
void onewire_write_byte(uint8_t data);
uint8_t onewire_read_byte(void);
uint8_t onewire_crc8(uint8_t* data, uint8_t len);

#endif