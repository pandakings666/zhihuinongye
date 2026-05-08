#include "UpperCP.h"
#include "Serial.h"
#include "Move.h"
#include <math.h>

void UpperCP_RX(void) 
{ 
	/*接收数据包*/
	if(Serial2_GetRxFlag() == 1)
	{ 
		
		/*解析数据包*/
		//速度
		if(cmd_RxPacket[0] == 0x01)
		{
		  cmd_RxPacket[0] = 0;//只执行一次则加上此句
		  if(cmd_RxPacket[1] == 0x01)//方向为正
		  {
			  speed.tar = cmd_RxPacket[2];
			  speed.diff = (speed.tar - speed.real)/8;
		  }
		  if(cmd_RxPacket[1] == 0x00)//方向为负
		  {
			speed.tar = -cmd_RxPacket[2];
			speed.diff = (speed.tar - speed.real)/8;
		  }
		}
		//角速度
		else if(cmd_RxPacket[0] == 0x02)
		{
		  cmd_RxPacket[0] = 0;
		  if(cmd_RxPacket[1] == 0x01)//右转
		  {
			angle_speed.tar = cmd_RxPacket[2];
			angle_speed.diff = (angle_speed.tar - angle_speed.real)/8;
		  }
		  if(cmd_RxPacket[1] == 0x00)//左转
		  {
			angle_speed.tar = -cmd_RxPacket[2];
			angle_speed.diff = (angle_speed.tar - angle_speed.real)/8;
		  }
		}
		//原地旋转
		else if(cmd_RxPacket[0] == 0x03)
		{
		  
		  if(cmd_RxPacket[1] == 0x01)//相对旋转
		  {
			
		  }
		  if(cmd_RxPacket[1] == 0x00)//绝对旋转
		  {
			//present_yaw = cmd_RxPacket[2];
			double Angle_Difference;  //定义角度误差
			
			Angle_Difference = cmd_RxPacket[2] - 0;//(float)JY901.stcAngle.Angle[2]/32768*180;

			if (fabs(Angle_Difference)<0.1)  //死区设置
			{
			  speed.tar = 0;
			  speed.diff = (speed.tar - speed.real);
			  angle_speed.tar = 0;
			  angle_speed.diff = (angle_speed.tar - angle_speed.real);
			}
			else
			{
			  error=cmd_RxPacket[2]-0;//(float)JY901.stcAngle.Angle[2]/32768*180;

			  if(fabs(error) < 10)
			  {
				ErrorInt += error;
			  }

			  SpeedOut = kp_A2 * error  + kd_A2 * (error - last_error)
			  + ki_A2 * ErrorInt;

			  if (SpeedOut > 3) 
			  SpeedOut = 3;
			  if (SpeedOut < -3) 
			  SpeedOut = -3;

			  last_error=error;

			  speed.tar = 0;
			  speed.diff = (speed.tar - speed.real);
			  angle_speed.tar = SpeedOut;
			  angle_speed.diff = (angle_speed.tar - angle_speed.real);
			}//cmd_RxPacket2
		  }//cmd_RxPacket1
		}//cmd_RxPacket0
	}
}



