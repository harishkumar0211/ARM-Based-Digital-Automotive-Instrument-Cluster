#include <lpc21xx.h>
#include "header.h"

#define THRE ((U0LSR >> 5) & 1)
#define RDR  (U0LSR & 1)

void uart0_init(u32 baud)
{
    u32 result = 0, pclk = 15000000;

    if (VPBDIV == 0x00)
        pclk = 15000000;
    else if (VPBDIV == 0x01)
        pclk = 60000000;
    else if (VPBDIV == 0x02)
        pclk = 30000000;

    result = pclk / (16 * baud);

    PINSEL0 |= 0x05;           /* P0.0 -> TXD0, P0.1 -> RXD0 */
    U0LCR = 0x83;              /* 8-bit, 1 stop, no parity, DLAB=1 */
    U0DLL = result & 0xFF;
    U0DLM = (result >> 8) & 0xFF;
    U0LCR = 0x03;              /* DLAB=0 */
}

void uart0_tx(u8 data)
{
    while (THRE == 0);
    U0THR = data;
}

u8 uart0_rx(void)
{
    while (RDR == 0);
    return U0RBR;
}

void uart0_tx_string(s8 *p)
{
    while (*p != '\0')
    {
        uart0_tx(*p);
        p++;
    }
}

void uart0_int(s32 num)
{
    s8 a[12];
    s32 i = 0;

    if (num == 0)
    {
        uart0_tx('0');
        return;
    }
    if (num < 0)
    {
        uart0_tx('-');
        num = -num;
    }
    while (num > 0)
    {
        a[i++] = (num % 10) + '0';
        num /= 10;
    }
    for (i = i - 1; i >= 0; i--)
        uart0_tx(a[i]);
}

void uart0_float(float f)
{
    s32 num;

    if (f == 0.0f)
    {
        uart0_tx_string("0.0");
        return;
    }
    if (f < 0.0f)
    {
        uart0_tx('-');
        f = -f;
    }
    num = (s32)f;
    uart0_int(num);
    uart0_tx('.');
    num = (s32)((f - num) * 100);
    uart0_int(num);
}