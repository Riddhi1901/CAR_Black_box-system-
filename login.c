/*
 * File        : login.c
 * Project     : Car Black Box System
 * Author      : Riddhi Shitole
 * Description : Implements password login and
 *               authentication functionality.
 */


#include <xc.h>
#include "clcd.h"
#include "digital_keypad.h"
#include "login.h"

#define _XTAL_FREQ 20000000
#define BLOCKING_TIME 60

char pass[5] = "1001";
char user_pass[5] = {0};

unsigned int i = 0, delay = 0;
unsigned char flag = 0, count_block = 0;
unsigned char attempts = 3;

int my_strcmp(char *s1, char *s2)
{
    while(*s1 && *s2)
    {
        if(*s1 != *s2)
            return (*s1 - *s2);
        s1++; s2++;
    }
    return (*s1 - *s2);
}

unsigned char login(unsigned char key)
{
    if(i < 4 && flag == 0)
    {
        clcd_print(" Enter Password", LINE1(0));

        delay++;
        if(i == 0)
            clcd_print("                ", LINE2(0));

        if(delay < 10)
            clcd_putch('_', LINE2(i + 3));
        else if(delay < 20)
            clcd_putch(' ', LINE2(i + 3));
        else
            delay = 0;

        if(key == SW4)
        {
            user_pass[i++] = '1';
            clcd_putch('*', LINE2(i + 2));
        }
        else if(key == SW5)
        {
            user_pass[i++] = '0';
            clcd_putch('*', LINE2(i + 2));
        }
    }
    else if(i == 4 && flag == 0)
    {
        user_pass[4] = '\0';

        if(my_strcmp(user_pass, pass) == 0)
        {
            flag = 1;
            i = 0;
        }
        else
        {
            attempts--;
            clcd_clear();
            clcd_print("Wrong Password", LINE1(0));
            clcd_print("Attempts:", LINE2(0));
            clcd_putch(attempts + '0', LINE2(10));

            __delay_ms(2000);
            i = 0;

            if(attempts == 0)
                flag = 2;
        }
    }

    if(flag == 1)
    {
        clcd_print("Correct Password", LINE1(0));
        clcd_print("Access Granted   ", LINE2(0));
        __delay_ms(2000);
        return 1;
    }
    else if(flag == 2)
    {
        clcd_print("USER BLOCKED", LINE1(0));
        clcd_print("WAIT...", LINE2(0));
        __delay_ms(1000);
        return 2;
    }

    return 0;
}
