#include "Fake_delay.h"

volatile uint32_t uwTick = 0; // 全局计时器

FakeDelay_t FakeDelay;
FakeDelay_t Delay_move;

void FakeDelay_Init(void)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    NVIC_InitTypeDef NVIC_InitStructure;
    
    //使能时钟
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);
    
    //配置定时器基础参数
    TIM_TimeBaseStructure.TIM_Period = 1000 - 1;         // 自动重装载值
    TIM_TimeBaseStructure.TIM_Prescaler = (SystemCoreClock / 1000000) - 1; // 1MHz计数
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure);
    
    //配置中断
    TIM_ITConfig(TIM3, TIM_IT_Update, ENABLE);
    
    //配置NVIC
    NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
    
    //启动定时器
    TIM_Cmd(TIM3, ENABLE);
}

// 定时器中断服务函数
void TIM3_IRQHandler(void) {
    if (TIM_GetITStatus(TIM3, TIM_IT_Update) != RESET) {
        uwTick++; // 全局计数器递增
        TIM_ClearITPendingBit(TIM3, TIM_IT_Update);
    }
}


// 初始化延时对象
void Delay_Init(FakeDelay_t* dly, uint32_t ms)
{
    dly->startTime = uwTick;
    dly->delayMs = ms;
    dly->isRunning = 1;
}

// 检查延时是否结束
uint8_t Delay_Check(FakeDelay_t* dly)
{
    if (!dly->isRunning) return 0;
    
    // 处理计数器溢出情况
    if (uwTick >= dly->startTime) {
        if ((uwTick - dly->startTime) >= dly->delayMs) {
            dly->isRunning = 0;
            return 1;
        }
    } else {
        // 处理计数器回绕 (49.7天后)
        if ((0xFFFFFFFF - dly->startTime + uwTick + 1) >= dly->delayMs) {
            dly->isRunning = 0;
            return 1;
        }
    }
    return 0;
}

// 重启延时（使用相同延时时间）
void Delay_Restart(FakeDelay_t* dly)
{
    dly->startTime = uwTick;
    dly->isRunning = 1;
}

// 修改延时时间并重启
void Delay_Reset(FakeDelay_t* dly, uint32_t newMs)
{
    dly->startTime = uwTick;
    dly->delayMs = newMs;
    dly->isRunning = 1;
}

//void Fake_Delay_ms(uint16_t ms)
//{
//	Delay_Init(&Fake_delay, ms);
//	while(Delay_Check(&Fake_delay) == 0);
//}
