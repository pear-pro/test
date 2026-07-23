#include "Initialize.h"
#include "pid.h"
#include "motor.h"
#include "encoder.h"
#include "Includes.h"

void Initialize(void)
{
  motor_L.encoder.htim = &htim5;
  motor_R.encoder.htim = &htim8;
	LED_Init(&laster_led);
	HAL_TIM_Encoder_Start(&htim5,TIM_CHANNEL_ALL);

  pid_init(&motor_L.speed_pid, 3.0, 0.2, 0.0, 100,100);
  pid_init(&motor_R.speed_pid, 3.0, 0.2, 0.0, 100,100);
  pid_init(&motor_L.angel_pid, 0.4, 0, 0, 200,200);
	motor_L.angel_pid.output_deadband = 20;
  pid_init(&motor_R.angel_pid, 0.5, 0.0, 0.0, 100,100);

  
}
