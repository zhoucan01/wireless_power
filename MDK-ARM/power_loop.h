#ifndef __POWER_LOOP_H
#define __POWER_LOOP_H

#include "bsp_pid.h"
#include "struct_typedef.h"
/*PWM相关*/
#define shift_duty 0.93f                                    //最大占空比
#define shift_duty_2 2 * shift_duty                         //最大占空比 * 2
#define MAX_PWM_CMP (uint32_t)(shift_duty * 1000)           //PWM最大比较值
#define MIN_PWM_CMP (uint32_t)((1 - shift_duty) * 1000)     //PWM最小比较值
#define DP_PWM_PER 1000                                     //定时器HRTIM周期
#define max_volt_ratio 1.2f                                 //最大电压比值
#define min_volt_ratio 0.1f                                 //最小电压比值

typedef struct 
{
    float bat_v;                                             //输入电压
    float bat_c;                                             //输入电流
    float bat_p;                                             //输入功率
    float cha_v;                                            //输出电压
    float cha_c;                                            //输出电流
    float cha_p;                                            //输出功率
    float dcdc_v;                                           //DCDC电压
    float dcdc_c;                                           //DCDC电流
    float dcdc_p;                                           //DCDC功率
    float cap_v;                                            //电容电压
    float cap_c;                                            //电容电流
    float cap_p;                                            //电容功率
    float wire_v;                                           //线网电压
    float wire_c;                                          //线网电流
    float wire_p;                                           //线网功率
}power_t;

typedef struct power
{
    pid_type_def pid_power,pid_curr,pid_volt,pid_wireless_power,pid_wireless_curr,pid_wireless_volt;
    float power_set;                                        //设定电池输入功率
	  float rx_power_set;                                     // can通信接收功率
    float wireless_power_set;                               //无线充电设定功率
    float dcdc_power;                                       //dcdc充放电设定功率
    float dcdc_curr;                                        //dcdc充放电设定电流
    float dcdc_max_curr;                                    //dcdc最大电流
    float cap_v_max;                                        //电容最大电压
    float cap_max_curr;                                     //电容最大电流
    float vloop_ratio;                                      //电压环输出
    float cloop_ratio;                                      //电流环输出
    float volt_ratio;                                       //最终输出电压比值 (Vout / Vin)  
}control_t;

enum CAP_MODE
{
  CAP_IN = 0,
  CAP_OUT,
  CAP_DIE,
};

enum LOOP_MODE
{
  LOOP_CV = 0,
  LOOP_CC,
};

enum FROM_MODE
{
  FROM_SC = 0,
  FROM_WL,
  
};
//超电模式下的策略
enum SP_STRATEGY
{
  SP_NORMOL = 0,//正常充放电
  SP_JUST_OUT,//只放电不充电
  
};

typedef struct 
{
  enum CAP_MODE cap;
  enum LOOP_MODE loop;
  enum FROM_MODE from;
  enum SP_STRATEGY sp_strategy;
  int8_t cap_percent;
}mode_t;


void pwm_calc(float volt_ratio);
extern power_t power;
extern control_t control;
extern mode_t mode;
void BSP_HRTIM_Update_PWM(uint32_t cha1, uint32_t cha2, uint32_t chb1, uint32_t chb2);
void power_loop(void);
void power_loop_wireless(void);
void power_loop_just_out(void);
#endif
