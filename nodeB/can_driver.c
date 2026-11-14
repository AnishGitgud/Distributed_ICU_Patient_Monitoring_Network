#include "header.h"

void can_init(void){
        VPBDIV=1;                       //60MHz
        PINSEL1 |= 0x00040000;
        C1MOD=1;
        AFMR=2;
        C1BTR=0x001C001D;               //0000 0000 0001 1100 0000 0000 0001 1101

        C1MOD=0;
}

void can_receive(CAN * msg){
        while(RBS==0);
        msg->DLC=(C1RFS>>16)&0xF;
        msg->DLC=(C1RFS>>16)&1;
        msg->RTR=(C1RFS>>30)&1;
        msg->FF=(C1RFS>>31)&1;
        msg->ID=C1RID;
        msg->byteA=C1RDA;
        msg->byteB=C1RDB;
}
