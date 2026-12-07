/* door.h - door motor and LEDs */
#ifndef DOOR_H
#define DOOR_H

#include <LPC21xx.h>
#include "config.h"
#include "delay.h"

void door_open(void)
{
    IOCLR0 = RED_LED;
    IOSET0 = GREEN_LED;
    IOSET0 = MOTOR_IN1;                /* forward */
    IOCLR0 = MOTOR_IN2;
    delay_ms(2000);
    IOCLR0 = MOTOR_IN1;                /* stop */
    IOCLR0 = MOTOR_IN2;
}

void door_close(void)
{
    IOCLR0 = MOTOR_IN1;                /* reverse */
    IOSET0 = MOTOR_IN2;
    delay_ms(2000);
    IOCLR0 = MOTOR_IN1;                /* stop */
    IOCLR0 = MOTOR_IN2;
    IOCLR0 = GREEN_LED;
    IOSET0 = RED_LED;
}

#endif
