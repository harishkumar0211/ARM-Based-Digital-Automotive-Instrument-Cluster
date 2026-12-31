#include <lpc21xx.h>
#include "header.h"

void adc_init(void)
{
    PINSEL1 |= 0x15400000;     /* P0.27-P0.30 as ADC inputs (without clobbering other pins) */
    ADCR = 0x00200400;         /* PDN = 1, CLKDIV = 4 */
}

u32 adc_read(u32 ch)
{
    u32 result = 0;

    ADCR |= (1 << ch);         /* Select channel */
    ADCR |= (1 << 24);         /* Start conversion */

    while (((ADDR >> 31) & 1) == 0); /* Wait for DONE bit */

    ADCR ^= (1 << 24);        /* Stop conversion */
    result = (ADDR >> 6) & 0x3FF;

    return result;
}
