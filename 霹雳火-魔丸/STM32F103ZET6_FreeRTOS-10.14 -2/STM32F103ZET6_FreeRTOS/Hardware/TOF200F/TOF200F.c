#include "TOF200F.h"
#include "Serial.h"

#define REG_RD_ADDR  0x0010 //测量结果寄存器
#define TOF200F_ADDR 0x01	//模块地址

uint8_t TOF200F_START_SINGLE[]={0x01, 0x03, 0x00, 0x10, 0x00, 0x01, 0x85, 0xcf};

float TofData=0;

void get_dis(void)
{
	Serial1_SendArray(TOF200F_START_SINGLE,sizeof(TOF200F_START_SINGLE));
}

