#include "pid.h"
#include <math.h>
#include <stdint.h>

#define POSITION_PID 1 // 位置式 PID
#define DELTA_PID 2    // 增量式 PID
#define PID_MODE 1

/**
 * @brief 将浮点数限制在指定的绝对值范围内
 *
 * @param x 指向要限制的浮点数的指针
 * @param limit 限制的绝对值边界
 *
 * @note 此函数会修改 *x 的值, 使其保持在 [-limit, limit] 范围内
 */
static void abs_limit(float *x, int32_t limit)
{
	/* 如果值超过正边界, 则设置为正边界值 */
	if (*x > limit)
		*x = limit;
	/* 如果值超过负边界, 则设置为负边界值 */
	if (*x < -limit)
		*x = -limit;
}

/**
 * @brief 初始化 PID 控制器参数
 * @param pid 指向 PID 控制器结构体的指针
 * @param p 比例系数
 * @param i 积分系数
 * @param d 微分系数
 * @param max_out 输出最大值限制
 * @param integral_limit 积分限幅值
 */
void pid_init(pid_t *pid, float p, float i, float d, int32_t max_out, int32_t integral_limit)
{
	/* 设置 PID 控制器的基本参数 */
	pid->kp = p;
	pid->ki = i;
	pid->kd = d;
	pid->maxout = max_out;
	pid->integral_limit = integral_limit;

	/* 设置输出死区为 5 */
	pid->output_deadband = 5;
}

/**
 * @brief 重置 PID 控制器参数
 * @param pid 指向 PID 控制器结构体的指针
 * @param p 比例系数
 * @param i 积分系数
 * @param d 微分系数
 * @return 无返回值
 *
 * 该函数用于初始化或重置 PID 控制器的参数, 将 PID 系数和输出值清零
 */
void pid_reset(pid_t *pid, float p, float i, float d)
{
	/* 设置 PID 三个参数 */
	pid->kp = p;
	pid->ki = i;
	pid->kd = d;

	/* 初始化 PID 各项输出为 0 */
	pid->pout = 0;
	pid->iout = 0;
	pid->dout = 0;
	pid->out = 0;
}

/**
 * PID 控制器计算函数
 * 根据当前值和设定值计算 PID 输出
 *
 * @param pid PID 控制器结构体指针, 包含 PID 参数和状态信息
 * @param get 当前反馈值, 即实际测量值
 * @param set 目标设定值
 * @return PID 控制器输出值, 如果在死区范围内则返回 0
 */
float pid_calc(pid_t *pid, float get, float set)
{
	// 更新当前值和设定值
	pid->get = get;
	pid->set = set;
	// 计算当前误差值
	pid->error[NOW_ERR] = set - get;

#if (PID_MODE == POSITION_PID)
	// 位置式 PID 计算
	pid->pout = pid->kp * pid->error[NOW_ERR];                         // 比例项计算
	pid->iout += pid->ki * pid->error[NOW_ERR];                        // 积分项累加计算
	pid->dout = pid->kd * (pid->error[NOW_ERR] - pid->error[LAST_ERR]); // 微分项计算

	abs_limit(&(pid->iout), pid->integral_limit); // 积分项限幅
	pid->out = pid->pout + pid->iout + pid->dout; // PID 输出合成
	abs_limit(&(pid->out), pid->maxout);          // 输出值限幅
#elif (PID_MODE == DELTA_PID)
	// 增量式 PID 计算
	pid->pout = pid->kp * (pid->error[NOW_ERR] - pid->error[LAST_ERR]);                       // 比例项计算
	pid->iout = pid->ki * pid->error[NOW_ERR];                                                // 积分项计算
	pid->dout = pid->kd * (pid->error[NOW_ERR] * pid->error[LAST_ERR] + pid->error[LLAST_ERR]); // 微分项计算

	pid->out += pid->pout + pid->iout + pid->dout; // 增量式输出累加
	abs_limit(&(pid->out), pid->maxout);           // 输出值限幅
#endif

	// 更新历史误差值, 用于下次计算
	pid->error[LLAST_ERR] = pid->error[LAST_ERR];
	pid->error[LAST_ERR] = pid->error[NOW_ERR];

	// 死区处理: 如果输出值在死区范围内则返回 0
	if ((pid->output_deadband != 0) && (fabs(pid->out) < pid->output_deadband))
		return 0;
	else
		return pid->out;
}

/**
 * @brief PID 结构体初始化函数
 * @param pid 指向 PID 结构体的指针
 * @param p 比例系数
 * @param i 积分系数
 * @param d 微分系数
 * @param max_out 输出值上限
 * @param integral_limit 积分限幅值
 * @param init_status 初始化状态标识, 决定初始化方式
 * @return 无返回值
 *
 * 该函数根据初始化状态标识来初始化 PID 控制器, 支持两种初始化模式:
 * 1. 正常初始化模式: 同时初始化和复位 PID 参数
 * 2. 调试初始化模式: 仅初始化 PID 参数
 */
void PID_Struct_Init(pid_t *pid, float p, float i, float d, int32_t max_out, int32_t integral_limit, INIT_STATUS init_status)
{
	/* 正常初始化模式 */
	if (init_status == INIT)
	{
		pid->f_pid_init = pid_init;
		pid->f_pid_reset = pid_reset;

		pid->f_pid_init(pid, p, i, d, max_out, integral_limit);
		pid->f_pid_reset(pid, p, i, d);
	}
	else
	{
		/* 调试初始化模式 */
		pid->f_pid_init = pid_init;
		pid->f_pid_init(pid, p, i, d, max_out, integral_limit);
	}
}

int16_t PID_PROCESS_Double(pid_t *pid_Angle, pid_t *pid_speed, float target, float Angle_get, float speed_get)
{
	// 外环角度 PID
	pid_Angle->pid_calc(pid_Angle, Angle_get, target);

	// 内环速度 PID
	pid_speed->pid_calc(pid_speed, speed_get, pid_Angle->out);
	return pid_speed->out;
}
