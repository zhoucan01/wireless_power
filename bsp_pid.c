/*
 * _______________#########_______________________ 
 * ______________############_____________________ 
 * ______________#############____________________ 
 * _____________##__###########___________________ 
 * ____________###__######_#####__________________ 
 * ____________###_#######___####_________________ 
 * ___________###__##########_####________________ 
 * __________####__###########_####_______________ 
 * ________#####___###########__#####_____________ 
 * _______######___###_########___#####___________ 
 * _______#####___###___########___######_________ 
 * ______######___###__###########___######_______ 
 * _____######___####_##############__######______ 
 * ____#######__#####################_#######_____ 
 * ____#######__##############################____ 
 * ___#######__######_#################_#######___ 
 * ___#######__######_######_#########___######___ 
 * ___#######____##__######___######_____######___ 
 * ___#######________######____#####_____#####____ 
 * ____######________#####_____#####_____####_____ 
 * _____#####________####______#####_____###______ 
 * ______#####______;###________###______#________ 
 * ________##_______####________####______________ 
 */
/*
 *   佛曰:  
 *        写字楼里写字间，写字间里程序员；  
 *        程序人员写程序，又拿程序换酒钱。  
 *        酒醒只在网上坐，酒醉还来网下眠；  
 *        酒醉酒醒日复日，网上网下年复年。  
 *        但愿老死电脑间，不愿鞠躬老板前；  
 *        奔驰宝马贵者趣，公交自行程序员。  
 *        别人笑我忒疯癫，我笑自己命太贱；  
 *        不见满街漂亮妹，哪个归得程序员？
 */

#include "bsp_pid.h"

// void pid_init(pid_struct_t *pid,
//               float kp,
//               float ki,
//               float kd,
//               float i_max,
//               float out_max)
// {
//   pid->kp      = kp;
//   pid->ki      = ki;
//   pid->kd      = kd;
//   pid->i_max   = i_max;
//   pid->out_max = out_max;
// }

// static void abs_limit(float *a, float ABS_MAX)
// {
// 	if (*a > ABS_MAX)
// 		*a = ABS_MAX;
// 	if (*a < -ABS_MAX)
// 		*a = -ABS_MAX;
// }

// float pid_calc(pid_struct_t *pid, float get, float set)
// {
// 	pid->get = get;
// 	pid->set = set;
// 	pid->err[NOW] = set - get;

// 	pid->p_out = pid->kp * pid->err[NOW];
// 	pid->i_out += pid->ki * pid->err[NOW];
// 	pid->d_out = pid->kd * (pid->err[NOW] - pid->err[LAST]);

// 	abs_limit(&(pid->i_out), pid->i_max);
// 	pid->output = pid->p_out + pid->i_out + pid->d_out;
// 	abs_limit(&(pid->output), pid->out_max);

// 	pid->err[LAST] = pid->err[NOW];

// 	return pid->output;
// }


// void pid_clc( pid_struct_t	*pid)
// {
// 	pid->err[0] = pid->err[1] = 0.0f;
//    // pid->Dbuf[0] = pid->Dbuf[1] = pid->Dbuf[2] = 0.0f;
//     pid->output = pid->p_out = pid->i_out = pid->d_out = 0.0f;
//     pid->fdb = pid->set = 0.0f;
// }



#define LimitMax(input, max)   \
    {                          \
        if (input > max)       \
        {                      \
            input = max;       \
        }                      \
        else if (input < -max) \
        {                      \
            input = -max;      \
        }                      \
    }

// /**
//   * @brief          pid struct data init
//   * @param[out]     pid: PID struct data point
//   * @param[in]      mode: PID_POSITION: normal pid
//   *                 PID_DELTA: delta pid
//   * @param[in]      PID: 0: kp, 1: ki, 2:kd
//   * @param[in]      max_out: pid max out
//   * @param[in]      max_iout: pid max iout
//   * @retval         none
//   */
// /**
//   * @brief          pid struct data init
//   * @param[out]     pid: PID结构数据指针
//   * @param[in]      mode: PID_POSITION:普通PID
//   *                 PID_DELTA: 差分PID
//   * @param[in]      PID: 0: kp, 1: ki, 2:kd
//   * @param[in]      max_out: pid最大输出
//   * @param[in]      max_iout: pid最大积分输出
//   * @retval         none
//   */
void PID_init(pid_type_def *pid, unsigned char mode, const float p, const float i, const float d, float max_out, float max_iout,
              float min_out, float min_iout) {
    if (pid == 0) {
        return;
    }
    pid->mode = mode;
    pid->Kp = p;
    pid->Ki = i;
    pid->Kd = d;
    pid->max_out = max_out;
    pid->max_iout = max_iout;
    pid->min_out = min_out;
    pid->min_iout = min_iout;
    pid->Dbuf[0] = pid->Dbuf[1] = pid->Dbuf[2] = 0.0f;
    pid->error[0] = pid->error[1] = pid->error[2] = pid->Pout = pid->Iout = pid->Dout = pid->out = 0.0f;
}

/**
  * @brief          pid calculate 
  * @param[out]     pid: PID struct data point
  * @param[in]      ref: feedback data 
  * @param[in]      set: set point
  * @retval         pid out
  */
/**
  * @brief          pid计算
  * @param[out]     pid: PID结构数据指针
  * @param[in]      ref: 反馈数据
  * @param[in]      set: 设定值
  * @retval         pid输出
  */
float PID_calc(pid_type_def *pid, float ref, float set) {
    if (pid == 0) {
        return 0.0f;
    }

    pid->error[2] = pid->error[1];
    pid->error[1] = pid->error[0];
    pid->set = set;
    pid->fdb = ref;
    pid->error[0] = set - ref;
    if (pid->mode == PID_POSITION) {
        pid->Pout = pid->Kp * pid->error[0];
        pid->Iout += pid->Ki * pid->error[0];
        pid->Dbuf[2] = pid->Dbuf[1];
        pid->Dbuf[1] = pid->Dbuf[0];
        pid->Dbuf[0] = (pid->error[0] - pid->error[1]);
        pid->Dout = pid->Kd * pid->Dbuf[0];
        LimitMax(pid->Iout, pid->max_iout);
        pid->out = pid->Pout + pid->Iout + pid->Dout;
        LimitMax(pid->out, pid->max_out);
    } else if (pid->mode == PID_DELTA) {
        pid->Pout = pid->Kp * (pid->error[0] - pid->error[1]);
        pid->Iout = pid->Ki * pid->error[0];
        pid->Dbuf[2] = pid->Dbuf[1];
        pid->Dbuf[1] = pid->Dbuf[0];
        pid->Dbuf[0] = (pid->error[0] - 2.0f * pid->error[1] + pid->error[2]);
        pid->Dout = pid->Kd * pid->Dbuf[0];
        pid->out += pid->Pout + pid->Iout + pid->Dout;
        LimitMax(pid->out, pid->max_out);
    }
    return pid->out;
}

/**
  * @brief          pid out clear
  * @param[out]     pid: PID struct data point
  * @retval         none
  */
/**
  * @brief          pid 输出清除
  * @param[out]     pid: PID结构数据指针
  * @retval         none
  */
void bsp_PID_clear(pid_type_def *pid)
{
    if (pid == NULL)
    {
        return;
    }

    pid->error[0] = pid->error[1] = pid->error[2] = 0.0f;
    pid->Dbuf[0] = pid->Dbuf[1] = pid->Dbuf[2] = 0.0f;
    pid->out = pid->Pout = pid->Iout = pid->Dout = 0.0f;
    pid->fdb = pid->set = 0.0f;
}


