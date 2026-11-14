#include "header.h"

//sensor station
//read all sensor values(analog)
//send data to nodeA via CAN
int main(){
        //initialisations
        u32 temp=0,light=0,ox=0,i;
        CAN msg;
        MAX sample;
        //init functions
        can_init();
        adc_init();
        uart0_init(9600);                               //for debug
        i2c_init();
        MAX30102_init();
        SpO2_init();

        //test
        uart0_tx_str("\r\nUART READY\r\n");

        //infinite loop
        while(1){
                temp=0;
                for(i=0;i<10;i++)
                        temp+=adc_read(1);
                temp/=10;
                uart0_tx_str("\r\ntemp : ");
                uart0_tx_int(temp);
                light=0;
                for(i=0;i<10;i++)
                        light+=adc_read(2);
                light/=10;
                uart0_tx_str("\r\nlight : ");
                uart0_tx_int(light);
                SpO2_process(&sample);
                ox=get_SpO2();

                msg.ID=0x69;
                msg.FF=msg.RTR=0;
                msg.DLC=4;
                msg.byteA=(temp<<20)|(light<<10)|ox;
                can_send(msg);
                uart0_tx_str("\r\nCan dataframe sent");

                delay_ms(250);
        }
}
