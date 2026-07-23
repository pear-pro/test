#include "debug_uart.h"
#include "usart.h"
 
/*...........示例..............
    float f3[3]={88.77,0.66,55.44};
    Vofa_JustFloat(f3, 3);
        ...........示例..............*/

void Vofa_JustFloat(float *_data, uint8_t _num)
{
    uint8_t tempData[100];
    uint8_t temp_end[4] = {0, 0, 0x80, 0x7F};
    float temp_copy[_num];

    memcpy(&temp_copy, _data, sizeof(float) * _num);

    memcpy(tempData, (uint8_t *)&temp_copy, sizeof(temp_copy));
    memcpy(&tempData[_num * 4], &temp_end[0], 4);

    //....在�?�替�?串口发送函�?...........
    HAL_UART_Transmit_DMA(&huart3, tempData, (_num + 1) * 4);
    //......................................
}

int my_printf(UART_HandleTypeDef *huart, const char *format, ...)
{
    char buffer[512];
    int retval;
    va_list local_argv;

    va_start(local_argv, format);
    retval = vsnprintf(buffer, sizeof(buffer), format, local_argv);
    va_end(local_argv);

    HAL_UART_Transmit(huart, (uint8_t *)buffer, retval, HAL_MAX_DELAY);
    return retval;
}