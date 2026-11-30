#include "uart.h"

void UART_init( void )
{
    UART0_BAUDDIV = 16;
    UART0_CTRL = 1;
}

void UART_putc(char c){
    UART0_DATA = (unsigned int)c;
}

void UART_puts(const char *s) {
    while(*s != '\0') {
        UART0_DATA = (unsigned int)(*s);
        s++;
    }
}


void UART_print_num(int num, int base, int is_signed){
    
    char buf[32];
    int i = 0;
    unsigned int n;
// here we handle negative numbers
    if( is_signed && num < 0){
        UART_putc('-');
        n = (unsigned int) -num;
    }else{
        n = (unsigned int) num;
    }
    
    if( n == 0 ){
        UART_putc('0');
        return;
    }
 // here we calculate the digits of n in base 
    while (n > 0){
        int rem = n % base;
        buf[i++] =  (rem < 10) ? (rem + '0') : (rem - 10 + 'a');
        n = n / base;
    }
 // here we print the digits of n in base  
    while (i > 0){
        UART_putc(buf[i - 1]);
        i--;
    }     
}


void UART_printf(const char *format, ...){
    va_list args;
    va_start(args, format);

    while ( *format != '\0' ) {
        if ( *format == '%' ) {
            format++;

            switch ( *format ) {
                case 'c' : {
                    char c = (char) va_arg( args, int );
                    UART_putc(c);
                    break;
                }
                case 's' : {
                    const char *str = va_arg( args, const char * );
                    UART_puts(str ? str : "(null)");
                    break;
                }
                case 'd' :
                case 'i' : {
                    int num = va_arg( args, int );
                    UART_print_num( num, 10, 1 );
                    break;
                }
                case 'u' : {
                    unsigned int num = va_arg( args, unsigned int );
                    UART_print_num( num, 10, 0 );
                    break;
                }
                case 'x' : {
                    unsigned int num = va_arg(args, unsigned int);
                    UART_print_num( num, 16, 0 );
                    break;
                }
                case '%' : {
                    UART_putc('%');
                    break;
                }
                default : {
                    UART_putc('%');

                    if (*format != '\0') {
                        UART_putc(*format);
                    }
                    break;
                }
            }
        }else {
            UART_putc(*format);
        }
        if (format != '\0'){
            format++;
        }
    }

    va_end(args);
}