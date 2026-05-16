/* 
 * File:   eeprom.h
 */

#ifndef EEPROM_H
#define	EEPROM_H

void write_external_eeprom(unsigned char addr, unsigned char data);
unsigned char read_external_eeprom(unsigned char addr);

#endif	/* EEPROM_H */

