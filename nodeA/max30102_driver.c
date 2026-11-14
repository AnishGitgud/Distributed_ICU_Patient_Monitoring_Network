#include "header.h"

void MAX30102_WriteReg(u8 reg, u8 val){
        i2c_send(MAX30102_SAR,reg,val);
}

u8 MAX30102_ReadReg(u8 reg){
        return i2c_read(MAX30102_SAW,reg);
}

void MAX30102_reset(void){
        MAX30102_WriteReg(REG_MODE_CONFIG,0x40);
        while(MAX30102_ReadReg(REG_MODE_CONFIG) & 0x40);
        delay_ms(10);
}

void MAX30102_init(void){
        MAX30102_reset();               //reset

        //disable interrupts
        MAX30102_WriteReg(REG_INT_EN1,0x00);
        MAX30102_WriteReg(REG_INT_EN2,0x00);

        //clear FIFO registers
        MAX30102_WriteReg(REG_FIFO_WR_PTR, 0x00);
        MAX30102_WriteReg(REG_OVF_COUNTER, 0x00);
        MAX30102_WriteReg(REG_FIFO_RD_PTR, 0x00);

        //FIFO config
        MAX30102_WriteReg(REG_FIFO_CONFIG,0x40);        //reset

        //SpO2 config
        MAX30102_WriteReg(REG_SPO2_CONFIG,0x27);        //ADC Range = 4096nA   Sample Rate = 100Hz  Pulse Width = 411us

        //LED current
        MAX30102_WriteReg(REG_LED1_PA,0x24);
        MAX30102_WriteReg(REG_LED2_PA,0x24);

        //SpO2 mode
        MAX30102_WriteReg(REG_MODE_CONFIG,0x03);

        //clear interrupt flags
        MAX30102_ReadReg(REG_INT_STATUS_1);
        MAX30102_ReadReg(REG_INT_STATUS_2);
}

void MAX30102_Read_FIFO(MAX * sample){
        u8 data[6];

        i2c_read_buffer(MAX30102_SAR,REG_FIFO_DATA,data,6);
        sample->red=((data[0]<<16) | (data[1]<<8) | data[2]) & 0x3FFFF;
        sample->ir =((data[3]<<16) | (data[4]<<8) | data[5]) & 0x3FFFF;
}
