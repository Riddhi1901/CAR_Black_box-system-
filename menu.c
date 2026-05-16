/*
 * File        : menu.c
 * Project     : Car Black Box System
 * Author      : Riddhi Shitole
 * Description : Implements menu navigation and
 *               user menu operations.
 
 */


#include <xc.h>
#include "clcd.h"
#include "digital_keypad.h"
#include "menu.h"

#define MAX_MENU 5

unsigned char menu(unsigned char key)
{
    static unsigned char ind = 0;

    char *menu[] = {
        "View log      ",
        "Clear log     ",
        "Download log  ",
        "Set time      ",
        "Change password "
    };

    /* Navigation */
    if(key == SW5)   // DOWN
    {
        if(ind < MAX_MENU - 1)
            ind++;
    }
    else if(key == SW4) // UP
    {
        if(ind > 0)
            ind--;
    }

    /* Display logic */
    if(ind == MAX_MENU - 1)   // LAST ITEM CASE
    {
        clcd_print(menu[ind - 1], LINE1(1));   // previous
        clcd_print(menu[ind], LINE2(1));       // last

        clcd_putch(' ', LINE1(0));
        clcd_putch('*', LINE2(0));             // star on last
    }
    else
    {
        clcd_print(menu[ind], LINE1(1));
        clcd_print(menu[ind + 1], LINE2(1));

        clcd_putch('*', LINE1(0));
        clcd_putch(' ', LINE2(0));
    }

    /* Selection */
    if(key == SW6)
        return ind + 1;

    return 0;
}