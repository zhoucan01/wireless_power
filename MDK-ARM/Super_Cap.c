#include "Super_Cap.h"
#include "hrtim.h"
#include "tim.h"
#include "adc.h"
#include "bsp_pid.h"
#include "power_loop.h"
#include "math.h"
#include "bsp_can.h"

adc_data_t adc = 
{  

//0325-05
//	 .battery_v_m = 1.003f,
//    .battery_i_m = -0.9838f,
//    .battery_v_a = -0.0135f,
//    .battery_i_a = -0.0458f,//*1.0375f + 0.2042f,
//    .dcdc_v_m = 1.0f,
//    .dcdc_i_m = -0.9799,//*1.0071f,
//    .dcdc_v_a = 0.0f,
//    .dcdc_i_a =-0.0789f,//*1.0071f+0.0177f,
//    .cap_v_m = 1.0079f,
//    .cap_i_m = 0.9799f ,//* 0.986f,
//    .cap_v_a =-0.1641f,
//    .cap_i_a = 0.0526f ,//*0.986f -0.1291f,
//    .wire_v_m =0.9981f,
//    .wire_v_a =-0.052f,


//	0115_01
	.battery_v_m = 0.9992f,
    .battery_i_m =-0.9856f,
    .battery_v_a = 0.1229f,
    .battery_i_a = -0.0768f,//*1.0375f + 0.2042f,
    .dcdc_v_m = 1.0f,
    .dcdc_i_m = -0.9816,//*1.0071f,
    .dcdc_v_a = 0.0f,
    .dcdc_i_a = -0.0835f,//*1.0071f+0.0177f,
    .cap_v_m = 1.0018f,
    .cap_i_m = 0.9799f ,//* 0.986f,
    .cap_v_a =-0.0943f,
    .cap_i_a = 0.0789f ,//*0.986f -0.1291f,
    .wire_v_m = 0.997f,
    .wire_v_a =-0.0461f,








//0325-03
//	 .battery_v_m = 0.9933f,
//    .battery_i_m = -0.9851f,
//    .battery_v_a = 0.0619f,
//    .battery_i_a = -0.0846f,//*1.0375f + 0.2042f,
//    .dcdc_v_m = 1.0f,
//    .dcdc_i_m = -0.9646,//*1.0071f,
//    .dcdc_v_a = 0.0f,
//    .dcdc_i_a = -0.0387f,//*1.0071f+0.0177f,
//    .cap_v_m = 1.0266f,
//    .cap_i_m = 0.9646f ,//* 0.986f,
//    .cap_v_a =-0.0938f,
//    .cap_i_a = 0.0597f ,//*0.986f -0.1291f,
//    .wire_v_m = 1.0005f,
//    .wire_v_a =-0.0783f,
	
	
	
	
	
	
//0325-01
//	.battery_v_m = 0.9994f,
//    .battery_i_m = -0.9801f,
//    .battery_v_a = 0.0315f,
//    .battery_i_a = -0.0791f,//*1.0375f + 0.2042f,
//    .dcdc_v_m = 1.0f,
//    .dcdc_i_m = -0.9601,//*1.0071f,
//    .dcdc_v_a = 0.0f,
//    .dcdc_i_a = -0.0993f,//*1.0071f+0.0177f,
//    .cap_v_m = 1.0006f,
//    .cap_i_m = 0.9799f ,//* 0.986f,
//    .cap_v_a =-0.0885f,
//    .cap_i_a = 0.079f ,//*0.986f -0.1291f,
//    .wire_v_m = 1.0018f,
//    .wire_v_a = -0.0607f,
//	
	
	
	
//0123-05	
//.battery_v_m = 0.9891f,
//    .battery_i_m = -0.9652f,
//        .battery_v_a = -0.0226f,
//    .battery_i_a = -0.0401f,//*1.0375f + 0.2042f,
//    .dcdc_v_m = 1.0f,
//    .dcdc_i_m = -0.9633,//*1.0071f,
//        .dcdc_v_a = 0.0f,
//    .dcdc_i_a = -0.1068f,//*1.0071f+0.0177f,
//        .cap_v_m = 0.9917f,
//    .cap_i_m = 0.9224f ,//* 0.986f,
//    .cap_v_a = 0.0f,
//    .cap_i_a = 0.0444f ,//*0.986f -0.1291f,
//    .wire_v_m = 0.994f,
//    .wire_v_a = -0.0715f,
	
	
	
//    .battery_v_m = 0.9945f,
//    .battery_i_m = -0.9646f,
//		.battery_v_a = 0.1105f,
//    .battery_i_a = -0.0446f,//*1.0375f + 0.2042f,
//    .dcdc_v_m = 1.0f,
//    .dcdc_i_m = -0.9646f,//*1.0071f,
//		.dcdc_v_a = 0.0f,
//    .dcdc_i_a = -0.0646f,//*1.0071f+0.0177f,
//		.cap_v_m = 1.0006f,
//    .cap_i_m = 0.9799f ,//* 0.986f,
//    .cap_v_a = -0.1224f,
//    .cap_i_a = 0.0526f ,//*0.986f -0.1291f,
//	.wire_v_m = 0.9957f,
//	.wire_v_a = 0.0396f,

//0303-01
//.battery_v_m = 0.9922f,
//    .battery_i_m = -0.9696f,
//		.battery_v_a = 0.0385f,
//    .battery_i_a = -0.0521f,//*1.0375f + 0.2042f,
//    .dcdc_v_m = 1.0f,
//    .dcdc_i_m = -0.9547f,//*1.0071f,
//		.dcdc_v_a = 0.0f,
//    .dcdc_i_a = -0.0845f,//*1.0071f+0.0177f,
//		.cap_v_m = 0.9946f,
//    .cap_i_m = 0.9799f ,//* 0.986f,
//    .cap_v_a = -0.1373f,
//    .cap_i_a = 0.1053f ,//*0.986f -0.1291f,
//	.wire_v_m = 0.997f,
//	.wire_v_a = -0.0702f,//ZXZXIN
};
uint16_t pwm_switch = 0;
uint32_t s_code = 0;
uint32_t e_code = 0;

