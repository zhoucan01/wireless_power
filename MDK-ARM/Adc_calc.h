#ifndef __ADC_CALC_H
#define __ADC_CALC_H

typedef struct {
    int buffer[10];                 //窗口宽度
    unsigned char ptr;              //下一个窗口位置
    int input;                      //输入数据
    int output;                     //滤波后数据
} window_filter_struct;


/**
  * @brief          初始化窗口滤波
  * @param[in,out]  *p: 结构体指针
  * @retval         无
  */
extern void Window_Filter_Init(window_filter_struct *p);


/**
  * @brief          计算窗口滤波
  * @param[in,out]  *p: 结构体指针
  * @retval         无
  */
extern void Window_Filter_Calc(window_filter_struct *p);

typedef struct {
    unsigned short raw;             //原始数据
    int raw_bias;                   //原始数据偏移
    float real_valu1;               //真实值1
    float get_volt1;                //测量值1
    float real_valu2;               //真实值2
    float get_volt2;                //测量值2
    float offset;                   //漂移
    float ratio;                    //比例系数
    window_filter_struct filter;    //窗口滤波
    float output;                   //实际值
} elec_info_struct_t;


/**
  * @brief          初始化ADC线性校准补偿
  * @param[in,out]  p: 补偿结构体指针
  * @param[in]      real1: 真实值1
  * @param[in]      get1: 测量值1
  * @param[in]      real2: 真实值2
  * @param[in]      get2: 测量值2
  * @retval         无
  */
void ADC_Linear_calibration_init(elec_info_struct_t *p, float a, float b) ;


/**
* @brief          ADC数据转换为真实数据并滤波
* @param[in,out]  p: 结构体指针
* @param[in]      input: 原始数据
* @retval         滤波后数据
*/
extern float ADC_Value_To_Elec(elec_info_struct_t *p, int input);




#endif
