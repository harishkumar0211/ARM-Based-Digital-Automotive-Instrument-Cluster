#include <lpc21xx.h>

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed int s32;

typedef struct CAN_MSG
{
    u32 id;
    u32 byteA;
    u32 byteB;
    u8 rtr;
    u8 dlc;
    u8 ff;
} CAN1;

/* UART0 */
extern void uart0_init(u32 baud);
extern void uart0_tx(u8 data);
extern u8 uart0_rx(void);
extern void uart0_tx_string(s8 *p);
extern void uart0_int(s32 num);
extern void uart0_float(float f);

/* CAN1 */
extern void can1_init(void);
extern void can1_rx(CAN1 *ptr);

/* Delay (Timer0) */
extern void delay_ms(u32 ms);
extern void delay_sec(u32 sec);