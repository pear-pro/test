#include "Initialize.h"
#include "pid.h"
#include "motor.h"
#include "encoder.h"
#include "Includes.h"

void Initialize(void)
{
  HAL_TIM_PWM_Start(&htim9, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim9, TIM_CHANNEL_2);
  HAL_TIM_Base_Start(&htim6);

  motor_L.htim = htim9;
  motor_R.htim = htim9;

  pid_init(&motor_L.speed_pid, 0.5, 0.0, 0.0, 100,100);
  pid_init(&motor_R.speed_pid, 0.5, 0.0, 0.0, 100,100);
  pid_init(&motor_L.angel_pid, 0.5, 0.0, 0.0, 100,100);
  pid_init(&motor_R.angel_pid, 0.5, 0.0, 0.0, 100,100);

  
}
