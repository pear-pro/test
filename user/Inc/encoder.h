#ifndef __encoder_h__
#define __encoder_h__

#include "main.h"
#include "tim.h"

typedef struct
{
	uint32_t count_now;			//编码器当前计数
	uint32_t count_last;		//编码器上次计数
	int64_t  count_increment;	//编码器两帧增量计数,+表示正转
	int64_t  count_total;		//编码器总计数
    int16_t  count_diff;		//编码器两帧差值计数

    TIM_HandleTypeDef *htim;
}Counter_t;

void encoder_tick(Counter_t *counter);

extern Counter_t encoder_L;
extern Counter_t encoder_R;

#endif
