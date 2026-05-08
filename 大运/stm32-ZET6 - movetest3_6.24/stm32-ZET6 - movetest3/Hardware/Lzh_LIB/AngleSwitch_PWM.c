#include "Serial.h"
#include "math.h"

/*
这部分是一号舵机的PWM获取代码
*/

/*区间(0,30]的拟合公式 PWM= 12.11*angle + 500.17*/
float Range1_Get_PWM(float angel) {
	float PWM;
	PWM = 12.11 * angel + 500.17;
	return PWM;
}

/*区间(30,60]的拟合公式 PWM= 0.02*angle*angle + 9.00*angle +566.29*/

float Range2_Get_PWM(float angel) {
	float PWM;
	PWM = 0.02 *angel*angel+ 9.00 * angel + 566.29;
	return PWM;
}

/*区间(60,90]的拟合公式 PWM = 0.11 * angel* angel - 6.01 * angel + 1120.99*/


float Range3_Get_PWM(float angel) {
	float PWM;
	PWM = 0.11 * angel* angel - 6.01 * angel + 1120.99;
	return PWM;
}
float Get_PWM(float angel) {
	float PWM = 0;
	if (angel <= 30) {
		PWM = Range1_Get_PWM(angel);
	}
	else if (angel > 30 && angel <= 60) {
		PWM = Range2_Get_PWM(angel);
	}
	else if (angel > 60) {
		PWM = Range3_Get_PWM(angel);
	}
	return PWM;
}
/*将float类型的PWM换算成两个uint8_t的形式*/
void Get_uint8_PWM(float PWM,uint8_t *HighByte,uint8_t *LowByte){

	int PWM_int=(int)PWM;
	*HighByte=PWM_int>>8;
	*LowByte=PWM_int&0xFF;
}

/*********************************************************************/