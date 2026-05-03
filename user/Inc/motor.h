#ifndef __motor_h_
#define __motor_h_

#include "encoder.h"
#include "pid.h"

typedef struct{
    pid_t               speed_pid;
    pid_t               angel_pid;
    
    double			    Target;//目标角度
	uint16_t 			lastRead;//上一次读取值
	uint16_t 			currentRead;//当前读取值
    int32_t             totalangel;
    float				out;//输出占空比

    Counter_t           encoder;
    float               speed;
    float               angel;

    TIM_HandleTypeDef     htim;
}motor_info_t;

void motor_tick();
void motor_speed_set(int32_t L_speed, int32_t R_speed);


#endif
