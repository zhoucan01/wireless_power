#ifndef __SUPER_CAP_H
#define __SUPER_CAP_H

#include "Adc_calc.h"
#include "struct_typedef.h"

//错误码和状态码
#define ERR_V_HIGH                    (1u << 0)
#define ERR_V_LOW                     (1u << 1)
#define ERR_C_ERROR                   (1u << 2)
#define ERR_C_HIGH                    (1u << 3)
#define ERR_BUCKBOOST                 (1u << 4)
#define ERR_CAN                       (1u << 5)
#define ERR_MASK                      (0x0000FFFF)
#define CAP_LOW                       (1u << 16)
#define CAP_INING                     (1u << 17)
#define CAP_OUTING                    (1u << 18)
#define CAP_FULL                      (1u << 19)
#define CAP_MASK                      (0xFFFF0000)

#define ADC_MAXVALU   4096    //ADC最大量程
#define ADC_VREF      3.300f  //Vref
#define ADC_FACT     ADC_VREF / ADC_MAXVALU

#define V_BIAS   0      //电压采样偏置
#define V_GAIN   15.0f  //电压增益

#define V_RATIO  ADC_FACT * V_GAIN

#define C_BIAS   (1.65f*ADC_MAXVALU)/ADC_VREF //电压采样偏置
#define C_GAIN   100.0f/3.0f  //电压增益
#define C_BIAS_2   8.25f/ADC_FACT //电压采样偏置
#define C_GAIN_2   50.0f/3.0f  //电压增益

#define C_RATIO  ADC_FACT * C_GAIN
#define C_RATIO_2  ADC_FACT * C_GAIN_2

#define INC_MAX   7.5f    //输入过流阈值
#define OUTC_MAX  8.0f    //输出过流阈值
#define INV_MAX   40.0f   //输入过压阈值
#define WIRE_V_MAX 40.0f  //无线过压阈值
#define INV_MIN   19.0f   //输入欠压阈值
#define CAPV_MAX  23.0f   //电容最大电压
#define ICAP_MAX  14.8f   //电容最大电流

typedef struct _adc_data_t
{
 uint16_t receive_1[3];
 uint16_t receive_2[3];
 float battery_v_m;
 float battery_i_m;
 float cap_v_m;
 float cap_i_m;
 float dcdc_v_m;
 float dcdc_i_m;
 float wire_v_m;
 float battery_v_a;
 float battery_i_a;
 float cap_v_a;
 float cap_i_a;
 float dcdc_v_a;
 float dcdc_i_a;
 float wire_v_a;
}adc_data_t;

void adc_init(void);
void adc_calc(void);
void cap_init(void);
void cap_main(void);
uint32_t power_on_set(void);
uint32_t cap_percent_calc(void);
uint32_t Running_Diagnose(void);
void auto_on(void);
void switch_change(void);
void reset_pid_controllers(void);
extern elec_info_struct_t bat_v,bat_c,dcdc_c,cap_v,cap_c,wire_v;
extern uint32_t s_code;
extern uint16_t m_code;
extern int if_wire_cant;//如果现在拉不起来功率，关闭无线充电，后续就由操作手自行判断是否开启
extern int cap_die_cnt;
extern int switch_shield_cnt;
#endif
