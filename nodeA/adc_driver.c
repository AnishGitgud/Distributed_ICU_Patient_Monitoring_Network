#include "header.h"

void adc_init(void){
        PINSEL1 |= 0x05000000;  //AIN1,AIN2
        ADCR=0x00201400;                //3 MHz,operational ADC
}

u16 adc_read(u8 ch_num){
        u16 data=0;
        ADCR |= 1<<ch_num;
        ADCR |= 1<<24;                  //start ADC
        while(!DONE);
        delay_ms(20);
        data=(ADDR>>6)&0x3FF;
        ADCR ^= 1<<ch_num;
        ADCR ^= 1<<24;                  //stop ADC
        return data;
}
