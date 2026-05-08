#include "TOF200F.h"
#include "string.h"
#include "stdio.h"

// 私有变量定义
static USART_TypeDef* TOF200F_USART = NULL;
static uint8_t rx_buffer[20] = {0};
static uint8_t rx_index = 0;
static bool data_ready = false;
static TOF200F_DataTypedef current_data;

// TOF200F命令定义
static const uint8_t TOF200F_START_SINGLE[] = {0x57, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xCF};
static const uint8_t TOF200F_START_CONTINUOUS[] = {0x57, 0x02, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xCF};
static const uint8_t TOF200F_STOP[] = {0x57, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xCF};

// 私有函数声明
static void TOF200F_SendCommand(const uint8_t* cmd, uint8_t len);
static bool TOF200F_VerifyChecksum(uint8_t* data, uint8_t len);
static void TOF200F_ParseData(uint8_t* data);

/**
  * @brief  初始化TOF200F模块
  * @param  USARTx: 使用的串口
  * @param  baudrate: 波特率(默认115200)
  * @retval 无
  */
void TOF200F_Init(void)
{    
    // 初始化数据结构
    memset(&current_data, 0, sizeof(current_data));
    current_data.data_valid = false;
}

/**
  * @brief  开始测量
  * @param  mode: 测量模式(单次/连续)
  * @retval 成功返回true，失败返回false
  */
bool TOF200F_StartMeasurement(TOF200F_ModeTypeDef mode)
{
    if(TOF200F_USART == NULL) return false;
    
    if(mode == TOF200F_MODE_SINGLE)
    {
        TOF200F_SendCommand(TOF200F_START_SINGLE, sizeof(TOF200F_START_SINGLE));
    }
    else if(mode == TOF200F_MODE_CONTINUOUS)
    {
        TOF200F_SendCommand(TOF200F_START_CONTINUOUS, sizeof(TOF200F_START_CONTINUOUS));
    }
    
    return true;
}

/**
  * @brief  停止测量
  * @retval 成功返回true，失败返回false
  */
bool TOF200F_StopMeasurement(void)
{
    if(TOF200F_USART == NULL) return false;
    
    TOF200F_SendCommand(TOF200F_STOP, sizeof(TOF200F_STOP));
    return true;
}

/**
  * @brief  读取测量数据
  * @param  data: 数据存储结构体指针
  * @retval 有新数据返回true，无新数据返回false
  */
bool TOF200F_ReadData(TOF200F_DataTypedef* data)
{
    if(data_ready)
    {
        memcpy(data, &current_data, sizeof(TOF200F_DataTypedef));
        data_ready = false;
        return true;
    }
    return false;
}

/**
  * @brief  发送命令到TOF200F
  * @param  cmd: 命令数组指针
  * @param  len: 命令长度
  * @retval 无
  */
static void TOF200F_SendCommand(const uint8_t* cmd, uint8_t len)
{
    for(uint8_t i = 0; i < len; i++)
    {
        USART_SendData(TOF200F_USART, cmd[i]);
        while(USART_GetFlagStatus(TOF200F_USART, USART_FLAG_TC) == RESET);
    }
}

/**
  * @brief  校验数据校验和
  * @param  data: 数据指针
  * @param  len: 数据长度
  * @retval 校验成功返回true，失败返回false
  */
static bool TOF200F_VerifyChecksum(uint8_t* data, uint8_t len)
{
    uint8_t checksum = 0;
    
    // 计算校验和(除最后一个字节外的所有字节和)
    for(uint8_t i = 0; i < len - 1; i++)
    {
        checksum += data[i];
    }
    
    // 校验和取反加1
    checksum = ~checksum + 1;
    
    return (checksum == data[len - 1]);
}

/**
  * @brief  解析接收到的数据
  * @param  data: 数据指针
  * @retval 无
  */
static void TOF200F_ParseData(uint8_t* data)
{
    // 检查帧头(0x57)
    if(data[0] != 0x57) return;
    
    // TOF200F数据帧通常为9字节
    // 格式: 0x57 + 命令 + 数据 + 校验和
    if(TOF200F_VerifyChecksum(data, 9))
    {
        // 解析距离数据(小端模式)
        uint32_t raw_distance = (data[5] << 24) | (data[4] << 16) | (data[3] << 8) | data[2];
        
        current_data.distance_mm = (float)raw_distance;
        current_data.distance_cm = current_data.distance_mm / 10.0f;
        current_data.distance_m = current_data.distance_mm / 1000.0f;
        
        // 解析信号强度
        current_data.signal_strength = (data[7] << 8) | data[6];
        
        // 错误代码
        current_data.error_code = data[1];
        
        current_data.data_valid = true;
        data_ready = true;
    }
}

/**
  * @brief  串口中断处理函数(需要在主中断函数中调用)
  * @retval 无
  */
void TOF200F_UART_IRQHandler(void)
{
    if(USART_GetITStatus(TOF200F_USART, USART_IT_RXNE) != RESET)
    {
        uint8_t received_data = USART_ReceiveData(TOF200F_USART);
        
        // 检查帧头
        if(rx_index == 0 && received_data == 0x57)
        {
            rx_buffer[rx_index++] = received_data;
        }
        else if(rx_index > 0)
        {
            rx_buffer[rx_index++] = received_data;
            
            // 收到完整的一帧数据(9字节)
            if(rx_index >= 9)
            {
                TOF200F_ParseData(rx_buffer);
                rx_index = 0;
                memset(rx_buffer, 0, sizeof(rx_buffer));
            }
        }
        else
        {
            rx_index = 0; // 重置索引
        }
    }
}