int ttgggt;
int cap_die_cnt=0;
int shield_cnt=0;//无线超电切换屏蔽error_buck报错
void cap_main(void)
{
  cap_init();
  ttgggt++;
  can_flit_init();
  
  s_code |= power_on_set();
  
  if ((s_code & ERR_MASK) == 0) 
  {
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11, GPIO_PIN_RESET);
		HAL_Delay(5);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, GPIO_PIN_SET);  
    HAL_Delay(5);
    //开始PWM和循环定时器
    HAL_HRTIM_WaveformOutputStart(&hhrtim1, HRTIM_OUTPUT_TA1|HRTIM_OUTPUT_TA2|HRTIM_OUTPUT_TD1|HRTIM_OUTPUT_TD2); //通道开启
    HAL_TIM_Base_Start_IT(&htim6);
  }
  while (1)
  {
    switch_change();
    //清空状态标志位
    e_code &= ~CAP_MASK;  
    
    //计算剩余容量和最大电流
    e_code |= cap_percent_calc();
    
    //状态检测
    e_code |= Running_Diagnose();
        //发生错误关闭超级电容
    if ((e_code & ERR_MASK) != 0) 
    {
    
    cap_die_cnt=1;
      //停止PWM和控制循环
      #if !DISABLE_PROTECTION
      HAL_TIM_Base_Stop_IT(&htim6);
      HAL_HRTIM_WaveformOutputStop(&hhrtim1, HRTIM_OUTPUT_TA1|HRTIM_OUTPUT_TA2|HRTIM_OUTPUT_TD1|HRTIM_OUTPUT_TD2); //通道关闭
      mode.cap = CAP_DIE;
      #endif
    }
    can_send(&Tx_data);
    
    //超电关闭后的自动重连
    if(mode.cap == CAP_DIE)
    {
      auto_on();
    }
    
		if (switch_shield_cnt > 0) switch_shield_cnt--; // 计时器自减
		
    HAL_Delay(1);
  }
}
int ppppp[20];

