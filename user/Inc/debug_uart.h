/**
  ******************************************************************************
  * @file           : debug_uart.h
  * @brief          : 调试串口功能接口头文件
  * @author         : 用户
  * @date           : 2026-01-23
  * @version        : V1.0
  ******************************************************************************
  * @attention
  *
  * 本文件提供调试串口的核心接口, 支持 VOFA+ 上位机二进制格式数据发送,
  * 用于波形绘图, 适配 STM32 HAL 库。
  *
  * 1. 使用前需确保已初始化对应的 UART 外设, 如 huart6, 并配置正确波特率;
  * 2. VOFA+ 格式需配合上位机 FireWater 协议使用;
  * 3. 发送通道数不要超过临时缓冲区容量, 避免缓冲区溢出。
  *
  ******************************************************************************
  */

#ifndef __DEBUG_UART_H
#define __DEBUG_UART_H

// 在此替换串口函数头文件路径, 只保留实际使用的一个路径即可
#include "usart.h"

#include <stdio.h>
#include "stdint.h"
#include <string.h>
#include <stdarg.h>

void Vofa_JustFloat(float *_data, uint8_t _num);
int my_printf(UART_HandleTypeDef *huart, const char *format, ...);
#endif /* __DEBUG_UART_H */
