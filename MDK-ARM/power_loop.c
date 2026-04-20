#include "power_loop.h"
#include "hrtim.h"
#include "tim.h"
#include "Super_Cap.h"
#include "math.h"

power_t power;
control_t control;
mode_t mode;

static float dcdc_curr_cmd_prev = 0.0f;
static int dcdc_curr_prev_valid = 0;
static int dcdc_curr_prev_from = FROM_SC;

#define WL_CURR_SLEW_UP_A_PER_TICK   0.08f
#define WL_CURR_SLEW_DN_A_PER_TICK   0.12f
#define WL_CURR_SLEW_SHIELD_SCALE    0.5f

static float limit_slew(float target, float prev, float up_step, float dn_step)
{
    float delta = target - prev;
    if (delta > up_step) delta = up_step;
    if (delta < -dn_step) delta = -dn_step;
    return prev + delta;
}

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim == &htim6) {
//    switch_change();
      adc_calc();

      if(mode.from==FROM_WL)
      {
        power_loop_wireless();
      }
      else 
      {
        power_loop();
       
      }
//        
    }
}

float power_wireless_power=0.0f;
int wireless_on_counter;
float wireless_get_power=0.0f;
void power_loop_wireless(void)
{
  

  power.wire_v=wire_v.output;
  power.wire_c=dcdc_c.output;
  power.wire_p=power.wire_v*power.wire_c;
  
  power.dcdc_c=dcdc_c.output;

  power.dcdc_v = wire_v.output;

  power.cap_v = cap_v.output;
  power.cap_c = cap_c.output;
  power.cap_p = power.cap_v * power.cap_c;
  
 
  
  wireless_on_counter++;
	wireless_get_power = power.wire_p;
	

//  control.dcdc_max_curr = fmaxf((power.cap_v / power.dcdc_v) * (control.cap_max_curr - 1.0f), 1.0f);
  power_wireless_power = control.wireless_power_set;
	
  control.dcdc_power = PID_calc(&control.pid_wireless_power,power.wire_p,control.wireless_power_set);

  // 无线模式禁止负功率回灌：负功率直接按 0W 处理
  if (control.dcdc_power < 0.0f)
  {
    control.dcdc_power = 0.0f;
    if (control.pid_power.Iout < 0.0f)
    {
      control.pid_power.Iout = 0.0f;
    }
  }

  {

    float target_curr = fmaxf(fminf((control.dcdc_power) / power.dcdc_v, control.dcdc_max_curr), 0.0f);
    float up_step = WL_CURR_SLEW_UP_A_PER_TICK;
    float dn_step = WL_CURR_SLEW_DN_A_PER_TICK;

    if (switch_shield_cnt > 0)
    {
      up_step *= WL_CURR_SLEW_SHIELD_SCALE;
      dn_step *= WL_CURR_SLEW_SHIELD_SCALE;
    }

    if (dcdc_curr_prev_valid == 0 || dcdc_curr_prev_from != mode.from)
    {
      dcdc_curr_cmd_prev = target_curr;
      dcdc_curr_prev_valid = 1;
      dcdc_curr_prev_from = mode.from;
    }

    control.dcdc_curr = limit_slew(target_curr, dcdc_curr_cmd_prev, up_step, dn_step);
    dcdc_curr_cmd_prev = control.dcdc_curr;

    mode.cap = CAP_IN;

    control.cloop_ratio = PID_calc(&control.pid_wireless_curr,power.dcdc_c,control.dcdc_curr) / power.dcdc_v;
    control.vloop_ratio = PID_calc(&control.pid_wireless_volt,power.cap_v,control.cap_v_max) / power.dcdc_v;

    if(control.cloop_ratio >= control.vloop_ratio)
    {
      control.volt_ratio = control.vloop_ratio;
      mode.loop = LOOP_CV;
    }
    else
    {
      control.volt_ratio = control.cloop_ratio;
      mode.loop = LOOP_CC; 
    }
    pwm_calc(control.volt_ratio);
  }
}


float cha_CC;



