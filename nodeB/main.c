#include "header.h"

//sensor station
//read all sensor values(analog)
//send data to nodeA via CAN
int main(){
        //initialisations
        float temp,light,ox;
        CAN msg;
        can_init();
        uart0_init(9600);                               //for debug

        //test
        uart0_tx_str("\r\nUART READY\r\n");

        //infinite loop
        while(1){
                can_receive(&msg);

                ox   =(float)(msg.byteA&0x3FF);
                light=(float)((msg.byteA>>10)&0x3FF);
                temp =(float)((msg.byteA>>20)&0x3FF);

                //conversions for temp and light
                temp =temp*330/1024;
                light=(1023-light)*100/1024;

                uart0_tx_str("\r\n\r\n**PATIENT DATA**");
                uart0_tx_str("\r\nTEMP LEVEL: ");
                uart0_tx_float(temp);
                uart0_tx_str("C");
                uart0_tx_str("\r\nLIGHT LEVEL: ");
                uart0_tx_float(light);
                uart0_tx_str("%");
                uart0_tx_str("\r\nOXYG LEVEL: ");
                uart0_tx_float(ox);
                uart0_tx_str("%");

                delay_ms(250);
        }
}

