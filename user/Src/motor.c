#include "motor.h"
#include "encoder.h"

motor_info_t motor_L;
motor_info_t motor_R;


void motor_speed_set(float L_speed, float R_speed)
{
    if(L_speed > 0)
    {
        HAL_GPIO_WritePin(GPIOE, GPIO_PIN_10, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOE, GPIO_PIN_8, GPIO_PIN_RESET);
        TIM5->CCR1 = L_speed;
    }
    else if(L_speed == 0)
    {
        HAL_GPIO_WritePin(GPIOE, GPIO_PIN_10, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOE, GPIO_PIN_8, GPIO_PIN_SET);
    }
    else if(L_speed < 0)
    {
        HAL_GPIO_WritePin(GPIOE, GPIO_PIN_10, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOE, GPIO_PIN_8, GPIO_PIN_SET);
        TIM5->CCR1 = -L_speed;   
    }
    
    if(R_speed > 0)
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOC, GPIO_PIN_5, GPIO_PIN_RESET);
        TIM5->CCR2 = R_speed;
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
        TIM5->CCR2 = -R_speed;
    }
}

void motor_angel_set(motor_info_t *motor, float angel)
{
    motor->angel_pid.set = angel;
}