elec_info_struct_t bat_v,bat_c,dcdc_c,cap_v,cap_c,wire_v;
void cap_init(void)
{

  //开启hrtim高速定时器
  HAL_HRTIM_WaveformCounterStart(&hhrtim1, HRTIM_TIMERID_MASTER);
  HAL_HRTIM_WaveformCounterStart(&hhrtim1, HRTIM_TIMERID_TIMER_A); //开启子定时器|HRTIM_TIMERID_TIMER_D
  HAL_HRTIM_WaveformCounterStart(&hhrtim1, HRTIM_TIMERID_TIMER_D); 
  //开启adc检测通道
 
  HAL_ADCEx_Calibration_Start(&hadc1, ADC_SINGLE_ENDED);
  HAL_Delay(10);
  HAL_ADC_Start_DMA(&hadc1, (uint32_t*)adc.receive_1, 3);
  HAL_ADCEx_Calibration_Start(&hadc2, ADC_SINGLE_ENDED);
  HAL_Delay(10);
  HAL_ADC_Start_DMA(&hadc2, (uint32_t*)adc.receive_2, 3);

  //开启tim6定时器
  HAL_TIM_Base_Start_IT(&htim6);
//   HAL_Delay(10);

  //设定校准参数
  adc_init();
//  HAL_Delay(10);
  control.cap_v_max = CAPV_MAX;
  control.cap_max_curr = ICAP_MAX;
  control.power_set = 50;
	control.rx_power_set=50;
	control.wireless_power_set=10;

  //PID初始化
  PID_init(&control.pid_curr, PID_DELTA, 0.2f, 0.03f, 0.11f, 150, 25, -150, -25);     //电流环
  PID_init(&control.pid_volt, PID_DELTA, 1.0f, 0.06f, 3.0f, 100, 25, -100, -25);      //电压环
  PID_init(&control.pid_power, PID_DELTA, 0.35f, 0.035f, 3, 400, 50, -400, -50);       //输入功率环
	
	PID_init(&control.pid_wireless_curr, PID_DELTA, 0.2f, 0.03f, 0.11f, 150, 25, 0, 0);     //电流环
  PID_init(&control.pid_wireless_volt, PID_DELTA, 1.0f, 0.06f, 3.0f, 100, 25, 0, 0);      //电压环
  PID_init(&control.pid_wireless_power, PID_DELTA, 0.35f, 0.035f, 3, 400, 50, 0, 0);       //输入功率环

}



void adc_init(void)
{
  bat_v.ratio = V_RATIO;
	bat_v.raw_bias = V_BIAS;

	bat_c.ratio = C_RATIO;
  bat_c.raw_bias = C_BIAS;

  dcdc_c.ratio = C_RATIO;
  dcdc_c.raw_bias = C_BIAS;

  cap_v.ratio = V_RATIO;
  cap_v.raw_bias = V_BIAS;

  cap_c.ratio = C_RATIO;
	cap_c.raw_bias = C_BIAS;

  wire_v.ratio = V_RATIO;
	wire_v.raw_bias = V_BIAS; 

	ADC_Linear_calibration_init(&bat_v,adc.battery_v_m,adc.battery_v_a);
	ADC_Linear_calibration_init(&bat_c,adc.battery_i_m,adc.battery_i_a);
	ADC_Linear_calibration_init(&dcdc_c,adc.dcdc_i_m,adc.dcdc_i_a);
	ADC_Linear_calibration_init(&cap_v,adc.cap_v_m,adc.cap_v_a);
	ADC_Linear_calibration_init(&cap_c,adc.cap_i_m,adc.cap_i_a);
  ADC_Linear_calibration_init(&wire_v,adc.wire_v_m,adc.wire_v_a);
}

float wirev;
void adc_calc(void)
{

  ADC_Value_To_Elec(&dcdc_c,adc.receive_1[0]);
  ADC_Value_To_Elec(&cap_c,adc.receive_1[1]);
  ADC_Value_To_Elec(&cap_v,adc.receive_1[2]);
  ADC_Value_To_Elec(&bat_c,adc.receive_2[0]);
  ADC_Value_To_Elec(&bat_v,adc.receive_2[1]);
  ADC_Value_To_Elec(&wire_v,adc.receive_2[2]);
  
  
  
  
}
uint16_t m_code;
float wire_vp;
uint32_t power_on_set(void)
{
  uint32_t err_code = 0;

    //等待ADC数据
  while (!HAL_IS_BIT_SET(HAL_ADC_GetState(&hadc1), HAL_ADC_STATE_REG_EOC) && \
  !HAL_IS_BIT_SET(HAL_ADC_GetState(&hadc2), HAL_ADC_STATE_REG_EOC)) 
  {
    HAL_Delay(1);
  }

  for(int i=0;i<10;i++)
  {
    adc_calc();
  }
  power.bat_v = bat_v.output;
  power.bat_c = bat_c.output;
  power.cap_v = cap_v.output;
  power.cap_c = cap_c.output;
  power.dcdc_c = dcdc_c.output;
  power.wire_v = wire_v.output;
  //欠压
//  if (bat_v.output < INV_MIN) 
//  {
//    err_code |= ERR_V_LOW;
//    m_code = 1;
//  }
  //过压
  if (power.bat_v > INV_MAX) 
  {
    err_code |= ERR_V_HIGH;
    m_code = 2;
  }

  //检测电流传感器异常
//   if (fabsf(bat_c.output) > 0.5f || fabsf(dcdc_c.output) > 0.5f || \
//       fabsf(bat_c.output - dcdc_c.output) > 0.5f) err_code |= ERR_C_ERROR;
  
  

  return err_code;  
}

