#ifndef ULTRASONIC_H_
#define ULTRASONIC_H_

#include "HeaderFiles.h"

extern float UltrasonicData;

#define TRIG_H GPIO_WriteBit(GPIOB,GPIO_Pin_0,Bit_SET)
#define TRIG_L GPIO_WriteBit(GPIOB,GPIO_Pin_0,Bit_RESET)
#define ECHO GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_1)

void Ultrasonic_Init(void);
float get_mm(void);

#endif 

