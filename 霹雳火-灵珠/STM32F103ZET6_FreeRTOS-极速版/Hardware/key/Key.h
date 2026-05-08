#ifndef __KEY_H
#define __KEY_H

#include "stm32f10x.h"                  // Device header

/******************************************************************************************/
/* 引脚 定义 */
//WAKE_UP
#define WKUP_GPIO_PORT                  GPIOA
#define WKUP_GPIO_PIN                   GPIO_Pin_0
#define WKUP_GPIO_CLK                   RCC_APB2Periph_GPIOA     /* GPIOA时钟使能 */


#define WK_UP       GPIO_ReadInputDataBit(WKUP_GPIO_PORT, WKUP_GPIO_PIN)   /* 读取WKUP引脚 */

#define WKUP_PRES   1             /* WK_UP按下 */
/******************************************************************************************/

void Key_Init(void);
uint8_t Key_GetNum(void);

#endif