uint32_t cap_percent_calc(void)
{
  uint32_t status_code = 0;

  control.dcdc_max_curr = fmaxf((power.cap_v / power.dcdc_v) * (control.cap_max_curr - 1.0f), 1.0f);

  mode.cap_percent = (int)(((power.cap_v * power.cap_v) / (CAPV_MAX * CAPV_MAX)) * 100.0f);
  if (mode.cap_percent < 0) mode.cap_percent = 0;
  if (mode.cap_percent > 100) mode.cap_percent = 100;



  //判断电容模式
  if (mode.cap == CAP_OUT) 
  {
    if (mode.cap_percent < 20) 
    {
      //放电到20%以下处于低电量状态
      status_code = CAP_LOW;
    } 
    else 
    {
      //正常放电
      status_code = CAP_OUTING;
    }
  } 
  else if (mode.cap == CAP_IN) 
  {
    if (mode.loop == LOOP_CC) 
    {
      //恒流可以认为没有充满
      status_code = CAP_INING;
    }  
    else if (mode.loop == LOOP_CV)
    {
      //恒压可以认为已经充满
      status_code = CAP_FULL;
    }
  }
  return status_code;
}


/*
*Running_Diagnose
*检测异常，并记录错误情况
*err_code 记录错误变量
*/
 uint16_t disable_cnt = 0;
uint16_t bb_disable_cnt = 0;
uint16_t cap_empty_cnt = 0;
uint16_t bb_actuator_cnt = 0;
int judge_if_disable_cnt=50;

// BuckBoost 电流跟踪异常诊断（ERR_BUCKBOOST）：
// 1) 只在稳态阶段评估，切换/软启动/快速爬升阶段不判错
// 2) 使用独立计数器 bb_disable_cnt，不与 disable_cnt 共用
// 3) 误差阈值随目标电流变化：max(基础阈值, 比例阈值)
#define BB_DIAG_CMD_STEP_A             0.5f   // 目标电流单周期变化过大不判（认为在爬升/扰动期）
#define BB_DIAG_ERR_BASE_A             0.8f   // 最小电流偏差阈值（A）
#define BB_DIAG_ERR_RATIO              0.25f  // 动态阈值比例：0.25 * |Icmd|
#define BB_DIAG_CNT_MAX                80     // 连续超阈值计数上限，超出后置 ERR_BUCKBOOST


#define BB_CAP_EMPTY_PERCENT_TH        3
#define BB_CAP_EMPTY_CNT_MAX           50

// 仅在“有电状态”（容量高于阈值）启用 BuckBoost 失配判定
#define BB_DIAG_ENABLE_CAP_PERCENT_TH  3

// 执行器无响应兜底：命令很大且占空比很高，但实测电流长期很小
#define BB_ACT_MIN_CMD_CURR_A          3.0f
#define BB_ACT_MIN_VRATIO              0.85f
#define BB_ACT_MIN_MEAS_CURR_A         0.5f
#define BB_ACT_CNT_MAX                 50

static float bb_last_cmd_curr = 0.0f;
extern int wl_softstart_active;

