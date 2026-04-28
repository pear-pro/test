#include "encoder.h"
#include <stdint.h>

#define PI 3.1415926

Counter_t encoder_L = 0;
Counter_t encoder_R = 0;

void encoder_tick(Counter_t *enc)
{
  enc->count_now = HAL_TIM_ReadCounter(enc->htim);
  enc->count_diff = enc->count_now - enc->count_last;
  enc->count_total +=  enc->count_diff;
  enc->count_last = enc->count_now;
}
