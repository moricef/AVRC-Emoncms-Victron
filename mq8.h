#ifndef MQ8_H
#define MQ8_H

#include <stdint.h>

// MQ-8 sensor configuration
#define RL_VALUE 10.0f          // Load resistance in kOhm
#define RO_CLEAN_AIR_FACTOR 9.21f

// Calibration parameters
#define CALIBRATION_SAMPLES 50
#define CALIBRATION_INTERVAL 500
#define READ_SAMPLES 5
#define READ_INTERVAL 50

// H2 curve parameters: {x, y, slope}
// From datasheet: point1(lg200, lg8.5), point2(lg10000, lg0.03) 
#define H2_CURVE_X 2.3f
#define H2_CURVE_Y 0.93f
#define H2_CURVE_SLOPE -1.44f

// Function prototypes
void mq8_init(void);
void mq8_calibrate(void);
uint16_t mq8_read_ppm(void);
uint16_t mq8_read_raw(void);
float mq8_resistance_calculation(uint16_t raw_adc);

// Global calibration value
extern float mq8_ro;

#endif