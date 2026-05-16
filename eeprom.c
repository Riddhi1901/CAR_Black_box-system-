/*
 * File        : eeprom.c
 * Project     : Car Black Box System
 * Author      : Riddhi Shitole
 * Description : External EEPROM read/write
 *               operations for log storage.
 */

#include <xc.h>
#include "i2c.h"
#define _XTAL_FREQ 20000000

#define EEPROM_WRITE 0xA0
#define EEPROM_READ  0xA1

void write_external_eeprom(unsigned char addr, unsigned char data)
{
    i2c_start();
    i2c_write(EEPROM_WRITE);
    i2c_write(addr);
    i2c_write(data);
    i2c_stop();

    __delay_ms(5);
}

unsigned char read_external_eeprom(unsigned char addr)
{
    unsigned char data;

    i2c_start();
    i2c_write(EEPROM_WRITE);
    i2c_write(addr);

    i2c_rep_start();
    i2c_write(EEPROM_READ);

    data = i2c_read(0);
    i2c_stop();

    return data;
}
