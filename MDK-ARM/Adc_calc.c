#include "Adc_calc.h"

/**
  * @brief          初始化窗口滤波
  * @param[in,out]  *p: 结构体指针
  * @retval         无
  */
void Window_Filter_Init(window_filter_struct *p) {
    p->ptr = 0;
    p->input = 0;
    p->output = 0;
    for (unsigned char i = 0; i < 10; i++) {
        p->buffer[i] = 0;
    }
}


/**
  * @brief          计算窗口滤波
  * @param[in,out]  *p: 结构体指针
  * @retval         无
  */
void Window_Filter_Calc(window_filter_struct *p) {
    //将新数据放在窗口中
    p->buffer[p->ptr] = p->input;

    //求和
    long sum = 0;
    for (unsigned char i = 0; i < 10; i++) {
        sum += p->buffer[i];
    }

    //求平均
    p->output = sum / 10;

    //计算下一个窗口位置
    p->ptr++;
    if (p->ptr == 10) p->ptr = 0;
}

/**
  * @brief          初始化ADC线性校准补偿
  * @param[in,out]  *p: 结构体指针
  * @param[in]      real1: 真实值1
  * @param[in]      get1: 测量值1
  * @param[in]      real2: 真实值2
  * @param[in]      get2: 测量值2
  * @retval         无
  */
void ADC_Linear_calibration_init(elec_info_struct_t *p, float a, float b) 
{
    //重新计算ratio
    p->ratio = a * p->ratio;
    p->offset = b;

    //初始化窗口滤波
    Window_Filter_Init(&p->filter);
}


/**
  * @brief          ADC数据转换为真实数据并滤波
  * @param[in,out]  p: 结构体指针
  * @param[in]      input: 原始数据
  * @retval         滤波后数据
  */
float ADC_Value_To_Elec(elec_info_struct_t *p, int input) {
    p->raw = input;

    //窗口滤波
    p->filter.input = p->raw - p->raw_bias;
    Window_Filter_Calc(&p->filter);

    //根据参数计算实际值
    p->output = ((float) p->filter.output) * p->ratio + p->offset;

    return p->output;
}





