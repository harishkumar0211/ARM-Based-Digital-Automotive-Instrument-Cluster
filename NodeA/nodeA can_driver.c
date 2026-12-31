#include <lpc21xx.h>
#include "header.h"

#define TCS ((C1GSR >> 3) & 1)

void can1_init(void)
{
    VPBDIV = 1;                /* PCLK = 60 MHz */
    PINSEL1 |= 0x00040000;     /* P0.25 -> RD1 (TD1 is dedicated on LPC2129) */
    C1MOD = 1;                 /* Enter Reset Mode */
    C1BTR = 0x001C001D;        /* 125 kbps @ 60 MHz PCLK */
    AFMR = 2;                  /* Acceptance Filter Bypass */
    C1MOD = 0;                 /* Enter Operating Mode */
}

void can1_tx(CAN1 v)
{
    C1TID1 = v.id;             /* Standard 11-bit ID */
    C1TFI1 = (u32)v.dlc << 16; /* DLC, RTR=0, FF=0 (Standard frame) */

    if (v.rtr == 0)            /* Data frame */
    {
        C1TDA1 = v.byteA;      /* Lower 4 bytes */
        C1TDB1 = v.byteB;      /* Upper 4 bytes */
    }
    else                       /* Remote frame */
    {
        C1TFI1 |= (1 << 30);
    }

    C1CMR = 0x21;              /* Select TxBuf1 & start transmission */
    while (TCS == 0);          /* Wait for transmission complete */
}