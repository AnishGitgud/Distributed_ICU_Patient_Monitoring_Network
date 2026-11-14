#include "header.h"

void uart0_init(u32 baud){
        u32 result=0;
        u32 pclk=60000000;
        PINSEL0 |= 5;
        result=pclk/(16*baud);
        U0LCR=0x83;
        U0DLL=result&0xFF;
        U0DLM=(result>>8)&0xFF;
        U0LCR=0x03;
}

void uart0_tx(u8 data){
        U0THR=data;
        while(THRE==0);
}

u8 uart0_rx(void){
        while(RDR==0);
        return U0RBR;
}

void uart0_tx_str(char * str){
        while(*str){
                uart0_tx(*str);
                str++;
        }
}

void uart0_tx_int(int num){
        int a[20],i=0;

        if(num==0){
                uart0_tx('0');
                return;
        }
        else if(num<0){
                num*=-1;
                uart0_tx('-');
        }

        while(num){
                a[i]=num%10;
                num/=10;
                i++;
        }
        while(i){
                uart0_tx(a[i-1]+48);
                i--;
        }
}

void uart0_tx_float(float num){
        float a;
        int n;
        if(num==0){
                uart0_tx('0');
                return;
        }
        else if(num<0){
                uart0_tx('-');
                num*=-1;
        }
        n=num;
        a=num;
        uart0_tx_int(num);
        a-=n;
        a*=100;
        uart0_tx('.');
        uart0_tx_int(a);
}
