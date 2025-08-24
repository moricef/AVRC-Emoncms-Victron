#ifndef UART_H
#define UART_H

#include <avr/io.h>
#include <avr/pgmspace.h>
#include <stdint.h>

// UART configuration
#define UART_BUFFER_SIZE 64

// Function prototypes
void uart_init(void);
void uart_putc(char c);
void uart_puts(const char* s);
void uart_puts_P(const char* s);
void uart_print_int(int16_t value);
void uart_print_hex(uint8_t value);

// Multi-UART support for Victron devices
uint8_t uart1_available(void);
uint8_t uart1_read(void);
uint8_t uart2_available(void);
uint8_t uart2_read(void);
uint8_t uart3_available(void);
uint8_t uart3_read(void);

// Interrupt-driven receive buffers
extern volatile uint8_t uart1_rx_head, uart1_rx_tail;
extern volatile uint8_t uart2_rx_head, uart2_rx_tail;
extern volatile uint8_t uart3_rx_head, uart3_rx_tail;

extern volatile char uart1_rx_buffer[UART_BUFFER_SIZE];
extern volatile char uart2_rx_buffer[UART_BUFFER_SIZE];
extern volatile char uart3_rx_buffer[UART_BUFFER_SIZE];

#endif