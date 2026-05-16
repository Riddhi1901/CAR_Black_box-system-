/*
 * File        : log.c
 * Project     : Car Black Box System
 * Author      : Riddhi Shitole
 * Description : Handles event logging, viewing,
 *               clearing,UART log download,set time and change passwords .
 */


#include <xc.h>
#include "eeprom.h"
#include "clcd.h"
#include "digital_keypad.h"
#include "log.h"
#include "uart.h"
#include "ds1307.h"

#define _XTAL_FREQ 20000000

/* Each log = 10 bytes */
#define LOG_SIZE 10
#define MAX_LOGS 25   // 250 / 10

void view_log(unsigned char key)
{
    static unsigned char log_index = 0;
    unsigned char addr = log_index * LOG_SIZE;

    char line1[17] = "LOG DATA    ";
    char display[17];

    unsigned char data[10];

    /* Read one log (10 bytes) */
    for(int i = 0; i < LOG_SIZE; i++)
    {
        data[i] = read_external_eeprom(addr + i);
    }

    /* If EEPROM empty (0xFF), show no logs */
    if(data[0] == 0xFF)
    {
        clcd_print(" No Logs Found  ", LINE1(0));
        clcd_print("                ", LINE2(0));
        return;
    }
   
    
     if(data[8] < '0' || data[8] > '9')
     data[8] = '0';

     if(data[9] < '0' || data[9] > '9')
     data[9] = '0';
    
    /* Format: HH:MM:SS EV SP */
    display[0] = log_index + '0';
    display[1] = ' ';

    display[2] = data[0];
    display[3] = data[1];

    display[4] = data[2];
    display[5] = data[3];

    display[6] = data[4];
    display[7] = data[5];

    display[8] = ' ';

    display[9] = data[6];
    display[10] = data[7];

    display[11] = ' ';

    display[12] = data[8];
    display[13] = data[9];

    display[14] = '\0';

    clcd_print("# TIME EV SP ", LINE1(0));
    clcd_print(display, LINE2(0));

    /* Navigation */
    if(key == SW5)   // Next
    {
        if(log_index < (MAX_LOGS - 1))
            log_index++;
    }
    else if(key == SW4) // Previous
    {
        if(log_index > 0)
            log_index--;
    }
}

void clear_log(void)
{
    for(int i = 0; i < 255; i++)
    {
        write_external_eeprom(i, 0xFF);
    }

    clcd_clear();
    clcd_print("Logs Cleared", LINE1(0));
    clcd_print("Successfully", LINE2(0));

    __delay_ms(2000);
}
extern unsigned char log_count;

void download_log(void)
{
    unsigned char addr;
    unsigned char data[10];
    unsigned char i, j;

    puts("\r\n# TIME   EV SP\r\n");

    for(i = 0; i < MAX_LOGS; i++)
    {
        addr = i * LOG_SIZE;

        /* Read one log */
        for(j = 0; j < LOG_SIZE; j++)
        {
            data[j] = read_external_eeprom(addr + j);
        }

        /* Stop if EEPROM empty */
        if(data[0] == 0xFF)
        {
            break;
        }

        /* Log Number */
        if((i + 1) >= 10)
        {
            putchar(((i + 1) / 10) + '0');
        }

        putchar(((i + 1) % 10) + '0');
        putchar(' ');

        /* TIME */
        putchar(data[0]);
        putchar(data[1]);

        putchar(':');

        putchar(data[2]);
        putchar(data[3]);

        putchar(':');

        putchar(data[4]);
        putchar(data[5]);

        putchar(' ');

        /* EVENT */
        putchar(data[6]);
        putchar(data[7]);

        putchar(' ');

        /* SPEED */
        putchar(data[8]);
        putchar(data[9]);

        puts("\r\n");
    }

    clcd_clear();
    clcd_print("Downloading..", LINE1(0));
    clcd_print("Check TeraTerm", LINE2(0));

    __delay_ms(2000);
}
static unsigned char hour;
static unsigned char min;
static unsigned char sec;