float power_set_kp=50.0f;
void power_loop(void)
{


  power.bat_v = bat_v.output;
  power.bat_c = bat_c.output;
  power.bat_p = power.bat_v * power.bat_c;

  power.dcdc_v = bat_v.output;
  power.dcdc_c = dcdc_c.output;
  power.dcdc_p = power.dcdc_v * power.dcdc_c;

  power.cha_v = bat_v.output;
  power.cha_c = power.bat_c - power.dcdc_c;
  power.cha_p = power.cha_v * power.cha_c;

  power.cap_v = cap_v.output;
  power.cap_c = cap_c.output;
  power.cap_p = power.cap_v * power.cap_c;
  
  power.wire_v=wire_v.output;

//  control.dcdc_max_curr = fmaxf((power.cap_v / power.dcdc_v) * (control.cap_max_curr - 1.0f), 1.0f);
  
  control.dcdc_power = PID_calc(&control.pid_power,power.bat_p,control.power_set);

  control.dcdc_curr = fmaxf(fminf((control.dcdc_power) / power.dcdc_v, control.dcdc_max_curr), -control.dcdc_max_curr);

  if(control.dcdc_power > 0)
  {
    mode.cap = CAP_IN;

    control.cloop_ratio = PID_calc(&control.pid_curr,power.dcdc_c,control.dcdc_curr) / power.dcdc_v;
    control.vloop_ratio = PID_calc(&control.pid_volt,power.cap_v,control.cap_v_max) / power.dcdc_v;

    if(control.cloop_ratio >= control.vloop_ratio)
    {
      control.volt_ratio = control.vloop_ratio;
      mode.loop = LOOP_CV;
    }
    else
    {
      control.volt_ratio = control.cloop_ratio;
      mode.loop = LOOP_CC; 
    }
    pwm_calc(control.volt_ratio);
  }
  else if (control.dcdc_power < 0)
  {
    mode.cap = CAP_OUT;
    mode.loop = LOOP_CC; 
    control.cloop_ratio = PID_calc(&control.pid_curr,power.dcdc_c,control.dcdc_curr) / power.cap_v;
    control.volt_ratio = control.cloop_ratio;
    pwm_calc(control.volt_ratio);
  }
}



void pwm_calc(float volt_ratio)
{
  volatile unsigned int CompareValue;
  volatile unsigned int buck_duty;
  volatile unsigned int boost_duty;
  volt_ratio = fminf(max_volt_ratio, volt_ratio);
  volt_ratio = fmaxf(min_volt_ratio, volt_ratio);

  /*
   * 升降压的PWM方案：
   * 1.由于MOS采用自举电容驱动方式，故上管不能100%占空比导通，这里我们设为95%。
   * 2.本函数的输入参数为总的占空比，需要分别算出两个半桥的占空比。
   * 3.降压工作时，BOOST的半桥的占空比是固定的为95%，通过改变BUCK半桥占空比实现稳压。
   * 3.升压或等压工作时，BUCK半桥的占空比是固定的为95%，通过改变BOOST半桥占空比实现稳压。
   */
  if (volt_ratio >= 1.0f)
    CompareValue = DP_PWM_PER * (shift_duty_2 - shift_duty / volt_ratio);
  else
    CompareValue = shift_duty * volt_ratio * DP_PWM_PER;

  //计算boost半桥占空比
  if ((float) CompareValue > shift_duty * DP_PWM_PER)
    //BOOST半桥占空比，Dboost = D总 - Dbuck
    boost_duty = shift_duty_2 * DP_PWM_PER - (float) CompareValue;
  else
    //BUCK模式下boost_duty给固定占空比
    boost_duty = shift_duty * DP_PWM_PER;

  //计算buck半桥占空比
  if ((float) CompareValue > shift_duty * DP_PWM_PER)
    //BOOST模式下buck_duty固定占空比
    buck_duty = shift_duty * DP_PWM_PER;
  else
    //BUCK半桥占空比
    buck_duty = CompareValue;

  //占空比限制
  if (boost_duty > MAX_PWM_CMP)
    boost_duty = MAX_PWM_CMP;
  if (boost_duty < MIN_PWM_CMP)
    boost_duty = MIN_PWM_CMP;
  if (buck_duty > MAX_PWM_CMP)
    buck_duty = MAX_PWM_CMP;
  if (buck_duty < MIN_PWM_CMP)
    buck_duty = MIN_PWM_CMP;
//  
//  
   BSP_HRTIM_Update_PWM((DP_PWM_PER + buck_duty) / 2u, (DP_PWM_PER - buck_duty) / 2u, \
                      (DP_PWM_PER - boost_duty) / 2u, (DP_PWM_PER + boost_duty) / 2u);
    
//  BSP_HRTIM_Update_PWM(250, 1000-250, \
//                      250, 1000-250);

}

void BSP_HRTIM_Update_PWM(uint32_t cha1, uint32_t cha2, uint32_t chb1, uint32_t chb2) 
{
    HRTIM1->sMasterRegs.MCMP1R = cha1;
    HRTIM1->sMasterRegs.MCMP2R = cha2;
    HRTIM1->sMasterRegs.MCMP3R = chb1;
    HRTIM1->sMasterRegs.MCMP4R = chb2;
}



