#ifndef __HEADERFILES_H
#define __HEADERFILES_H

#include "stm32f10x.h"
#include "Delay.h"
#include "FreeRTOS.h"
#include "task.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdarg.h>
#include <stdbool.h>



extern uint16_t StateFlag;

void OLED_ShowData(void);


#endif

