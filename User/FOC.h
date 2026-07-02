#ifndef _FOC_H_
#define _FOC_H_



//硬件相关参数
#define ADC_REF_V                   (float)(3.3f)
#define VBUS_UP_RES                 (float)(44.0f) 
#define VBUS_DOWN_RES               (float)(2.2f) 
#define VBUS_CONVERSION_FACTOR      (float)(0.016923)    //(ADC_REF_V*(VBUS_UP_RES+VBUS_DOWN_RES)/VBUS_DOWN_RES/4095.0f)

#define SAMPLE_RES                  (float)(0.02f)
#define AMP_GAIN                    (float)(3.1f)
#define SAMPLE_CURR_CON_FACTOR      (float)(0.01299775)    //(ADC_REF_V/4095.0f/AMP_GAIN/SAMPLE_RES)



#define PWM_TIM_CLOCK       200000000
#define PWM_TIM_FREQ        10000         //HZ
#define PWM_TIM_PULSE       10000//(PWM_TIM_CLOCK/(2*PWM_TIM_FREQ))
#define PWM_TIM_PULSE_TPWM  20000//(PWM_TIM_CLOCK/(PWM_TIM_FREQ))


//电机参数
#define MOTOR_RS 0.36f
#define MOTOR_LS 0.0009f
#define MOTOR_FLUX 0.00817f
#define MOTOR_POLES 4


//常数定义
#define SQRT3 1.7320508f 
#define MATH_2PI 6.2831852f


typedef struct
{	
  float Ia;
  float Ib;
  float Ic;
	float Vbus;
	float Theta;
	float Id_ref;
	float Iq_ref;
	float TPWM;                      
}FOC_INPUT_DEF;


typedef struct
{	
	float sin_Theta;
	float cos_Theta;
	float Ialpha;
	float Ibeta;
	float Valpha;
	float Vbeta;
	float Id;
	float Iq;
	float Vd;
	float Vq;
}FOC_CALC_DEF;


typedef struct {
  float Tcmp1;                      
  float Tcmp2;                      
  float Tcmp3;                                       
} FOC_OUTPUT_DEF;




typedef struct
{
  float P_Gain;
  float I_Gain;
	float I_Sum;
	float I_Sum_max;
	float I_Sum_min;
  float Max_Output;
  float Min_Output;  
}CURRENT_PID_DEF;


#define HFI_TO_FLUX_UP_HZ       15.0f
#define HFI_TO_FLUX_DOWN_HZ     12.0f
#define HFI_TO_FLUX_UP_FLAG     HFI_TO_FLUX_UP_HZ*2.0f*PI
#define HFI_TO_FLUX_DOWN_FLAG   HFI_TO_FLUX_DOWN_HZ*2.0f*PI



/***************************************/
//函数功能：FOC参数初始化
//输入参数：无
//返回值：	无
//备注： 
/***************************************/
void FOC_init(void);


/***************************************/
//函数功能：IQ PID控制
//输入参数：feedback:检测输入
//返回值：	PID输出
//备注： 
/***************************************/
float IQ_PID_Proc(float feedback);

/***************************************/
//函数功能：ID PID控制
//输入参数：feedback:检测输入
//返回值：	PID输出
//备注： 
/***************************************/
float ID_PID_Proc(float feedback);


/***************************************/
//函数功能：SVPWM计算
//输入参数：无
//返回值：	无
//备注： 
/***************************************/
void SVPWM_Calc(void);








#endif

