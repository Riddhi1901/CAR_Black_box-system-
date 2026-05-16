/*
 * File        : Dash_board.c
 * Project     : Car Black Box System
 * Author      : Riddhi Shitole
 * Description : Displays dashboard information such as
 *               time, event, and speed.
 */


#include <xc.h>
#include "clcd.h"
#include "adc.h"
#include "ds1307.h"
#include "digital_keypad.h"
#include "Dash_board.h"
#include "eeprom.h"

#define _XTAL_FREQ 20000000

#define LOG_SIZE 10
#define MAX_LOGS 25

unsigned char clock_reg[3];
unsigned char log_count = 0;
unsigned char log_index = 0;

char *event[] = {"ON","GN","G1","G2","G3","G4","G5","GR","C"};
int pos = 0;

/* ---------- GET TIME ---------- */
void get_time(unsigned char *clock_reg)
{
    clock_reg[0] = read_ds1307(HOUR_ADDR);
    clock_reg[1] = read_ds1307(MIN_ADDR);
    clock_reg[2] = read_ds1307(SEC_ADDR);
}

/* ---------- DISPLAY TIME ---------- */
void display_time(unsigned char *clock_reg)
{
    char time[9];

    time[0] = ((clock_reg[0] >> 4) & 0x03) + '0';
    time[1] = (clock_reg[0] & 0x0F) + '0';
    time[2] = ':';

    time[3] = ((clock_reg[1] >> 4) & 0x07) + '0';
    time[4] = (clock_reg[1] & 0x0F) + '0';
    time[5] = ':';

    time[6] = ((clock_reg[2] >> 4) & 0x07) + '0';
    time[7] = (clock_reg[2] & 0x0F) + '0';
    time[8] = '\0';

    clcd_print(time, LINE2(0));
}

/* ---------- STORE EVENT ---------- */

void store_event(unsigned char *clock_reg, char *event, unsigned char speed)
{
    unsigned char addr = log_index * 10;

    char time[6];

    time[0] = ((clock_reg[0] >> 4) & 0x03) + '0';
    time[1] = (clock_reg[0] & 0x0F) + '0';
    time[2] = ((clock_reg[1] >> 4) & 0x07) + '0';
    time[3] = (clock_reg[1] & 0x0F) + '0';
    time[4] = ((clock_reg[2] >> 4) & 0x07) + '0';
    time[5] = (clock_reg[2] & 0x0F) + '0';

    for(int i = 0; i < 6; i++)
        write_external_eeprom(addr++, time[i]);

    
    if(event[0] == 'C')   // crash case
    {
        write_external_eeprom(addr++, 'C');
       
    }
    else
    {
        write_external_eeprom(addr++, event[0]);
        write_external_eeprom(addr++, event[1]);
    }

    
    if(speed > 99)
        speed = 99;

    write_external_eeprom(addr++, (speed / 10) + '0');
    write_external_eeprom(addr++, (speed % 10) + '0');

    log_index = (log_index + 1) % MAX_LOGS;

    if(log_count < MAX_LOGS)
        log_count++;
}

/* ---------- DASHBOARD ---------- */
void dashboard(unsigned char key)
{
    unsigned short adc_val;
    unsigned char sp;

    get_time(clock_reg);

    adc_val = read_adc();
    sp = adc_val / 10.23;

    clcd_print("TIME     E   SP", LINE1(0));

    /* -------- EVENT CONTROL -------- */
    if(key == SW1)
    {
        pos = 8;   // C
    }
    else if(key == SW2)
    {
        if(pos == 8)
            pos = 1;   // C ? GN
        else if(pos < 7)
            pos++;
    }
    else if(key == SW3)
    {
        if(pos == 8)
            pos = 1;   // C ? GN
        else if(pos > 1)
            pos--;
    }

    /* -------- TIME DISPLAY -------- */
    display_time(clock_reg);

    /* -------- EVENT DISPLAY  -------- */
    if(event[pos][1] == '\0')   // single char like "C"
    {
        clcd_putch(event[pos][0], LINE2(9));
        clcd_putch(' ', LINE2(10));   // clear next char
    }
    else
    {
        clcd_putch(event[pos][0], LINE2(9));
        clcd_putch(event[pos][1], LINE2(10));
    }

    /* -------- SPEED DISPLAY -------- */
    if(sp > 99)
        sp = 99;

    clcd_putch((sp / 10) + '0', LINE2(13));
    clcd_putch((sp % 10) + '0', LINE2(14));

    /* -------- STORE EVENT -------- */
    if(key == SW1 || key == SW2 || key == SW3)
    {
        store_event(clock_reg, event[pos], sp);
    }
}