int wireless_error_buckboost=0;
uint32_t Running_Diagnose(void)
{
  uint32_t err_code = 0;
  float curr_err = fabsf(power.dcdc_c - control.dcdc_curr);
  float cmd_curr_abs = fabsf(control.dcdc_curr);
  float cmd_curr_step = fabsf(control.dcdc_curr - bb_last_cmd_curr);
  float bb_err_th = fmaxf(BB_DIAG_ERR_BASE_A, BB_DIAG_ERR_RATIO * cmd_curr_abs);
  int bb_diag_steady_ok = 1;
  int cap_empty = 0;

  if (switch_shield_cnt > 0)
  {
    judge_if_disable_cnt = 100;
  }
  else
  {
    judge_if_disable_cnt = 50;
  }


  // 切换屏蔽期、无线软启动期、目标电流太小、目标电流爬升过快、超电低能量期：不进行 BuckBoost 失配判错
  if (switch_shield_cnt > 0 || (mode.from == FROM_WL && wl_softstart_active == 1) ||
       cmd_curr_step > BB_DIAG_CMD_STEP_A)
  {
    bb_diag_steady_ok = 0;
  }

  if (mode.from == FROM_SC)
  {
    if (power.bat_v > INV_MAX || power.bat_v < INV_MIN ||
        power.bat_c > INC_MAX || power.bat_c < -INC_MAX)
    {
      disable_cnt++;
      if (disable_cnt > 50)
      {
        if (power.bat_v < INV_MIN)
        {
          err_code |= ERR_V_LOW;
          m_code = 1;
        }
        if (power.bat_v > INV_MAX)
        {
          err_code |= ERR_V_HIGH;
          m_code = 2;
        }
        if (power.bat_c > INC_MAX || power.bat_c < -INC_MAX)
        {
          err_code |= ERR_C_HIGH;
          m_code = 3;
        }
      }
    }
    else
    {
      disable_cnt = 0;
      m_code = 0;
    }
  }
  else
  {
    if (power.wire_v > INV_MAX || power.wire_v < INV_MIN ||
        power.wire_c > INC_MAX || power.wire_c < -INC_MAX)
    {
      disable_cnt++;
      if (disable_cnt > 50)
      {
        if (power.wire_v < INV_MIN)
        {
          err_code |= ERR_V_LOW;
          m_code = 1;
        }
        if (power.wire_v > INV_MAX)
        {
          err_code |= ERR_V_HIGH;
          m_code = 2;
        }
        if (power.wire_c > INC_MAX || power.wire_c < -INC_MAX)
        {
          err_code |= ERR_C_HIGH;
          m_code = 3;
        }
      }
    }
    else
    {
      disable_cnt = 0;
      m_code = 0;
    }
  }

// ERR_BUCKBOOST 独立判定：
  // 增加判定限制：仅在 恒流模式(LOOP_CC) 或 电容极低压(需要强行拉起) 时检测
  // 这样在充满电(LOOP_CV)的轻载阶段，系统会忽略不稳定的微小电流偏差，避免误报
  if (mode.cap != CAP_DIE && bb_diag_steady_ok)
  {
    // 修改重点：加上 (mode.loop == LOOP_CC || power.cap_v < 19.0f)
    if ((mode.loop == LOOP_CC || power.cap_v < 19.0f) && curr_err > bb_err_th)
    {
			wireless_error_buckboost++;
      bb_disable_cnt++;
      if (bb_disable_cnt > judge_if_disable_cnt)
      {
        err_code |= ERR_BUCKBOOST;
        m_code = 4;
      }
    }
    else
    {
      bb_disable_cnt = 0;
    }

    // 执行器保护也应加上同样的限制，防止在充满状态下误判
    if ((mode.loop == LOOP_CC || power.cap_v < 19.0f) &&
        cmd_curr_abs > BB_ACT_MIN_CMD_CURR_A &&
        fabsf(control.volt_ratio) > BB_ACT_MIN_VRATIO &&
        fabsf(power.dcdc_c) < BB_ACT_MIN_MEAS_CURR_A)
    {
      bb_actuator_cnt++;
      if (bb_actuator_cnt > BB_ACT_CNT_MAX)
      {
        err_code |= ERR_BUCKBOOST;
        m_code = 4;
      }
    }
    else
    {
      bb_actuator_cnt = 0;
    }
  }
  else
  {
    bb_disable_cnt = 0;
    bb_actuator_cnt = 0;
  }

  bb_last_cmd_curr = control.dcdc_curr;
  return err_code;
}

