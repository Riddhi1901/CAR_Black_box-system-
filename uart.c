/*
 * File        : uart.c
 * Project     : Car Black Box System
 * Author      : Riddhi Shitole
 * Description : UART initialization and serial
 *               communication functions.
 */


#include <xc.h>
#include "uart.h"

void init_uart(unsigned long baud)
{
    BRGH = 1;
    SYNC = 0;
    SPEN = 1;
    CREN = 1;
    TXEN = 1;

    SPBRG = (FOSC / (16 * baud)) - 1;
}

unsigned char getchar(void)
{
    while(RCIF == 0);

    RCIF = 0;

    return RCREG;
}

void putchar(unsigned char data)
{
    TXREG = data;

    while(TXIF == 0);

    TXIF = 0;
}

void puts(const char *s)
{
    while(*s)
    {
        putchar(*s++);
    }
}
