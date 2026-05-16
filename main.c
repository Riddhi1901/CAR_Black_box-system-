/*
 * File         : main.c
 * Name         : Riddhi Balaji Shitole
 * ECEP ID      : 25034F_036 
 * Project name : CAR BLACK BOX 
 * Date         : 07/05/2026 
 * Description  :  
 *                A Car Black Box system that records vehicle events, speed, and time using RTC and stores logs in EEPROM.
 *                Supports log viewing, downloading through UART,password protection, and menu-driven operation.
 */

#include <xc.h>
#include "clcd.h"
#include "adc.h"
#include "ds1307.h"
#include "i2c.h"
#include "digital_keypad.h"
#include "Dash_board.h"
#include "login.h"
#include "menu.h"
#include "log.h"
#include "uart.h"

#pragma config WDTE = OFF

#define _XTAL_FREQ 20000000

/* MODES */
#define DASHBOARD_MODE      0
#define LOGIN_MODE          1
#define MENU_MODE           2
#define VIEW_LOG_MODE       3
#define DOWNLOAD_LOG_MODE   4
#define SET_TIME_MODE       5
#define CHANGE_PASS_MODE    6

void init_config(void)
{
    init_clcd();
    init_adc();
    init_i2c(100000);
    init_ds1307();
    init_digital_keypad();
    init_uart(9600);
}

void main(void)
{
    unsigned char key;
    unsigned char mode = DASHBOARD_MODE;

    init_config();

    while(1)
    {
        key = read_digital_keypad(EDGE);

        /* ---------------- DASHBOARD ---------------- */
        if(mode == DASHBOARD_MODE)
        {
            dashboard(key);

            if(key == SW4)
            {
                clcd_clear();
                mode = LOGIN_MODE;
            }
        }

        /* ---------------- LOGIN ---------------- */
        else if(mode == LOGIN_MODE)
        {
            if(login(key) == 1)
            {
                clcd_clear();
                mode = MENU_MODE;
            }
        }

        /* ---------------- MENU ---------------- */
        else if(mode == MENU_MODE)
        {
            unsigned char option;

            option = menu(key);

            if(option == 1)
            {
                clcd_clear();
                mode = VIEW_LOG_MODE;
            }
            else if(option == 2)
            {
                clear_log();
            }
            else if(option == 3)
            {
                clcd_clear();
                mode = DOWNLOAD_LOG_MODE;
            }
            else if(option == 4)
            {
                clcd_clear();
                mode = SET_TIME_MODE;
            }
            else if(option == 5)
            {
                clcd_clear();
                mode = CHANGE_PASS_MODE;
            }
        }

        /* ---------------- VIEW LOG ---------------- */
        else if(mode == VIEW_LOG_MODE)
        {
            view_log(key);

            if(key == SW6)
            {
                clcd_clear();
                mode = MENU_MODE;
            }
        }

        /* ---------------- DOWNLOAD LOG ---------------- */
        else if(mode == DOWNLOAD_LOG_MODE)
        {
            download_log();

            clcd_clear();
            mode = MENU_MODE;
        }

        /* ---------------- SET TIME ---------------- */
        else if(mode == SET_TIME_MODE)
        {
           set_time(key);

           if(key == SW6)
           {
              clcd_clear();
              mode = MENU_MODE;
           }
        } 

        /* ---------------- CHANGE PASSWORD -------------*/
        else if(mode == CHANGE_PASS_MODE)
        {
          change_password(key);

           if(key == SW6)
           {
        clcd_clear();
        mode = MENU_MODE;
           }
        }
    }
}