#include <lpc21xx.h>
#include "header.h"

#define RBS (C1GSR & 1)

void can1_init(void)
{
    VPBDIV = 1;                /* PCLK = 60 MHz */
    PINSEL1 |= 0x00040000;     /* P0.25 -> RD1 */
    C1MOD = 1;                 /* Enter Reset Mode */
    AFMR = 2;                  /* Accept all messages */
    C1BTR = 0x001C001D;        /* 125 kbps @ 60 MHz PCLK */
    C1MOD = 0;                 /* Enter Operating Mode */
}

void can1_rx(CAN1 *ptr)
{
    while (RBS == 0);          /* Wait for data frame */

    ptr->id = C1RID;
    ptr->dlc = (C1RFS >> 16) & 0x0F;
    ptr->rtr = (C1RFS >> 30) & 0x01;
    ptr->ff = (C1RFS >> 31) & 0x01;

    if (ptr->rtr == 0)         /* Data frame */
    {
        ptr->byteA = C1RDA;
        ptr->byteB = C1RDB;
    }

    C1CMR = (1 << 2);          /* Release RX buffer */
}