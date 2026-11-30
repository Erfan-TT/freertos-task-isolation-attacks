#include "uart.h"

void UART_init( void )
{
    UART0_BAUDDIV = 16;
    UART0_CTRL = 0x3;   /* bit0 = TX enable, bit1 = RX enable */
}

/* Blocking read of one byte from UART. STATE bit 1 = "RX buffer full". */
char UART_getc( void )
{
    while ( ( UART0_STATE & 0x2 ) == 0 )
    {
        /* spin until a byte arrives */
    }
    return ( char ) UART0_DATA;
}

void UART_printf(const char *s) {
    while(*s != '\0') {
        UART0_DATA = (unsigned int)(*s);
        s++;
    }
}

/* Print "0x" followed by 8 hexadecimal digits (a 32-bit word). */
void UART_print_hex(uint32_t value) {
    static const char hex[] = "0123456789ABCDEF";
    int i;

    UART0_DATA = (unsigned int)'0';
    UART0_DATA = (unsigned int)'x';

    /* Walk from the most significant nibble to the least significant. */
    for (i = 28; i >= 0; i -= 4) {
        UART0_DATA = (unsigned int)hex[(value >> i) & 0xF];
    }
}

/* Print an unsigned decimal number. */
void UART_print_dec(uint32_t value) {
    char buf[11];          /* enough for 2^32-1 = 4294967295 (10 digits) + NUL */
    int pos = 10;

    buf[pos] = '\0';

    if (value == 0) {
        UART0_DATA = (unsigned int)'0';
        return;
    }

    while (value > 0 && pos > 0) {
        buf[--pos] = (char)('0' + (value % 10));
        value /= 10;
    }

    UART_printf(&buf[pos]);
}
