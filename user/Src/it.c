#include "Includes.h"

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM6) {
		
//  motor_speed_set(50,50);
		motor_tick();
//        encoder_tick(&encoder_L);
//        encoder_tick(&encoder_R);
    }

}
