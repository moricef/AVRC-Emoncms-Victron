#include "mq8.h"
#include "config.h"
#include <avr/io.h>
#include <util/delay.h>
#include <math.h>

float mq8_ro = 10.0f;  // Default Ro value

void mq8_init(void) {
    // Initialize ADC
    ADMUX = (1 << REFS0);  // AVCC reference
    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0);  // Enable ADC, prescaler 128
    
    // Calibrate sensor (should be in clean air)
    mq8_calibrate();
}

void mq8_calibrate(void) {
    float total = 0;
    
    for (uint8_t i = 0; i < CALIBRATION_SAMPLES; i++) {
        total += mq8_resistance_calculation(mq8_read_raw());
        _delay_ms(CALIBRATION_INTERVAL);
    }
    
    float average = total / CALIBRATION_SAMPLES;
    mq8_ro = average / RO_CLEAN_AIR_FACTOR;
}

uint16_t mq8_read_ppm(void) {
    float total = 0;
    
    // Take multiple samples
    for (uint8_t i = 0; i < READ_SAMPLES; i++) {
        total += mq8_resistance_calculation(mq8_read_raw());
        _delay_ms(READ_INTERVAL);
    }
    
    float rs = total / READ_SAMPLES;
    float ratio = rs / mq8_ro;
    
    // Calculate ppm using curve equation
    // ppm = 10^(((log(ratio) - y) / slope) + x)
    float log_ratio = log10(ratio);
    float log_ppm = ((log_ratio - H2_CURVE_Y) / H2_CURVE_SLOPE) + H2_CURVE_X;
    float ppm = pow(10, log_ppm);
    
    return (uint16_t)ppm;
}

uint16_t mq8_read_raw(void) {
    // Select MQ8 pin (A3)
    ADMUX = (1 << REFS0) | MQ8_PIN;
    
    // Start conversion
    ADCSRA |= (1 << ADSC);
    
    // Wait for completion
    while (ADCSRA & (1 << ADSC));
    
    return ADC;
}

float mq8_resistance_calculation(uint16_t raw_adc) {
    // Rs = RL * (1023 - ADC) / ADC
    return (RL_VALUE * (1023.0f - raw_adc)) / raw_adc;
}