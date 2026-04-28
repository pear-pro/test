#ifndef MATH_UTILS_H
#define MATH_UTILS_H

// 浮点型极小值, 用于判断差值是否接近零, 避免除零错误
#define FLOAT_EPSILON 1e-6f

/**
 * @brief  最大限幅函数, 限制上限
 * @param  value: 需要限幅的输入值
 * @param  max_limit: 最大限制阈值
 * @retval 如果 value 超过 max_limit, 返回 max_limit; 否则返回原值
 */
float clamp_max(float value, float max_limit);

/**
 * @brief  最小限幅函数, 限制下限
 * @param  value: 需要限幅的输入值
 * @param  min_limit: 最小限制阈值
 * @retval 如果 value 低于 min_limit, 返回 min_limit; 否则返回原值
 */
float clamp_min(float value, float min_limit);

/**
 * @brief  数据归一化函数, 映射到 [0, 1] 区间
 * @param  value: 需要归一化的输入值
 * @param  data_min: 原始数据区间下限
 * @param  data_max: 原始数据区间上限
 * @retval 归一化结果; 如果 data_min 等于 data_max, 返回 0.0f 避免除零
 */
float normalize(float value, float data_min, float data_max);

/**
 * @brief  数据区间映射函数, 支持任意正负目标区间
 * @param  value: 需要映射的输入值
 * @param  src_min: 原始数据区间下限
 * @param  src_max: 原始数据区间上限
 * @param  dst_min: 目标区间下限
 * @param  dst_max: 目标区间上限
 * @retval 映射到目标区间的结果; 如果 src_min 等于 src_max, 返回 0.0f
 */
float normalize_to_range(float value, float src_min, float src_max, float dst_min, float dst_max);

/**
 * @brief  整型绝对值函数
 * @param  num: 输入整型数值
 * @retval 输入数值的绝对值
 */
int abs_int(int num);

/**
 * @brief  浮点型绝对值函数, 适配 STM32, 无需依赖 math.h 的 fabsf
 * @param  value: 输入浮点型数值
 * @retval 输入数值的绝对值
 */
float abs_float(float value);

/**
  * @brief  将浮点数映射为指定 bit 位数的无符号整数
  * @param  x_float: 待转换的浮点数
  * @param  x_min:   浮点数最小值, 对应整数 0
  * @param  x_max:   浮点数最大值, 对应整数最大值
  * @param  bits:    目标整数位数, 如 8 位对应 255, 16 位对应 65535
  * @retval 转换后的无符号整数
  */
int float_to_uint(float x_float, float x_min, float x_max, int bits);

/**
  * @brief  将指定 bit 位数的无符号整数还原为浮点数
  * @param  x_int: 待转换的无符号整数
  * @param  x_min: 浮点数最小值, 对应整数 0
  * @param  x_max: 浮点数最大值, 对应整数最大值
  * @param  bits:  整数位数
  * @retval 转换后的浮点数
  */
float uint_to_float(int x_int, float x_min, float x_max, int bits);

/**
 * @brief  一阶低通滤波
 * @param  input: 当前输入值
 * @param  output_last: 上一次输出值
 * @param  alpha: 滤波系数, 范围通常为 0 到 1
 * @retval 滤波后的输出值
 */
float low_pass(float input, float output_last, float alpha);

#endif /* MATH_UTILS_H */
