#include "header.h"

#define BUFFER_SIZE 50

static u32 red_buf[BUFFER_SIZE];
static u32 ir_buf[BUFFER_SIZE];
static u8 spo2 = 0;

u32 sqroot(u32 num){
        u32 i=1;
        while(i*i < num)
                i++;
        return i-1;
}

void SpO2_init(void){
        u8 i;
        spo2=0;
        for(i=0;i<BUFFER_SIZE;i++)
                red_buf[i]=ir_buf[i]=0;
}

void SpO2_process(MAX * sample){
        u8 i;
        u32 ir_DC=0,red_DC=0;
        u32 ir_AC=0,red_AC=0;
        float R,value;

        //fill ir_buf and red_buf with sensor readings
        for(i=0 ; i< BUFFER_SIZE ; i++){
                MAX30102_Read_FIFO(sample);
                ir_buf[i]=sample->ir;
                red_buf[i]=sample->red;
        }

        //DC base split(mean)
        for(i=0 ; i<BUFFER_SIZE ; i++){
                ir_DC  += ir_buf[i];
                red_DC += red_buf[i];
        }
        ir_DC /= BUFFER_SIZE;
        red_DC/= BUFFER_SIZE;

        //AC fluctuation split(standard deviation)
        for(i=0 ; i<BUFFER_SIZE ; i++){
                ir_AC  += ((ir_buf[i] -ir_DC ) * (ir_buf[i] -ir_DC ));
                red_AC += ((red_buf[i]-red_DC) * (red_buf[i]-red_DC));
        }
        ir_AC /=BUFFER_SIZE;
        red_AC/=BUFFER_SIZE;
        ir_AC  = sqroot(ir_AC );
        red_AC = sqroot(red_AC);

        //Ratio of Ratios R
        R = ((float)red_AC/red_DC)/((float)ir_AC/ir_DC);

        //Calibration Equation
        value=104-17*R;         //standard linear
        //                      //higher precision quadratic

        spo2=(u32)value;
}

u8 get_SpO2(void){
        return spo2;
}
