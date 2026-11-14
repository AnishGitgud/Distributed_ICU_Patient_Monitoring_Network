#include "header.h"

void delay_ms(u32 ms){
        T0PR=60000-1;
        T0TC=T0PC=0;
        T0TCR=2;
        T0TCR=1;
        while(T0TC<ms);
        T0TCR=0;
}
