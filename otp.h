/* otp.h - 4 digit OTP generation */
#ifndef OTP_H
#define OTP_H

#include <stdlib.h>

char otp[5];                         /* 4 digits + null */
unsigned int seed = 0;               /* random seed */

void generate_otp(void)
{
    unsigned int n;
    srand(seed);                       /* seed counted while waiting for switch */
    n = 1000 + (rand() % 9000);        /* 1000 to 9999 */
    otp[0] = (n / 1000) + '0';
    otp[1] = ((n / 100) % 10) + '0';
    otp[2] = ((n / 10) % 10) + '0';
    otp[3] = (n % 10) + '0';
    otp[4] = '\0';
}

#endif
