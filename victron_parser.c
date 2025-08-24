#include "victron_parser.h"
#include "uart.h"
#include <string.h>
#include <avr/pgmspace.h>

// MPPT keywords in PROGMEM
const char mppt_keyword_0[] PROGMEM = "PID";
const char mppt_keyword_1[] PROGMEM = "FW";
const char mppt_keyword_2[] PROGMEM = "SER#";
const char mppt_keyword_3[] PROGMEM = "V";
const char mppt_keyword_4[] PROGMEM = "I";
const char mppt_keyword_5[] PROGMEM = "VPV";
const char mppt_keyword_6[] PROGMEM = "PPV";
const char mppt_keyword_7[] PROGMEM = "CS";
const char mppt_keyword_8[] PROGMEM = "ERR";
const char mppt_keyword_9[] PROGMEM = "LOAD";
const char mppt_keyword_10[] PROGMEM = "H19";
const char mppt_keyword_11[] PROGMEM = "H20";
const char mppt_keyword_12[] PROGMEM = "H21";
const char mppt_keyword_13[] PROGMEM = "H22";
const char mppt_keyword_14[] PROGMEM = "H23";
const char mppt_keyword_15[] PROGMEM = "HSDS";
const char mppt_keyword_16[] PROGMEM = "Checksum";

const char* const mppt_keywords[] PROGMEM = {
    mppt_keyword_0, mppt_keyword_1, mppt_keyword_2, mppt_keyword_3,
    mppt_keyword_4, mppt_keyword_5, mppt_keyword_6, mppt_keyword_7,
    mppt_keyword_8, mppt_keyword_9, mppt_keyword_10, mppt_keyword_11,
    mppt_keyword_12, mppt_keyword_13, mppt_keyword_14, mppt_keyword_15,
    mppt_keyword_16
};

const uint8_t MPPT_NUM_KEYWORDS = 17;

// Inverter keywords (simplified for space)
const char inv_keyword_0[] PROGMEM = "PID";
const char inv_keyword_1[] PROGMEM = "FW";
const char inv_keyword_2[] PROGMEM = "SER#";
const char inv_keyword_3[] PROGMEM = "MODE";
const char inv_keyword_4[] PROGMEM = "CS";
const char inv_keyword_5[] PROGMEM = "AC_OUT_V";
const char inv_keyword_6[] PROGMEM = "AC_OUT_I";
const char inv_keyword_7[] PROGMEM = "V";
const char inv_keyword_8[] PROGMEM = "AR";
const char inv_keyword_9[] PROGMEM = "WARN";
const char inv_keyword_10[] PROGMEM = "Checksum";

const char* const inverter_keywords[] PROGMEM = {
    inv_keyword_0, inv_keyword_1, inv_keyword_2, inv_keyword_3,
    inv_keyword_4, inv_keyword_5, inv_keyword_6, inv_keyword_7,
    inv_keyword_8, inv_keyword_9, inv_keyword_10
};

const uint8_t INVERTER_NUM_KEYWORDS = 11;

// BMV keywords (simplified - only essential ones)
const char bmv_keyword_0[] PROGMEM = "PID";
const char bmv_keyword_1[] PROGMEM = "V";
const char bmv_keyword_2[] PROGMEM = "I";
const char bmv_keyword_3[] PROGMEM = "P";
const char bmv_keyword_4[] PROGMEM = "CE";
const char bmv_keyword_5[] PROGMEM = "SOC";
const char bmv_keyword_6[] PROGMEM = "TTG";
const char bmv_keyword_7[] PROGMEM = "Alarm";
const char bmv_keyword_8[] PROGMEM = "Relay";
const char bmv_keyword_9[] PROGMEM = "AR";
const char bmv_keyword_10[] PROGMEM = "BMV";
const char bmv_keyword_11[] PROGMEM = "FW";
const char bmv_keyword_12[] PROGMEM = "Checksum";
const char bmv_keyword_13[] PROGMEM = "H1";
const char bmv_keyword_14[] PROGMEM = "H2";
const char bmv_keyword_15[] PROGMEM = "H3";
const char bmv_keyword_16[] PROGMEM = "H4";
const char bmv_keyword_17[] PROGMEM = "H5";
const char bmv_keyword_18[] PROGMEM = "H6";
const char bmv_keyword_19[] PROGMEM = "H7";
const char bmv_keyword_20[] PROGMEM = "H8";
const char bmv_keyword_21[] PROGMEM = "H9";
const char bmv_keyword_22[] PROGMEM = "H10";
const char bmv_keyword_23[] PROGMEM = "H11";
const char bmv_keyword_24[] PROGMEM = "H12";
const char bmv_keyword_25[] PROGMEM = "H17";
const char bmv_keyword_26[] PROGMEM = "H18";
const char bmv_keyword_27[] PROGMEM = "Checksum";

