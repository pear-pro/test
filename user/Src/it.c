#include "Includes.h"

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM6) {
        encoder_tick(&encoder_L);
        encoder_tick(&encoder_R);
    }

}
