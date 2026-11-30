#ifndef __PRINTF__
#define __PRINTF__

#include "FreeRTOS.h"

#define UART0_ADDRESS                         ( 0x40004000UL )
#define UART0_DATA                            ( *( ( ( volatile uint32_t * ) ( UART0_ADDRESS + 0UL ) ) ) )
#define UART0_STATE                           ( *( ( ( volatile uint32_t * ) ( UART0_ADDRESS + 4UL ) ) ) )
#define UART0_CTRL                            ( *( ( ( volatile uint32_t * ) ( UART0_ADDRESS + 8UL ) ) ) )
#define UART0_BAUDDIV                         ( *( ( ( volatile uint32_t * ) ( UART0_ADDRESS + 16UL ) ) ) )

void UART_init(void);
void UART_printf(const char *s);

/* System State Leak helpers: the base UART_printf() only prints plain strings, so we add
 * small helpers to print numbers (needed to dump leaked TCB / stack addresses). */
void UART_print_hex(uint32_t value);   /* prints "0x" + 8 hex digits          */
void UART_print_dec(uint32_t value);   /* prints an unsigned decimal number   */

/* Phase 1 (overflow) needs to READ input. Blocking read of one byte. */
char UART_getc(void);

#endif
