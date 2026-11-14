#include "header.h"

void can_init(void){
        VPBDIV=1;                       //60MHz
        PINSEL1 |= 0x00040000;
        C1MOD=1;
        AFMR=2;
        C1BTR=0x001C001D;               //0000 0000 0001 1100 0000 0000 0001 1101
        C1MOD=0;
}

void can_send(CAN msg){
        //store transmission info
        C1TFI1=msg.DLC<<16;     //FF=0,RTR=0
        C1TID1=msg.ID;          //identifier
        C1TDA1=msg.byteA;
        C1TDB1=msg.byteB;

        //start transmission
        C1CMR |= 0x21;

        //wait till completion of transmission
        while(TCS==0);
}