/*
*auto_on
*自动重连代码,当检测到超电因为错误而停止时检测错误是否结束，结束后开启超级电容
*/
uint32_t auto_code;
uint16_t num=0;
void auto_on(void)
{
  auto_code &= ~ERR_MASK;
  if(mode.cap == CAP_DIE)
  {
    for(int i=0;i<10;i++)
    {
      for(int i=0;i<10;i++)
      {
        adc_calc();
      }
      power.bat_v = bat_v.output;
      power.bat_c = bat_c.output;
      power.cap_v = cap_v.output;
      power.cap_c = cap_c.output;
      power.cha_c = dcdc_c.output;
      power.wire_v = wire_v.output;
      
        //CAN通信异常
//      if (HAL_GetTick() - can_tick > 1000) auto_code |= ERR_CAN;
      //超电模式判断
      if(mode.from==FROM_SC)
      {
          //欠压
        if (power.bat_v < INV_MIN) 
        {
          auto_code |= ERR_V_LOW;
          m_code = 1;
        }
        //过压
        if (power.bat_v > INV_MAX) 
        {
          auto_code |= ERR_V_HIGH;
          m_code = 2;
        }
      }
      //无线充电模式判断
      else 
      {
        if (power.wire_v < INV_MIN) 
        {
          auto_code |= ERR_V_LOW;
          m_code = 1;
        }
        //过压
        if (power.wire_v > INV_MAX) 
        {
          auto_code |= ERR_V_HIGH;
          m_code = 2;
        }
      }
     
//      if (fabsf(bat_c.output - cha_c.output) > 0.5f || fabsf(cap_c.output) > 0.5f) auto_code |= ERR_C_ERROR;
    }
    
    
    if((auto_code& ERR_MASK)==0)
    {  
     cap_die_cnt=0;

     reset_pid_controllers(); // ！！！必须加，否则会带着旧积分炸管
     if (  m_code == 4) m_code = 0;
      //开始PWM和循环定时器
      HAL_HRTIM_WaveformOutputStart(&hhrtim1, HRTIM_OUTPUT_TA1|HRTIM_OUTPUT_TA2|HRTIM_OUTPUT_TD1|HRTIM_OUTPUT_TD2); //通道开启
      HAL_TIM_Base_Start_IT(&htim6);
      e_code &= ~ERR_MASK;
      num++;    
    }
  }
}

/**
 * @brief  清除 PID 控制器的历史状态（适用于位置式和增量式）
 * @param  pid: 指向 PID 结构体的指针
 */
void PID_Clear(pid_type_def *pid)
{
    if (pid == NULL) return;

    // 清除误差历史（增量式强依赖 error[0], error[1], error[2] 来计算差分）
    pid->error[0] = 0.0f;
    pid->error[1] = 0.0f;
    pid->error[2] = 0.0f;

    // 清除微分历史缓冲
    pid->Dbuf[0] = 0.0f;
    pid->Dbuf[1] = 0.0f;
    pid->Dbuf[2] = 0.0f;

    // 清除各项中间计算结果
    pid->Pout = 0.0f;
    pid->Iout = 0.0f;
    pid->Dout = 0.0f;

    // 核心：清除最终的累加输出（增量式 PID 必须清零这个，否则会从上一次的错误占空比继续累加）
    pid->out = 0.0f; 
}

void reset_pid_controllers(void)
{
    PID_Clear(&control.pid_curr);
    PID_Clear(&control.pid_power);
    PID_Clear(&control.pid_volt);
    
    // 如果系统需要一个安全的初始占空比，可以在这里给 control.volt_ratio 赋安全初值
}







static void prime_wireless_power_pid(float set_power)
{
  float now_power = wire_v.output * dcdc_c.output;
  float err = set_power - now_power;

  control.pid_power.error[0] = err;
  control.pid_power.error[1] = err;
  control.pid_power.error[2] = err;

  control.pid_power.Dbuf[0] = 0.0f;
  control.pid_power.Dbuf[1] = 0.0f;
  control.pid_power.Dbuf[2] = 0.0f;

  control.pid_power.Pout = 0.0f;
  control.pid_power.Iout = 0.0f;
  control.pid_power.Dout = 0.0f;
  control.pid_power.out = 0.0f;
}

static void prime_sc_power_pid(float set_power)
{
  float now_power = bat_v.output * bat_c.output;
  float err = set_power - now_power;

  control.pid_power.error[0] = err;
  control.pid_power.error[1] = err;
  control.pid_power.error[2] = err;

  control.pid_power.Dbuf[0] = 0.0f;
  control.pid_power.Dbuf[1] = 0.0f;
  control.pid_power.Dbuf[2] = 0.0f;

  control.pid_power.Pout = 0.0f;
  control.pid_power.Iout = 0.0f;
  control.pid_power.Dout = 0.0f;
  control.pid_power.out = 0.0f;
}

int switch_flag=0;
int last_switch_flag;

