#ifndef __TOF200F_H
#define __TOF200F_H

#include "HeaderFiles.h"
#include <stdbool.h>

// TOF200F测量模式定义
typedef enum {
    TOF200F_MODE_SINGLE = 0x01,      // 单次测量
    TOF200F_MODE_CONTINUOUS = 0x02   // 连续测量
} TOF200F_ModeTypeDef;

// TOF200F数据结构
typedef struct {
    float distance_mm;           // 距离值(mm)
    float distance_cm;           // 距离值(cm)
    float distance_m;            // 距离值(m)
    uint16_t signal_strength;    // 信号强度
    uint8_t error_code;          // 错误代码
    bool data_valid;             // 数据有效标志
} TOF200F_DataTypedef;

// 函数声明
void TOF200F_Init(void);
bool TOF200F_StartMeasurement(TOF200F_ModeTypeDef mode);
bool TOF200F_StopMeasurement(void);
bool TOF200F_ReadData(TOF200F_DataTypedef* data);
void TOF200F_UART_IRQHandler(void);

#endif /* __TOF200F_H */
