/* GSM BASED SMART SECURITY SYSTEM USING LPC2129
   main.c - startup and main loop
*/

#include <LPC21xx.h>
#include "config.h"
#include "delay.h"
#include "lcd.h"
#include "uart.h"
#include "gsm.h"
#include "otp.h"
#include "door.h"

int main(void)
{
    char entered[5];
    int i, ok;

    /* PCLK = 15 MHz (CCLK 60MHz from PLL, VPBDIV default /4) - no VPBDIV change */
    PINSEL0 = 0x00050005;              /* P0.0 TxD0, P0.1 RxD0, P0.8 TxD1, P0.9 RxD1 */
    IODIR0 |= MOTOR_IN1 | MOTOR_IN2 | RED_LED | GREEN_LED | BUZZER;
    IOCLR0 = MOTOR_IN1 | MOTOR_IN2 | GREEN_LED | BUZZER;
    IOSET0 = RED_LED;                  /* door closed at start */

    lcd_init();
    uart0_init();
    uart1_init();

    lcd_line1("SECURITY SYSTEM");
    lcd_line2("GSM STARTING...");
    gsm_init();

    while (1)
    {
        lcd_line1("DOOR CLOSED");
        lcd_line2("PRESS SWITCH");

        /* wait for switch press */
        while (IOPIN0 & SWITCH_PIN)
            seed++;                    /* keeps changing till switch pressed */
        delay_ms(50);                  /* debounce */
        while (!(IOPIN0 & SWITCH_PIN));

        generate_otp();

        lcd_line1("SENDING OTP...");
        gsm_send_otp();

        lcd_line1("OTP SENT");
        lcd_line2("****");

        /* enter otp in terminal */
        uart0_string("\r\nEnter OTP: ");
        for (i = 0; i < 4; i++)
        {
            entered[i] = uart0_rx();
            uart0_tx('*');
        }
        entered[4] = '\0';
        uart0_string("\r\n");

        /* compare */
        ok = 1;
        for (i = 0; i < 4; i++)
        {
            if (entered[i] != otp[i])
                ok = 0;
        }

        if (ok)
        {
            uart0_string("OTP Correct - Door Opening\r\n");
            lcd_line1("OTP CORRECT");
            lcd_line2("DOOR OPEN");
            door_open();
            delay_ms(5000);            /* door stays open */
            lcd_line1("DOOR CLOSING");
            door_close();
        }
        else
        {
            uart0_string("Wrong OTP\r\n");
            lcd_line1("WRONG OTP");
            IOSET0 = BUZZER;
            delay_ms(2000);
            IOCLR0 = BUZZER;
        }
    }
}
