#ifndef __BSP_CAN_H
#define __BSP_CAN_H

#include "can.h"
#include "power_loop.h"
void can_filter_init(void);
void CAN_Send(void);
typedef struct
{
	float C_Vol;	//鐢靛?圭數鍘?
	float C_Power;	//鐢靛?硅緭鍑哄姛鐜?
	float Mode_C;	//鐢靛?圭姸鎬佺爜
	float C_Current;	//鐢靛?硅緭鍑虹數娴?
	float PowerData[4];
} SuperCap_t;



typedef struct
{
  int If_ready_to_wireless;//是否准备去无线充电 开启只放不充模式
  int If_clear_wire_wrong;//是否清除标志位
  int16_t powe_set;
  
  
}Rx_data_t;


typedef enum 
{
  normol_cap=0,//正常超级电容模式
  just_out,//只电容放电
  wireless_in,//无线充电模式
}cap_state_t;

typedef struct
{
  uint8_t cap_percent;//电容容量
  uint8_t If_wireless_wrong;//无线充电是否失败 ，失败需要上位机重置失败标志位
  uint8_t wireless_state;//当前无线充电状况
  uint8_t cap_wrong_code;//电容错误码
  cap_state_t cap_state;//当前电容情况
  int16_t real_power;//当前真实功率
  int16_t cap_v;//超电电压
  
}Tx_data_t;

typedef union
{
  float data;
  uint8_t d[4];
}power_i_t;

void can_flit_init(void);
void can_send(Tx_data_t *data);
extern uint32_t can_tick;
extern Rx_data_t Rx_data;
extern Tx_data_t Tx_data;
#endif
