#include<lpc21xx.h>
#include"header.h"
extern u32 HEAD_LIGHT,INDICATOR,CENTRAL_LOCK;
#define LED1 (1<<4)
#define LED2 (1<<5)
#define LED3 (1<<6)
u32 ultrasonic_read(void){
        u32 time;
        IOCLR0=(1<<17);// TRIGGER LOW TRIGGER //triiger sg for with active low
        delay_us(2);
        IOSET0=(1<<17); //triger high min for 10us
        delay_us(10);
        IOCLR0=(1<<17); //again make 0;
        //while((!IOPIN0>>18)&1); BLOCKING CALCULATING
        T0PR=60-1;
        T0TCR=2; //RESET
        //while((IOPIN0>>18)&1);BLOCKING COMPLETED CALCULATION
        T0TCR=0;//STOP TIMER0
        time=T0PC;
        return (u32)((time*0.0343)/2);
}
CAN1 v1;
int main(){
        u32 adc_val,adc_val1;
        s32 speed,temperature,avg,i,fuel;
float vout;
        s8 a[50];
        can1_init();
        adc_init();
        config_vic_for_ext_int2();
        uart0_init(9600);
        uart0_tx_string("\r\n Vechicle mointoring System\r\n");
        while(1)
        {
                v1.id=0x100;
                v1.rtr=0;//data frame
                v1.dlc=5;
                v1.byteA=0;
                v1.byteB=0;
                i=0;
                while(i<30)
                {
                        adc_val=adc_read(1); //temp
                        vout=(adc_val*3.3)/1023;
                        temperature=(vout-0.05)/0.1;
                        avg=avg+temperature;
                        if(i==29)
                        {
                                temperature=avg/30;
                                uart0_tx_string("\r\n temp:");
                                uart0_float(temperature);
                        }
                        i++;
                }
                adc_val1=adc_read(2); //sepped
                speed=(adc_val1*100)/1023;
                uart0_tx_string("\r\n speed:");
                                        uart0_int(speed);
                fuel=ultrasonic_read();
                uart0_tx_string("\r\n fuel :");
                uart0_int(fuel);
                                uart0_tx_string("\r\n HEAD_LIGHT:");
                                        uart0_int(HEAD_LIGHT);
                                        uart0_tx_string("\r\n INDICATOR:");
                                        uart0_int(INDICATOR);
                                        uart0_tx_string("\r\n CENTRAL_LOCK:");
                                        uart0_int(CENTRAL_LOCK);
                i=0;
                avg=0;
                v1.byteA=((u32)temperature&0xff)|(((u32 )speed &0xff)<<8)|(((u32)ultrasonic_read()&0xff)<<16)|
(((u32)HEAD_LIGHT&0xff)<<24)|(((u32)INDICATOR&0x01)<<25)|(((u32)CENTRAL_LOCK&0x01)<<26);
                v1.byteB=0;
                uart0_tx_string("\r\n sending CAN data");
                can1_tx(v1);//tranmit the data througth dataframe
                uart0_tx_string("\r\n CAN data tranmisiion succefully");
                //sprintf(a,"\r\n temperature=%.2f speed=%d kmph time=%d HEAD_LIGHT=%d INDICATOR=%d
CENTRAL_LOCK=%d",temperature,speed,ultrasonic_read(),(HEAD_LIGHT&0X01),(INDICATOR&0X01),
(CENTRAL_LOCK&0X01));
    //uart0_tx_string(a);
                delay_ms(1000);
        }
}