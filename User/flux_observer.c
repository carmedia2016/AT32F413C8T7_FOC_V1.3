#include "at32f4xx.h"
#include "arm_math.h"
#include "hw_config.h"
#include "FOC.h"
#include "flux_observer.h"



extern FOC_CALC_DEF Foc_calc;

/**************************************************/
FOC_OBSERVER_DEF Foc_observer;

float flux_in_wb[2];
float fluxS_in_wb[2];
float fluxR_in_wb[2];

uint8_t speed_calc_cnt = 0;
float speed_acc = 0.0f;
float speed_now = 0.0f;

/***************************************/
//函数功能：观测器初始化
//输入参数：无
//返回值：	无
//备注： 
/***************************************/
void flux_observer_init(void)
{
	  Foc_observer.Rs = MOTOR_RS;
	  Foc_observer.Ls = MOTOR_LS;
	  Foc_observer.Flux = MOTOR_FLUX; 
	  
	  Foc_observer.PLL_kp = 20.0f;
	  Foc_observer.PLL_ki = 10.0f;
	  Foc_observer.PLL_Err = 0.0f;
	  Foc_observer.PLL_Interg = 0.0f;
	  Foc_observer.PLL_Ui = 0.0f;
	
	  Foc_observer.Ctrl_ts = 0.0001f; 
	  Foc_observer.Gain = 20000.0f;
	  Foc_observer.Err = 0.0f;
	  Foc_observer.Theta = 0.0f;
	  Foc_observer.speed_hz = 0.0f;
	
	  flux_in_wb[0] = 0.0f;
	  flux_in_wb[1] = 0.0f;
	
	  fluxS_in_wb[0] = 0.0f;
	  fluxS_in_wb[1] = 0.0f;
		
		fluxR_in_wb[0] = 0.0f;
	  fluxR_in_wb[1] = 0.0f;
		
		speed_calc_cnt = 0;
		speed_acc = 0.0f;
		speed_now = 0.0f;
}


/***************************************/
//函数功能：  磁链观测器
//输入参数：无
//返回值：	无
//备注： 
/***************************************/
void flux_observer(void)
{
    float VoltRs[2];
    float VoltdPhi[2];
	   
	  float g_fluxfluxR = 0.0f;
	  float sin_theta = 0.0f;
	  float cos_theta = 0.0f;
	
    //calc alpha asix flux
    VoltRs[0] = Foc_observer.Rs * Foc_calc.Ialpha;
	  VoltdPhi[0] = Foc_calc.Valpha  - VoltRs[0];
	  VoltdPhi[0] += fluxR_in_wb[0] * Foc_observer.Err * Foc_observer.Gain;
	  flux_in_wb[0] += VoltdPhi[0] * Foc_observer.Ctrl_ts;
	
	  //calc beta asix flux 
	  VoltRs[1] = Foc_observer.Rs * Foc_calc.Ibeta;
	  VoltdPhi[1] = Foc_calc.Vbeta  - VoltRs[1];
	  VoltdPhi[1] += fluxR_in_wb[1] * Foc_observer.Err * Foc_observer.Gain;
	  flux_in_wb[1] += VoltdPhi[1] * Foc_observer.Ctrl_ts;
	
	  //calc flux in stator 
    fluxS_in_wb[0] = Foc_observer.Ls * Foc_calc.Ialpha;
    fluxS_in_wb[1] = Foc_observer.Ls * Foc_calc.Ibeta;
		
		//calc flux in rotor
    fluxR_in_wb[0] = flux_in_wb[0] - fluxS_in_wb[0];
    fluxR_in_wb[1] = flux_in_wb[1] - fluxS_in_wb[1];
		
		g_fluxfluxR = fluxR_in_wb[0]*fluxR_in_wb[0] + fluxR_in_wb[1]*fluxR_in_wb[1];

    Foc_observer.Err = Foc_observer.Flux * Foc_observer.Flux - g_fluxfluxR;
		
		sin_theta = arm_sin_f32(Foc_observer.Theta);
		cos_theta = arm_cos_f32(Foc_observer.Theta);	

	  Foc_observer.PLL_Err = fluxR_in_wb[1] * cos_theta - fluxR_in_wb[0] * sin_theta;
    Foc_observer.PLL_Interg += Foc_observer.PLL_Err * Foc_observer.PLL_ki;        
    Foc_observer.PLL_Ui = Foc_observer.PLL_Err * Foc_observer.PLL_kp + Foc_observer.PLL_Interg;   
		
		Foc_observer.Theta += Foc_observer.PLL_Ui;
		
		
		if(Foc_observer.Theta<0.0f)
		{
			  Foc_observer.Theta+=MATH_2PI;  
		}
		else if(Foc_observer.Theta>MATH_2PI)
		{
			  Foc_observer.Theta-=MATH_2PI;  
		}
		
		if(speed_calc_cnt<10)
		{
			  speed_acc += Foc_observer.PLL_Ui;
			  speed_calc_cnt++;
		}
		else
		{
				speed_now = speed_acc/(0.001f*MATH_2PI);
				Foc_observer.speed_hz = Foc_observer.speed_hz * 0.99f + speed_now * 0.01f;
			  	 
			  speed_acc = 0.0f;
			  speed_calc_cnt = 0;
		}
}


