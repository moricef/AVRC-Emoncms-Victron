#ifndef SD_H
#define SD_H

#include <stdint.h>

// SD card functions (simplified)
void sd_init(void);
uint8_t sd_write_data(const char* data);
void sd_create_filename(char* filename);

#endif