const char* const bmv_keywords[] PROGMEM = {
    bmv_keyword_0, bmv_keyword_1, bmv_keyword_2, bmv_keyword_3,
    bmv_keyword_4, bmv_keyword_5, bmv_keyword_6, bmv_keyword_7,
    bmv_keyword_8, bmv_keyword_9, bmv_keyword_10, bmv_keyword_11,
    bmv_keyword_12, bmv_keyword_13, bmv_keyword_14, bmv_keyword_15,
    bmv_keyword_16, bmv_keyword_17, bmv_keyword_18, bmv_keyword_19,
    bmv_keyword_20, bmv_keyword_21, bmv_keyword_22, bmv_keyword_23,
    bmv_keyword_24, bmv_keyword_25, bmv_keyword_26, bmv_keyword_27
};

const uint8_t BMV_NUM_KEYWORDS = 28;

void victron_init_device(victron_device_t* device, const char* const* keywords, uint8_t num_keywords) {
    device->keywords = keywords;
    device->num_keywords = num_keywords;
    device->rx_head = 0;
    device->rx_tail = 0;
    
    // Clear all values
    for (uint8_t i = 0; i < num_keywords; i++) {
        device->values[i][0] = '\0';
    }
}

void victron_process_uart(victron_device_t* device, uint8_t uart_id) {
    static char line_buffer[UART_BUFFER_SIZE];
    static uint8_t line_pos = 0;
    uint8_t available = 0;
    
    // Check UART availability based on ID
    switch (uart_id) {
        case 0: available = uart1_available(); break;
        case 1: available = uart2_available(); break;
        case 2: available = uart3_available(); break;
        default: return;
    }
    
    while (available) {
        char c = 0;
        
        // Read from appropriate UART
        switch (uart_id) {
            case 0: c = uart1_read(); break;
            case 1: c = uart2_read(); break;
            case 2: c = uart3_read(); break;
        }
        
        if (c == '\n') {
            // End of line - process it
            line_buffer[line_pos] = '\0';
            victron_parse_line(device, line_buffer);
            line_pos = 0;
        } else if (c != '\r' && line_pos < (UART_BUFFER_SIZE - 1)) {
            // Add character to line buffer
            line_buffer[line_pos++] = c;
        }
        
        // Check for more data
        switch (uart_id) {
            case 0: available = uart1_available(); break;
            case 1: available = uart2_available(); break;
            case 2: available = uart3_available(); break;
        }
    }
}

uint8_t victron_parse_line(victron_device_t* device, const char* line) {
    // Find tab separator
    char* tab_pos = strchr(line, '\t');
    if (!tab_pos) {
        return 0;  // Invalid format
    }
    
    // Extract label and value
    *tab_pos = '\0';  // Null-terminate label
    const char* label = line;
    const char* value = tab_pos + 1;
    
    // Find matching keyword
    char keyword_buffer[16];
    for (uint8_t i = 0; i < device->num_keywords; i++) {
        // Read keyword from PROGMEM
        const char* keyword_ptr = (const char*)pgm_read_word(&device->keywords[i]);
        strcpy_P(keyword_buffer, keyword_ptr);
        
        if (strcmp(label, keyword_buffer) == 0) {
            // Found match - store value
            strncpy(device->values[i], value, 15);
            device->values[i][15] = '\0';  // Ensure null termination
            
            // Check if this is checksum (end of block)
            if (strcmp_P(label, PSTR("Checksum")) == 0) {
                // TODO: Verify checksum if needed
                return 1;  // Block complete
            }
            break;
        }
    }
    
    return 0;  // Not end of block
}