#include <lpc21xx.h>

//DATATYPES
typedef unsigned int u32;
typedef unsigned short int u16;
typedef unsigned char u8;
typedef struct CAN_msg{
        u8 FF;
        u8 DLC;
        u8 RTR;
        u16 ID;
        u32 byteA;
        u32 byteB;
}CAN;
typedef struct MAX30102_data{
        u32 red;
        u32 ir;
}MAX;

//FLAGS
#define DONE ((ADDR>>31)&1)
#define TCS ((C1GSR>>3)&1)
#define SI ((I2CONSET>>3)&1)

//MAX30102 REGISTERS AND VALUES
#define MAX30102_SAW 0xAE
#define MAX30102_SAR 0xAF
#define REG_INT_STATUS_1 0x00
#define REG_INT_STATUS_2 0x01
#define REG_INT_EN1 0x02
#define REG_INT_EN2 0x03
#define REG_FIFO_WR_PTR 0x04
#define REG_OVF_COUNTER 0x05
#define REG_FIFO_RD_PTR 0x06
#define REG_FIFO_DATA 0x07
#define REG_FIFO_CONFIG 0x08
#define REG_MODE_CONFIG 0x09
#define REG_SPO2_CONFIG 0x0A
#define REG_LED1_PA 0x0C
#define REG_LED2_PA 0x0D

//FUNCTIONS
//delay
void delay_ms(u32);
//adc
void adc_init(void);
u16 adc_read(u8);
//can
void can_init(void);
void can_send(CAN);
//i2c
void i2c_init(void);
void i2c_send(u8,u8,u8);
u8 i2c_read(u8,u8);
void i2c_read_buffer(u8,u8,u8 *,u8);
//MAX301020                                                                                                

void MAX30102_WriteReg(u8,u8);
u8 MAX30102_ReadReg(u8);
void MAX30102_init(void);
void MAX30102_Read_FIFO(MAX *);
void MAX30102_reset(void);
//spo2
u32 sqroot(u32);
void SpO2_init(void);
void SpO2_process(MAX *);
u8 get_SpO2(void);

//DEBUG
#define THRE ((U0LSR>>5)&1)
#define RDR (U0LSR&1)
void uart0_init(u32 baud);
void uart0_tx(u8 data);
u8 uart0_rx(void);
void uart0_tx_str(char * str);
void uart0_tx_int(int num);
void uart0_tx_float(float num);

