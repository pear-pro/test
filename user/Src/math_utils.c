#include "math_utils.h"

// 最大限幅函数
float clamp_max(float value, float max_limit) {
    return (value > max_limit) ? max_limit : value;
}

// 最小限幅函数
float clamp_min(float value, float min_limit) {
    return (value < min_limit) ? min_limit : value;
}

// 归一化到 [0, 1] 区间
float normalize(float value, float data_min, float data_max) {
    // 判断区间宽度, 避免除零错误
    if ((data_max - data_min) < FLOAT_EPSILON && (data_min - data_max) < FLOAT_EPSILON) {
        return 0.0f;
    }
    // 映射到 [0, 1]
    return (value - data_min) / (data_max - data_min);
}

// 映射到任意正负目标区间
float normalize_to_range(float value, float src_min, float src_max, float dst_min, float dst_max) {
    // 先做除零保护, 避免原始区间上下限相等导致异常
    if ((src_max - src_min) < FLOAT_EPSILON && (src_min - src_max) < FLOAT_EPSILON) {
        return 0.0f;
    }

    // 先将原始数据归一化到 [0, 1] 区间
    float norm_0_to_1 = (value - src_min) / (src_max - src_min);
    // 再将 [0, 1] 区间映射到目标区间 [dst_min, dst_max]
    return dst_min + norm_0_to_1 * (dst_max - dst_min);
}

// 整型绝对值函数
int abs_int(int num) {
    return (num < 0) ? -num : num;
}

// 浮点型绝对值函数, 无需依赖 math.h, 适配 STM32
float abs_float(float value) {
    return (value < 0.0f) ? -value : value;
}

int float_to_uint(float x_float, float x_min, float x_max, int bits)
{
    /* 按给定范围和位数将浮点数转换为无符号整数 */
    float span = x_max - x_min;
    float offset = x_min;
    return (int) ((x_float-offset)*((float)((1<<bits)-1))/span);
}

float uint_to_float(int x_int, float x_min, float x_max, int bits)
{
    /* 按给定范围和位数将无符号整数还原为浮点数 */
    float span = x_max - x_min;
    float offset = x_min;
    return ((float)x_int)*span/((float)((1<<bits)-1)) + offset;
}

// 一阶低通滤波
float low_pass(float input, float output_last, float alpha)
{
    return output_last + alpha * (input - output_last);
}