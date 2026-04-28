#ifndef __motor_h_
#define __motor_h_

#include "pid.h"
#include "encoder.h"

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
}motor_info_t ;

void motor_speed_set(float L_speed, float R_speed);


#endif
