#include "motor.h"
#include "encoder.h"
#include "pid.h"
#include "tim.h"

motor_info_t motor_L;
motor_info_t motor_R;

void motor_tick()
{
    static int count = 0;
    count++;
    if (count >= 10) // 每10ms更新一次编码器数据和速度角度计算
    {
        count = 0;
//    encoder_tick(&motor_L);
//    encoder_tick(&motor_R);
    encoder_update(&motor_L.encoder);
    encoder_update(&motor_R.encoder);
	motor_L.speed = motor_L.encoder.count_diff; // 10ms周期有多少脉冲
    motor_L.angel = motor_L.encoder.count_total * 360.0 / 1456.0; // 1456脉冲每转,单位转
	motor_R.speed = motor_R.encoder.count_diff * 1000.0 / 1.0; // 1ms周期有多少脉冲
    motor_R.angel = motor_R.encoder.count_total * 360.0 / 1456.0; // 1456脉冲每转,单位转
    motor_L.speed_pid.get = motor_L.speed;
    motor_R.speed_pid.get = motor_R.speed;
//    pid_calc(&motor_L.speed_pid, motor_L.speed_pid.get, motor_L.speed_pid.set);
//    pid_calc(&motor_R.speed_pid, motor_R.speed_pid.get, motor_R.speed_pid.set);
	PID_PROCESS_Double(&motor_L.angel_pid,&motor_L.speed_pid,90,motor_L.angel,motor_L.speed);
    motor_speed_set(motor_L.speed_pid.out, motor_R.speed_pid.out);
    }
}

void motor_speed_set(int32_t L_speed, int32_t R_speed)
{
    if(L_speed > 0)
    {
        HAL_GPIO_WritePin(GPIOE, GPIO_PIN_10, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOE, GPIO_PIN_8, GPIO_PIN_RESET);
		__HAL_TIM_SET_COMPARE(&htim9,TIM_CHANNEL_1,L_speed);
    }
    else if(L_speed == 0)
    {
        HAL_GPIO_WritePin(GPIOE, GPIO_PIN_10, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOE, GPIO_PIN_8, GPIO_PIN_SET);
    }
    else
    {
        HAL_GPIO_WritePin(GPIOE, GPIO_PIN_10, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOE, GPIO_PIN_8, GPIO_PIN_SET);
		__HAL_TIM_SET_COMPARE(&htim9,TIM_CHANNEL_1,-L_speed);
    }
    
    if(R_speed > 0)
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_5, GPIO_PIN_RESET);
		__HAL_TIM_SET_COMPARE(&htim9,TIM_CHANNEL_2,R_speed);
    }
    else if(R_speed == 0)
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_5, GPIO_PIN_SET);
    }
    else if(R_speed < 0)
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_5, GPIO_PIN_SET);
		__HAL_TIM_SET_COMPARE(&htim9,TIM_CHANNEL_2,-R_speed);
    }
}

void motor_angel_set(motor_info_t *motor, float angel)
{
    motor->angel_pid.set = angel;
}
