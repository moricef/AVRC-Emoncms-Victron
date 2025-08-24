#ifndef RTC_H
#define RTC_H

#include <stdint.h>

// DS1307 I2C address
#define DS1307_ADDR 0x68

// Function prototypes
void rtc_init(void);
uint32_t rtc_get_timestamp(void);
void rtc_set_time(uint8_t hour, uint8_t minute, uint8_t second, 
                  uint8_t day, uint8_t month, uint16_t year);

// I2C functions
void i2c_init(void);
void i2c_start(void);
void i2c_stop(void);
void i2c_write(uint8_t data);
uint8_t i2c_read(uint8_t ack);

// BCD conversion
uint8_t bcd_to_dec(uint8_t bcd);
uint8_t dec_to_bcd(uint8_t dec);

#endif