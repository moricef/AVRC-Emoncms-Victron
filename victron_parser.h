#ifndef VICTRON_PARSER_H
#define VICTRON_PARSER_H

#include <stdint.h>
#include "config.h"

// Parser states
typedef enum {
    PARSER_IDLE,
    PARSER_RECEIVING,
    PARSER_PROCESSING
} parser_state_t;

// Device structure (already defined in config.h)
// victron_device_t

// Function prototypes
void victron_init_device(victron_device_t* device, const char* const* keywords, uint8_t num_keywords);
void victron_process_uart(victron_device_t* device, uint8_t uart_id);
uint8_t victron_parse_line(victron_device_t* device, const char* line);
uint8_t calculate_checksum(const char* data, uint16_t length);

// Keywords stored in PROGMEM
extern const char mppt_keyword_0[] PROGMEM;
extern const char mppt_keyword_1[] PROGMEM;
extern const char mppt_keyword_2[] PROGMEM;
extern const char mppt_keyword_3[] PROGMEM;
extern const char mppt_keyword_4[] PROGMEM;
extern const char mppt_keyword_5[] PROGMEM;
extern const char mppt_keyword_6[] PROGMEM;
extern const char mppt_keyword_7[] PROGMEM;
extern const char mppt_keyword_8[] PROGMEM;
extern const char mppt_keyword_9[] PROGMEM;
extern const char mppt_keyword_10[] PROGMEM;
extern const char mppt_keyword_11[] PROGMEM;
extern const char mppt_keyword_12[] PROGMEM;
extern const char mppt_keyword_13[] PROGMEM;
extern const char mppt_keyword_14[] PROGMEM;
extern const char mppt_keyword_15[] PROGMEM;
extern const char mppt_keyword_16[] PROGMEM;

extern const char* const mppt_keywords[] PROGMEM;
extern const uint8_t MPPT_NUM_KEYWORDS;

extern const char* const inverter_keywords[] PROGMEM;
extern const uint8_t INVERTER_NUM_KEYWORDS;

extern const char* const bmv_keywords[] PROGMEM;
extern const uint8_t BMV_NUM_KEYWORDS;

#endif