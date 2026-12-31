 #include<lpc21xx.h>
//#include<stdio.h>
#include "header.h"
int main()
{
        CAN1 r1;
        u32 temp,speed,fuel,flag1,flag2,flag3;
        s8 a[100]; //sprintf
        can1_init();
        uart0_init(9600);
                IODIR0|=7<<17;
                IOSET0=7<<17;
        uart0_tx_string("\r\n can receiver");
        while(1)
        {
                can1_rx(&r1);
                if(&r1)
                {
                        if(r1.id==0x100 && r1.rtr==0&& r1.dlc==5)
                        {
                                temp=r1.byteA&(0xff);
                                speed=(r1.byteA>>8)&0xff;
                                fuel=(r1.byteA>>16)&0xff; //storing intrupt data
                                flag1=r1.byteA>>24&1;
                                flag2=(r1.byteA>>25)&1;
                                flag3=(r1.byteA>>26)&1;
                                if(flag1==1)
                        {
                                IOCLR0=1<<17;
                                }
                                if(flag2==1)
                                {
                                IOCLR0=1<<18;
                                }
                                if(flag3==1)
                                IOCLR0=1<<19;
                        uart0_tx_string("\r\n temperature:");
                        uart0_int(temp);
                         uart0_tx_string("\r\n speed:");
                        uart0_int(speed);
                        uart0_tx_string("\r\n fuel:");
                        uart0_int(fuel);
                        uart0_tx_string("\r\n flag1:");
                        uart0_int(flag1);
                        uart0_tx_string("\r\n flag2:");
                        uart0_int(flag2);
                        uart0_tx_string("\r\n flag3:");
                        uart0_int(flag3);
                                //sprintf(a,"\r\ntemperature =%d c""\r\n speed=%d kmph""\r\nfuel=%d ltr""\r\n
flag1=%d""\r\nflag2=%d""\r\nflag3=%d",temp,speed,fuel,flag1,flag2,flag3);
                                //uart0_tx_string(a);
                }
        }
}
}