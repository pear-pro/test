#include "encoder.h"
#include <stdint.h>
#include "motor.h"

#define PI 3.1415926


void encoder_update(Counter_t *enc)
{
    // 1. 读取硬件计数器的无符号16位值
    enc->count_now = (uint16_t)__HAL_TIM_GET_COUNTER(enc->htim);

    // 2. 计算差值（无符号减无符号，先算差值）
    int32_t diff_temp = (int32_t)enc->count_now - (int32_t)enc->count_last;

    // 3. 16位溢出修正（关键！）
    if (diff_temp > 32768) {
        diff_temp -= 65536;
    } else if (diff_temp < -32768) {
        diff_temp += 65536;
    }

    // 4. 把修正后的差值存到count_diff（有符号，带方向）
    enc->count_diff = (int16_t)diff_temp;

    // 5. 累加总计数（这里就不会乱了）
    enc->count_total += enc->count_diff;

    // 6. 更新上一次的值
    enc->count_last = enc->count_now;


//    // =============================================
//    // 【在这里直接判断正反转！】
//    // =============================================
//    if (enc->count_diff > 0) {
//        enc->dir = 1;   // 正转
//    }
//    else if (enc->count_diff < 0) {
//        enc->dir = -1;  // 反转
//    }
//    else {
//        enc->dir = 0;   // 静止
//    }
}
