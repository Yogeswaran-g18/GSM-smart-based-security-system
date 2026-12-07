/* config.h - pin settings and constants
   Board : Vector LPC2129 CAN node, crystal 12 MHz
   GSM   : SIM800C on UART1 (P0.8 TxD1, P0.9 RxD1), 9600 baud
   Term  : UART0 (P0.0 TxD0, P0.1 RxD0), 9600 baud
*/
#ifndef CONFIG_H
#define CONFIG_H

#include <LPC21xx.h>

/* ---------- PIN SETTINGS (change here if your wiring is different) ---------- */
#define LCD_DATA_SHIFT 16            /* LCD D0-D7 on P0.16 - P0.23 */
#define LCD_DATA       (0xFF << LCD_DATA_SHIFT)
#define LCD_RS         (1 << 25)     /* P0.25 */
#define LCD_EN         (1 << 27)     /* P0.27 */

#define SWITCH_PIN     (1 << 4)      /* P0.4  switch (press = 0) */
#define MOTOR_IN1      (1 << 5)      /* P0.5  motor driver IN1 */
#define MOTOR_IN2      (1 << 6)      /* P0.6  motor driver IN2 */
#define RED_LED        (1 << 10)     /* P0.10 door closed */
#define GREEN_LED      (1 << 11)     /* P0.11 door open */
#define BUZZER         (1 << 12)     /* P0.12 wrong otp */

#define PHONE_NUMBER   "+91XXXXXXXXXX"   /* put your mobile number here */

#endif
