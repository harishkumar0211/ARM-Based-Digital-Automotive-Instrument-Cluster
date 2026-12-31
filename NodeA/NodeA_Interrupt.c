#include <lpc21xx.h>
#include "header.h"

volatile u32 HEAD_LIGHT = 0, INDICATOR = 0, CENTRAL_LOCK = 0;

#define LED1 (1 << 4)
#define LED2 (1 << 5)
#define LED3 (1 << 6)

void ext_int0_handler(void) __irq
{
    HEAD_LIGHT ^= 1;
    if (HEAD_LIGHT)
        IOCLR0 = LED1;
    else
        IOSET0 = LED1;

    EXTINT = (1 << 0);
    VICVectAddr = 0;
}

void ext_int1_handler(void) __irq
{
    INDICATOR ^= 1;
    if (INDICATOR)
        IOCLR0 = LED2;
    else
        IOSET0 = LED2;

    EXTINT = (1 << 1);
    VICVectAddr = 0;
}

void ext_int2_handler(void) __irq
{
    CENTRAL_LOCK ^= 1;
    if (CENTRAL_LOCK)
        IOCLR0 = LED3;
    else
        IOSET0 = LED3;

    EXTINT = (1 << 2);
    VICVectAddr = 0;
}

void config_vic_for_ext_int(void)
{
    IODIR0 |= (LED1 | LED2 | LED3);
    IOSET0 = (LED1 | LED2 | LED3); /* LEDs OFF initially (active-low) */

    PINSEL1 |= 0x00000001;         /* P0.16 -> EINT0 */
    PINSEL0 |= 0xA0000000;         /* P0.14 -> EINT1, P0.15 -> EINT2 */

    EXTMODE = 0x07;                /* Edge-triggered for EINT0, EINT1, EINT2 */
    EXTPOLAR = 0x00;               /* Falling-edge triggered */

    VICIntSelect = 0x00;           /* All IRQ */
    VICIntEnable = (7 << 14);      /* Enable EINT0 (14), EINT1 (15), EINT2 (16) */

    VICVectCntl0 = 14 | (1 << 5);
    VICVectAddr0 = (u32)ext_int0_handler;

    VICVectCntl1 = 15 | (1 << 5);
    VICVectAddr1 = (u32)ext_int1_handler;

    VICVectCntl2 = 16 | (1 << 5);
    VICVectAddr2 = (u32)ext_int2_handler;
}