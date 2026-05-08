#ifndef MOVE_H
#define MOVE_H

#include "HeaderFiles.h"


/* 小车配置 */
#define left_head  4
#define left_tail  2
#define right_head 3
#define right_tail 1


/* 小车参数 */
#define speed_cof   0.0032	//移动时间参数 越小越远
#define dis_cof	  1		//移动距离参数

/* 四轮差速结构体 */
struct move{  
float tar;  //目标速度
float real; //实际速度
float diff; //速度差
};

extern struct move speed,angle_speed;
extern int TarAngle;
extern float TarPos;
extern bool is_moving;
extern TickType_t t_move_start;
extern TickType_t move_delay_ticks;

extern float angle_fix;	//偏航角修正


void DiffX4_Wheel_Speed_Model_Config(float Velocity, float Palstance);
void XuanZhuan(FlagStatus dir, uint8_t angle);
void Move_Updata(void);
void Rotate_Updata(void);
void MovePos(void);
void MoveOn(float cm, bool dir);

void Touch_Init(void);
#endif

