/* uart.h - UART0 (terminal) and UART1 (GSM) at 9600 baud, PCLK = 15 MHz */
#ifndef UART_H
#define UART_H

#include <LPC21xx.h>

/* ---------- UART0 (terminal) ---------- */
void uart0_init(void)
{
    U0LCR = 0x83;           /* 8 bit, 1 stop, DLAB = 1 */
    U0DLL = 98;             /* 15MHz / (16 x 9600) = 97.6 = 98 */
    U0DLM = 0;
    U0LCR = 0x03;           /* DLAB = 0 */
}

void uart0_tx(char ch)
{
    while (!(U0LSR & 0x20));
    U0THR = ch;
}

void uart0_string(char *s)
{
    while (*s)
        uart0_tx(*s++);
}

char uart0_rx(void)
{
    while (!(U0LSR & 0x01));
    return U0RBR;
}

/* ---------- UART1 (GSM) ---------- */
void uart1_init(void)
{
    U1LCR = 0x83;
    U1DLL = 98;
    U1DLM = 0;
    U1LCR = 0x03;
}

void uart1_tx(char ch)
{
    while (!(U1LSR & 0x20));
    U1THR = ch;
}

void uart1_string(char *s)
{
    while (*s)
        uart1_tx(*s++);
}

#endif
