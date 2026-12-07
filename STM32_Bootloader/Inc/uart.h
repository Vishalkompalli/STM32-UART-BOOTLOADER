#ifndef UART_H
#define UART_H
#include <stdint.h>

void uart_init(void);
void uart_send_char(char c);
void uart_send_string(const char* s);
char uart_receive_char(void);
int uart_receive_char_timeout(uint32_t timeout);
void uart_send_byte(uint8_t byte);
#endif