int wireless_high_time;
int wireless_state;//无线充功率状态
int wireless_state_reset;//无线充电降低功率一段时间后重置状态
int if_wire_over=1;//无线充电是否结束
int if_allow_to_wire=1;//电容容量低于70,否则不允许进入无线充电
int if_upper_allow_clear=1;//开启无线充电后操作手是否允许重置无线充电状态
int if_wire_cant=0;//如果现在拉不起来功率，关闭无线充电，后续就由操作手自行判断是否开启
int last_upper_state=0;
#define wireless_low 0
#define wireless_high 1

int switch_shield_cnt = 0; // 开启100ms 报错屏蔽
float wireless_low_v;
#define WL_SOFTSTART_START_POWER 25.0f//减少纹波出现电流反向
#define WL_SOFTSTART_TARGET_POWER 50.0f
#define WL_SOFTSTART_STEP_POWER 1.0f
#define WL_SOFTSTART_STEP_MS 20
int wl_softstart_active = 0;
int wl_softstart_tick = 0;

/*
*switch_change 超电无线模式切换
*根据采样数据去区分模式，用mos即gpio去切换模式 pb11无线充电 pb10超电
*切换模式顺序 关闭所有定时器与发波电路先关闭上一个mos延时一段时间再开对应的mos
*完成之后再开启定时器与发波电路
*/

GPIO_PinState gpio_PB10_state = GPIO_PIN_RESET;
GPIO_PinState gpio_PB11_state = GPIO_PIN_RESET;
int gpio_all_in=0;
int gpio_toggle_count=0;
int gpio_wireless_count=0;
int wireless_low_counter=0;
void switch_change(void)
{
  //根据上位机判断是否需要去无线充电，需要就让超电只放不充
  if(Rx_data.If_ready_to_wireless==1)
  {
    control.power_set=control.rx_power_set/2;
  }
  else 
  {
   control.power_set=control.rx_power_set;
  }
//  mode.sp_strategy=SP_NORMOL;

  

  //在无线充电模式下容量大于95后认为充满
  if(mode.from == FROM_WL&&mode.cap_percent>98)
  {
    if_wire_over=1;
  }
  //无线充电充满后当电容容量低于70后才允许切换进入无线充电，防止模式频繁切换
  if(if_wire_over==1&&mode.cap_percent<70)
  {
    if_allow_to_wire=1;
  }



//  电压大于30V &&(电容容量用到70以下以后) && (对位失败后进入让操作手去重新开启对位
  if(wire_v.output>34&&switch_flag==0&&if_allow_to_wire==1&&if_wire_cant==0&& mode.cap == CAP_IN)
  {
   switch_flag=1;
   
    //模式切换
    
    HAL_TIM_Base_Stop_IT(&htim6);
    HAL_HRTIM_WaveformOutputStop(&hhrtim1, HRTIM_OUTPUT_TA1|HRTIM_OUTPUT_TA2|HRTIM_OUTPUT_TD1|HRTIM_OUTPUT_TD2); //通道关闭
    
     
     
     HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, GPIO_PIN_RESET);
     HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11, GPIO_PIN_RESET);
     HAL_Delay(10);
    
    if_wire_over=0;
    if_allow_to_wire=0;
        
    mode.from = FROM_WL;
  }
  //电压小于 15 || 电容容量大于95 || 对位失败时均进入超电模式
  else if(((wire_v.output<15.0||mode.cap_percent>95||if_wire_cant==1)&&switch_flag==1))
  {

     switch_flag=0; 
     HAL_TIM_Base_Stop_IT(&htim6);
     HAL_HRTIM_WaveformOutputStop(&hhrtim1, HRTIM_OUTPUT_TA1|HRTIM_OUTPUT_TA2|HRTIM_OUTPUT_TD1|HRTIM_OUTPUT_TD2); //通道关闭
    
     
     HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11, GPIO_PIN_RESET);
     HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, GPIO_PIN_RESET);
     HAL_Delay(10);
     
     if_wire_over=1;
     if_allow_to_wire=0; 
     
     mode.from = FROM_SC;
     
  }
	
	
	  if(switch_flag!=last_switch_flag)
  {
    if (switch_flag == 1)
    {
      control.wireless_power_set = WL_SOFTSTART_START_POWER;
      wl_softstart_active = 1;
      wl_softstart_tick = 0;
    }
    else
    {
      control.wireless_power_set = WL_SOFTSTART_START_POWER;
      wl_softstart_active = 0;
      wl_softstart_tick = 0;
    }
    wireless_state=wireless_high;
    wireless_state_reset=0;
    wireless_high_time=0;
    last_switch_flag=switch_flag;
    disable_cnt = 0;
    bb_disable_cnt = 0;
    cap_empty_cnt = 0;
    bb_actuator_cnt = 0;
    bb_last_cmd_curr = 0.0f; // 切换电源来源时清空失配历史，避免跨模式误判
		
		switch_shield_cnt=100;
  }

  
  
	gpio_PB10_state = HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_10);
	gpio_PB11_state = HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_11);
	
	if(gpio_PB10_state == GPIO_PIN_RESET && gpio_PB11_state == GPIO_PIN_RESET)
	{
		gpio_toggle_count++;
		if(mode.from == FROM_WL)
		{
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11, GPIO_PIN_SET);
			HAL_Delay(5);
		}
		else 
		{
			HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, GPIO_PIN_SET);
			HAL_Delay(5);
		}
		
		reset_pid_controllers();
		if (mode.from == FROM_WL)
		{
			adc_calc();
			prime_wireless_power_pid(control.wireless_power_set);
		}
		else
		{
			adc_calc();
			prime_sc_power_pid(control.power_set);
		}
		
		HAL_HRTIM_WaveformOutputStart(&hhrtim1, HRTIM_OUTPUT_TA1|HRTIM_OUTPUT_TA2|HRTIM_OUTPUT_TD1|HRTIM_OUTPUT_TD2); //通道开启
    HAL_TIM_Base_Start_IT(&htim6);
	}
	
	if(gpio_PB10_state == GPIO_PIN_SET && gpio_PB11_state == GPIO_PIN_SET)
	{
		gpio_all_in++;
	}
	
	if(gpio_PB11_state == GPIO_PIN_SET)
	{
		gpio_wireless_count++;
	}  