static unsigned char field = 0;

void set_time(unsigned char key)
{
    static unsigned char flag = 0;

    if(flag == 0)
    {
        hour = read_ds1307(HOUR_ADDR);
        min = read_ds1307(MIN_ADDR);
        sec = read_ds1307(SEC_ADDR);

        hour = ((hour >> 4) * 10) + (hour & 0x0F);
        min = ((min >> 4) * 10) + (min & 0x0F);
        sec = ((sec >> 4) * 10) + (sec & 0x0F);

        flag = 1;
    }

    clcd_print("HH:MM:SS", LINE1(0));

    clcd_putch((hour / 10) + '0', LINE2(0));
    clcd_putch((hour % 10) + '0', LINE2(1));

    clcd_putch(':', LINE2(2));

    clcd_putch((min / 10) + '0', LINE2(3));
    clcd_putch((min % 10) + '0', LINE2(4));

    clcd_putch(':', LINE2(5));

    clcd_putch((sec / 10) + '0', LINE2(6));
    clcd_putch((sec % 10) + '0', LINE2(7));

    /* NEXT FIELD */
    if(key == SW5)
    {
        field++;

        if(field > 2)
        {
            field = 0;
        }
    }

    /* INCREMENT */
    if(key == SW4)
    {
        if(field == 0)
        {
            hour++;

            if(hour >= 24)
            {
                hour = 0;
            }
        }
        else if(field == 1)
        {
            min++;

            if(min >= 60)
            {
                min = 0;
            }
        }
        else if(field == 2)
        {
            sec++;

            if(sec >= 60)
            {
                sec = 0;
            }
        }
    }

    /* SAVE */
    if(key == SW6)
    {
        write_ds1307(HOUR_ADDR,
                (((hour / 10) << 4) | (hour % 10)));

        write_ds1307(MIN_ADDR,
                (((min / 10) << 4) | (min % 10)));

        write_ds1307(SEC_ADDR,
                (((sec / 10) << 4) | (sec % 10)));

        clcd_clear();

        clcd_print("Time Updated", LINE1(0));

        __delay_ms(2000);

        flag = 0;
    }
}
extern char pass[5];

char new_pass[5];
char confirm_pass[5];

void change_password(unsigned char key)
{
    static unsigned char i = 0;
    static unsigned char stage = 0;

    if(stage == 0)
    {
        clcd_print("Enter New Pass", LINE1(0));

        if(key == SW4)
        {
            new_pass[i++] = '1';
            clcd_putch('*', LINE2(i));
        }
        else if(key == SW5)
        {
            new_pass[i++] = '0';
            clcd_putch('*', LINE2(i));
        }

        if(i == 4)
        {
            new_pass[4] = '\0';

            i = 0;
            stage = 1;

            clcd_clear();
        }
    }

    else if(stage == 1)
    {
        clcd_print("Confirm Pass ", LINE1(0));

        if(key == SW4)
        {
            confirm_pass[i++] = '1';
            clcd_putch('*', LINE2(i));
        }
        else if(key == SW5)
        {
            confirm_pass[i++] = '0';
            clcd_putch('*', LINE2(i));
        }

        if(i == 4)
        {
            confirm_pass[4] = '\0';

            unsigned char flag = 1;

            for(int j = 0; j < 4; j++)
            {
                if(new_pass[j] != confirm_pass[j])
                {
                    flag = 0;
                }
            }

            clcd_clear();

            if(flag)
            {
                for(int j = 0; j < 5; j++)
                {
                    pass[j] = new_pass[j];
                }

                clcd_print("Password", LINE1(0));
                clcd_print("Changed", LINE2(0));
            }
            else
            {
                clcd_print("Wrong Confirm", LINE1(0));
            }

            __delay_ms(2000);

            i = 0;
            stage = 0;
        }
    }
}