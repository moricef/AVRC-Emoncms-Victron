#include "uart.h"
#include "config.h"
#include <avr/interrupt.h>
#include <avr/pgmspace.h>
#include <stdio.h>

// Receive buffers for all UARTs
volatile char uart1_rx_buffer[UART_BUFFER_SIZE];
volatile char uart2_rx_buffer[UART_BUFFER_SIZE];
volatile char uart3_rx_buffer[UART_BUFFER_SIZE];

volatile uint8_t uart1_rx_head = 0, uart1_rx_tail = 0;
volatile uint8_t uart2_rx_head = 0, uart2_rx_tail = 0;
volatile uint8_t uart3_rx_head = 0, uart3_rx_tail = 0;

void uart_init(void) {
    // Calculate baud rate register value
    uint16_t ubrr = F_CPU / 16 / BAUD - 1;
    
    // UART0 (Serial) - for debugging
    UBRR0H = (uint8_t)(ubrr >> 8);
    UBRR0L = (uint8_t)ubrr;
    UCSR0B = (1 << RXEN0) | (1 << TXEN0);
    UCSR0C = (1 << UCSZ01) | (1 << UCSZ00);  // 8N1
    
    // UART1 (Serial1) - MPPT 150/35
    UBRR1H = (uint8_t)(ubrr >> 8);
    UBRR1L = (uint8_t)ubrr;
    UCSR1B = (1 << RXEN1) | (1 << TXEN1) | (1 << RXCIE1);  // Enable RX interrupt
    UCSR1C = (1 << UCSZ11) | (1 << UCSZ10);  // 8N1
    
    // UART2 (Serial2) - Phoenix Inverter
    UBRR2H = (uint8_t)(ubrr >> 8);
    UBRR2L = (uint8_t)ubrr;
    UCSR2B = (1 << RXEN2) | (1 << TXEN2) | (1 << RXCIE2);  // Enable RX interrupt
    UCSR2C = (1 << UCSZ21) | (1 << UCSZ20);  // 8N1
    
    // UART3 (Serial3) - BMV700
    UBRR3H = (uint8_t)(ubrr >> 8);
    UBRR3L = (uint8_t)ubrr;
    UCSR3B = (1 << RXEN3) | (1 << TXEN3) | (1 << RXCIE3);  // Enable RX interrupt
    UCSR3C = (1 << UCSZ31) | (1 << UCSZ30);  // 8N1
}

// UART0 transmit functions (for debugging)
void uart_putc(char c) {
    while (!(UCSR0A & (1 << UDRE0)));  // Wait for empty transmit buffer
    UDR0 = c;
}

void uart_puts(const char* s) {
    while (*s) {
        uart_putc(*s++);
    }
}

void uart_puts_P(const char* s) {
    char c;
    while ((c = pgm_read_byte(s++))) {
        uart_putc(c);
    }
}

void uart_print_int(int16_t value) {
    char buffer[8];
    sprintf(buffer, "%d", value);
    uart_puts(buffer);
}

void uart_print_hex(uint8_t value) {
    char buffer[4];
    sprintf(buffer, "%02X", value);
    uart_puts(buffer);
}

// UART1 interrupt and functions (MPPT)
ISR(USART1_RX_vect) {
    char c = UDR1;
    uint8_t next_head = (uart1_rx_head + 1) % UART_BUFFER_SIZE;
    
    if (next_head != uart1_rx_tail) {  // Buffer not full
        uart1_rx_buffer[uart1_rx_head] = c;
        uart1_rx_head = next_head;
    }
}

uint8_t uart1_available(void) {
    return (uart1_rx_head != uart1_rx_tail);
}

uint8_t uart1_read(void) {
    if (uart1_rx_head == uart1_rx_tail) {
        return 0;  // Buffer empty
    }
    
    char c = uart1_rx_buffer[uart1_rx_tail];
    uart1_rx_tail = (uart1_rx_tail + 1) % UART_BUFFER_SIZE;
    return c;
}

// UART2 interrupt and functions (Inverter)
ISR(USART2_RX_vect) {
    char c = UDR2;
    uint8_t next_head = (uart2_rx_head + 1) % UART_BUFFER_SIZE;
    
    if (next_head != uart2_rx_tail) {  // Buffer not full
        uart2_rx_buffer[uart2_rx_head] = c;
        uart2_rx_head = next_head;
    }
}

uint8_t uart2_available(void) {
    return (uart2_rx_head != uart2_rx_tail);
}

uint8_t uart2_read(void) {
    if (uart2_rx_head == uart2_rx_tail) {
        return 0;  // Buffer empty
    }
    
    char c = uart2_rx_buffer[uart2_rx_tail];
    uart2_rx_tail = (uart2_rx_tail + 1) % UART_BUFFER_SIZE;
    return c;
}

// UART3 interrupt and functions (BMV700)
ISR(USART3_RX_vect) {
    char c = UDR3;
    uint8_t next_head = (uart3_rx_head + 1) % UART_BUFFER_SIZE;
    
    if (next_head != uart3_rx_tail) {  // Buffer not full
        uart3_rx_buffer[uart3_rx_head] = c;
        uart3_rx_head = next_head;
    }
}

uint8_t uart3_available(void) {
    return (uart3_rx_head != uart3_rx_tail);
}

uint8_t uart3_read(void) {
    if (uart3_rx_head == uart3_rx_tail) {
        return 0;  // Buffer empty
    }
    
    char c = uart3_rx_buffer[uart3_rx_tail];
    uart3_rx_tail = (uart3_rx_tail + 1) % UART_BUFFER_SIZE;
    return c;
}