/* gsm.h - SIM800C AT commands */
#ifndef GSM_H
#define GSM_H

#include "config.h"
#include "delay.h"
#include "uart.h"
#include "otp.h"

void gsm_init(void)
{
    uart1_string("AT\r\n");
    delay_ms(1000);
    uart1_string("ATE0\r\n");          /* echo off */
    delay_ms(1000);
    uart1_string("AT+CMGF=1\r\n");     /* text mode */
    delay_ms(1000);
}

void gsm_send_otp(void)
{
    uart1_string("AT+CMGS=\"");
    uart1_string(PHONE_NUMBER);
    uart1_string("\"\r\n");
    delay_ms(2000);                    /* wait for '>' */
    uart1_string("Your OTP is ");
    uart1_string(otp);
    uart1_tx(0x1A);                    /* Ctrl+Z = send */
    delay_ms(5000);                    /* wait for network */
}

#endif
