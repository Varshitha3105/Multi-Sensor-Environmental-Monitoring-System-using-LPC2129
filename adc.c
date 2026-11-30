
#include "head.h"

#define DONE ((ADDR >> 31) & 1)

void adc_init(void)
{

//    PINSEL1 &= ~(3 << 24);
//    PINSEL1 |=  (1 << 24);

//    PINSEL1 &= ~(3 << 26);
//    PINSEL1 |=  (1 << 26);

//    PINSEL1 &= ~(3 << 28);
//    PINSEL1 |=  (1 << 28);
PINSEL1 |=0x15400000;

    ADCR = 0x00200400;
}

unsigned int adc_read(unsigned int ch_num)
{
    unsigned int result;


    ADCR &= ~0xFF;
    ADCR |= (1 << ch_num);

 

    ADCR &= ~(7 << 24);
    ADCR |= (1 << 24);

    while(DONE == 0);

   

    result = (ADDR >> 6) & 0x3FF;

   

    ADCR &= ~(7 << 24);

    return result;
}
