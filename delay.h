/* delay.h - millisecond delay using Timer0 (PCLK = 15 MHz) */
#ifndef DELAY_H
#define DELAY_H

#include <LPC21xx.h>

void delay_ms(unsigned int ms)
{
    T0PR  = 15000 - 1;                 /* 1 ms tick */
    T0TCR = 0x01;                      /* start timer */
    while (T0TC < ms);                 /* wait till ms is over */
    T0TCR = 0x03;                      /* reset timer */
    T0TCR = 0x00;                      /* timer stop / disable */
}

#endif
