#include "header.h"

void i2c_init(){
        PINSEL0 |= 0x50;
        I2SCLL=I2SCLH=75;
        I2CONCLR=1<<2;  //clear AA
        I2CONSET=1<<6;
}

void i2c_send(u8 saw, u8 maddr, u8 data){
        //start
        I2CONSET = 1<<5;        //STA
        I2CONCLR = 1<<3;        //clear SI
        while(SI==0);
        I2CONCLR = 1<<5;        //clear STA

        //sa+w and ACK
        I2DAT=saw;
        I2CONCLR = 1<<3;        //clear SI
        while(SI==0);
        if(I2STAT==0x20){
                uart0_tx_str("\r\ni2cERR:s.saw");
                goto stop;
        }

        //maddr and ACK
        I2DAT=maddr;
        I2CONCLR = 1<<3;        //clear SI
        while(SI==0);
        if(I2STAT==0x30){
                uart0_tx_str("\r\ni2cERR:s.maddr");
                goto stop;
        }

        //data and ACK
        I2DAT=data;
        I2CONCLR = 1<<3;        //clear SI
        while(SI==0);
        if(I2STAT==0x30){
                uart0_tx_str("\r\ni2cERR:s.data");
                goto stop;
        }

        //stop
        stop:
        I2CONSET=1<<4;          //STO
        I2CONCLR=1<<3;          //clear SI
}

u8 i2c_read(u8 sar, u8 maddr){
        u8 data;

        //start
        I2CONSET = 1<<5;        //STA
        I2CONCLR = 1<<3;        //clear SI
        while(SI==0);
        I2CONCLR = 1<<5;        //clear STA

        //sa+w and ACK
        I2DAT=sar&0xFE;
        I2CONCLR = 1<<3;        //clear SI
        while(SI==0);
        if(I2STAT==0x20){
                uart0_tx_str("\r\ni2cERR:r.saw");
                goto stop;
        }

        //maddr and ACK
        I2DAT=maddr;
        I2CONCLR = 1<<3;        //clear SI
        while(SI==0);
        if(I2STAT==0x30){
                uart0_tx_str("\r\ni2cERR:r.maddr");
                goto stop;
        }

        //restart
        I2CONSET = 1<<5;        //STA
        I2CONCLR = 1<<3;        //clear SI
        while(SI==0);
        I2CONCLR = 1<<5;        //clear STA

        //sa+r and ACK
        I2DAT=sar;
        I2CONCLR = 1<<3;        //clear SI
        while(SI==0);
        if(I2STAT==0x48){
                uart0_tx_str("\r\ni2cERR:r.sar");
                goto stop;
        }

        //read data
        I2CONCLR=1<<2;          //???
        I2CONCLR=1<<3;
        while(SI==0);
        data=I2DAT;

        //stop
        stop:
        I2CONSET=1<<4;          //STO
        I2CONCLR=1<<3;          //clear SI

        return data;
}

void i2c_read_buffer(u8 sar, u8 maddr, u8 * buff, u8 len){
        u8 i;

        //start
        I2CONSET = 1<<5;        //STA
        I2CONCLR = 1<<3;        //clear SI
        while(SI==0);
        I2CONCLR = 1<<5;        //clear STA

        //sa+w and ACK
        I2DAT=sar&0xFE;
        I2CONCLR = 1<<3;        //clear SI
        while(SI==0);
        if(I2STAT==0x20){
                uart0_tx_str("\r\ni2cERR:r.saw");
                goto stop;
        }

        //maddr and ACK
        I2DAT=maddr;
        I2CONCLR = 1<<3;        //clear SI
        while(SI==0);
        if(I2STAT==0x30){
                uart0_tx_str("\r\ni2cERR:r.maddr");
                goto stop;
        }

        //restart
        I2CONSET = 1<<5;        //STA
        I2CONCLR = 1<<3;        //clear SI
        while(SI==0);
        I2CONCLR = 1<<5;        //clear STA

        //sa+r and ACK
        I2DAT=sar;
        I2CONCLR = 1<<3;        //clear SI
        while(SI==0);
        if(I2STAT==0x48){
                uart0_tx_str("\r\ni2cERR:r.sar");
                goto stop;
        }

        //read bytes
        for(i=0;i<len;i++){
                if(i==len-1)
                        I2CONCLR=1<<2;
                else
                        I2CONSET=1<<2;
                I2CONCLR=1<<3;
                while(SI==0);
                buff[i]=I2DAT;
        }

        //stop
        stop:
        I2CONSET=1<<4;          //STO
        I2CONCLR=1<<3;          //clear SI
}