//接收上位机是否清除
  if(last_upper_state!=Rx_data.If_clear_wire_wrong)
  {
    if_upper_allow_clear=1;
    last_upper_state=Rx_data.If_clear_wire_wrong;
  }
  
//重启无线充电   
    //如果启动无线充后对位失败，根据操作手判断是否继续开启无线充，否则常关
    if(if_upper_allow_clear==1)
    {
      if_wire_cant=0;
    }
    if(if_upper_allow_clear==1)
    {
      if_upper_allow_clear=0;
    }
 
 
  //无线充电缓启动
  if(mode.from==FROM_WL)
  {
    if (wl_softstart_active == 1)
    {
      wl_softstart_tick++;
      if (wl_softstart_tick >= WL_SOFTSTART_STEP_MS)
      {
        wl_softstart_tick = 0;
        control.wireless_power_set += WL_SOFTSTART_STEP_POWER;
        if (control.wireless_power_set >= WL_SOFTSTART_TARGET_POWER)
        {
          control.wireless_power_set = WL_SOFTSTART_TARGET_POWER;
          wl_softstart_active = 0;
        }
      }
    }
//升降压相关 
    // 拉高功率过程中根据拉高效果动态调整功率设定值 最低50w,最高120w
    // 如果有一次拉低，则后续过程不会继续拉高，等待下一次进入无线时重置
    if (wl_softstart_active == 0)
    {
    if(fabs(control.wireless_power_set-wire_v.output*dcdc_c.output)<2.0
              &&control.wireless_power_set<120
              &&wireless_state_reset==1
              &&wireless_state==wireless_high)
    {  
      wireless_state=wireless_high;
      wireless_state_reset=0;
      control.wireless_power_set+=10;
    }
    else if(wire_v.output<19&&control.wireless_power_set>50)
    {
      wireless_state=wireless_low;
      control.wireless_power_set-=10;
    }
    
    //当无线充电升压一段时间后才继续去升压
    if(wireless_state==wireless_high)
    {
      wireless_high_time++;
    }
    
    if(wireless_high_time>200)
    {
       
      wireless_state_reset=1;
      wireless_high_time=0;
      
    }
    }
    
//无线充错误相关
    //如果无线充电模式下功率设定50还拉不起来则认定对位失败
    if(power.wire_v <19.0 &&control.wireless_power_set==50)
    {
      if_wire_cant=1;
			wireless_low_v=power.wire_v;
			wireless_low_counter++;
    }

    
  }

}
