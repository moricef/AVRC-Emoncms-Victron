#ifndef W5100_H
#define W5100_H

#include <stdint.h>

// W5100 basic functions (simplified)
void w5100_init(void);
uint8_t w5100_connect(const uint8_t* server_ip, uint16_t port);
void w5100_send(const char* data, uint16_t length);
void w5100_disconnect(void);
void w5100_process(void);

// SPI functions
void spi_init(void);
uint8_t spi_transfer(uint8_t data);
void w5100_write_reg(uint16_t addr, uint8_t data);
uint8_t w5100_read_reg(uint16_t addr);

#endif