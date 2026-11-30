#ifndef __PRINTF__
#define __PRINTF__

#include "FreeRTOS.h"
#include <stdarg.h>
#include <stdint.h>
#include <limits.h>
#include <stddef.h>

#define UART0_ADDRESS                         ( 0x40004000UL )
#define UART0_DATA                            ( *( ( ( volatile uint32_t * ) ( UART0_ADDRESS + 0UL ) ) ) )
#define UART0_STATE                           ( *( ( ( volatile uint32_t * ) ( UART0_ADDRESS + 4UL ) ) ) )
#define UART0_CTRL                            ( *( ( ( volatile uint32_t * ) ( UART0_ADDRESS + 8UL ) ) ) )
#define UART0_BAUDDIV                         ( *( ( ( volatile uint32_t * ) ( UART0_ADDRESS + 16UL ) ) ) )

void UART_init(void);
void UART_putc(char c);
void UART_puts(const char *s);
void UART_print_num(int num, int base, int is_signed);
void UART_printf(const char *format, ...);

#endif
