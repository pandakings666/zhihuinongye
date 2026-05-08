#ifndef __FAKE_DELAY_H
#define __FAKE_DELAY_H

#include "HeaderFiles.h"

//延时状态结构体
typedef struct {
    uint32_t startTime;
    uint32_t delayMs;
    uint8_t isRunning;
}FakeDelay_t;

extern FakeDelay_t FakeDelay;
extern FakeDelay_t Delay_move;


void FakeDelay_Init(void);
void Delay_Init(FakeDelay_t* dly, uint32_t ms);
uint8_t Delay_Check(FakeDelay_t* dly);
void Delay_Restart(FakeDelay_t* dly);
void Delay_Reset(FakeDelay_t* dly, uint32_t newMs);
//void Fake_Delay_ms(uint16_t ms);

#endif
