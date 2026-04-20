#ifndef __BSP_PID_H
#define __BSP_PID_H

typedef signed char int8_t;
typedef signed short int int16_t;
typedef signed int int32_t;
typedef signed long long int64_t;

typedef unsigned char uint8_t;
typedef unsigned short int uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef unsigned char bool_t;
typedef float fp32;
typedef double fp64;

#ifndef NULL
#define NULL 0
#endif

typedef struct _pid_struct_t
{
  float kp;
  float ki;
  float kd;
  float i_max;
  float out_max;
  
  float ref;      // Ŀ��ֵ
  float fdb;      // ʵ��ֵ
  float err[2];   // �����ϴ����

	float set;
  float get;
	
  float p_out;
  float i_out;
  float d_out;
  float output;
}pid_struct_t;

enum
{
  LAST  = 0,
  NOW   = 1,
};


void pid_init(pid_struct_t *pid,
              float kp,
              float ki,
              float kd,
              float i_max,
              float out_max);
float pid_calc(pid_struct_t *pid, float get, float set);
			
void pid_clc( pid_struct_t	*pid);
							
							
							
enum PID_MODE
{
    PID_POSITION = 0,
    PID_DELTA
};

typedef struct
{
    unsigned char mode;
    float Kp;
    float Ki;
    float Kd;
    float T;

    float max_out;
    float min_out;
    float max_iout;
    float min_iout;
    float set;
    float fdb;

    float out;
    float Pout;
    float Iout;
    float Dout;
    float Dbuf[3];
    float error[3];

} pid_type_def;

extern void PID_init(pid_type_def *pid, unsigned char mode, const float p, const float i, const float d, float max_out, float max_iout, float min_out, float min_iout);
extern fp32 PID_calc(pid_type_def *pid, fp32 ref, fp32 set);
extern void PID_clear(pid_type_def *pid);



#endif

