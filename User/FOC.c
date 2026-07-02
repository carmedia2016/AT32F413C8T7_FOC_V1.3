#include "at32f4xx.h"
#include "arm_math.h"
#include "hw_config.h"
#include "ADC.h"
#include "TIM1.h"
#include "Encoder.h"
#include "flux_observer.h"
#include "FOC.h"


extern uint8_t motor_run_flag;

extern uint32_t Ia_offset;
extern uint32_t Ib_offset;


FOC_INPUT_DEF Foc_input;
FOC_CALC_DEF Foc_calc;
FOC_OUTPUT_DEF Foc_output;


extern FOC_OBSERVER_DEF Foc_observer;

CURRENT_PID_DEF Id_PID;
CURRENT_PID_DEF Iq_PID;

extern float current_q_lpf;
extern float current_d_lpf;



extern float encoder_theta;


/***************************************/
//函数功能：FOC参数初始化
//输入参数：无
//返回值：	无
//备注： 
/***************************************/
void FOC_init(void)
{
	  Foc_input.Ia = 0.0f;
	  Foc_input.Ib = 0.0f;
	  Foc_input.Ic = 0.0f;
	  Foc_input.Theta = 0.0f;
	  Foc_input.Id_ref = 0.0f;
	  Foc_input.Iq_ref = 0.0f;
	  Foc_input.TPWM = (float)PWM_TIM_PULSE_TPWM;
	
	
	  Foc_calc.Ialpha = 0.0f;
    Foc_calc.Ibeta = 0.0f;	
	  Foc_calc.Valpha = 0.0f;
    Foc_calc.Vbeta = 0.0f;	
	
	  Foc_calc.Id = 0.0f;
	  Foc_calc.Iq = 0.0f;  
	  Foc_calc.Vd = 0.0f;
	  Foc_calc.Vq = 0.0f;
	
	  Foc_output.Tcmp1 = 0.0f;
	  Foc_output.Tcmp2 = 0.0f;
	  Foc_output.Tcmp3 = 0.0f;
		
	  Id_PID.P_Gain = 2.26f;
	  Id_PID.I_Gain = 0.09f;
    Id_PID.I_Sum = 0.0f;
		Id_PID.I_Sum_max = 20.0f;
	  Id_PID.I_Sum_min = -20.0f;
		Id_PID.Max_Output = 24.0f;
		Id_PID.Min_Output = -24.0f;
		
		Iq_PID.P_Gain = 2.26f;
	  Iq_PID.I_Gain = 0.09f;
    Iq_PID.I_Sum = 0.0f;
		Iq_PID.I_Sum_max = 20.0f;
	  Iq_PID.I_Sum_min = -20.0f;
		Iq_PID.Max_Output = 24.0f;
		Iq_PID.Min_Output = -24.0f;		

}





/***************************************/
//函数功能：ADC中断处理
//输入参数：无
//返回值：	无
//备注： 
/***************************************/
void ADC1_2_IRQHandler(void)
{
	   float ia_temp,ib_temp;
	
	   if(ADC_GetINTStatus(ADC1,ADC_INT_JEC) == SET) 
		 {
			    LED1_ON;
			 
			    //获取采样电流
          ia_temp = (float)((int16_t)Ia_offset - (int16_t)ADC1->JDOR1);   //得到A相电流 adc转换值
          ib_temp = (float)((int16_t)Ib_offset - (int16_t)ADC2->JDOR1);   //得到B相电流 adc转换值   
			 
			    Foc_input.Ic = ia_temp*SAMPLE_CURR_CON_FACTOR;     //通过电流转换因子（通过采样电阻和运算放大倍数得到）把adc采样值转化为真实电流值
					Foc_input.Ib = ib_temp*SAMPLE_CURR_CON_FACTOR;     //通过电流转换因子（通过采样电阻和运算放大倍数得到）把adc采样值转化为真实电流值
					Foc_input.Ia = -Foc_input.Ic-Foc_input.Ib;   		    		 
			 
			 
			    //clark变换
			    Foc_calc.Ialpha = (2.0f*Foc_input.Ia - Foc_input.Ib - Foc_input.Ic)/3.0f;
			    Foc_calc.Ibeta = SQRT3*(Foc_input.Ib - Foc_input.Ic)/3.0f; 
			 
			    //park变换
			    Foc_calc.sin_Theta = arm_sin_f32(Foc_input.Theta);
			    Foc_calc.cos_Theta = arm_cos_f32(Foc_input.Theta);
			    Foc_calc.Id = Foc_calc.Ialpha*Foc_calc.cos_Theta + Foc_calc.Ibeta*Foc_calc.sin_Theta;
			    Foc_calc.Iq = -Foc_calc.Ialpha*Foc_calc.sin_Theta + Foc_calc.Ibeta*Foc_calc.cos_Theta;
				    
			 			 
			    //PID控制
					switch(motor_run_flag)
					{
						  case 1:
									if(Foc_observer.speed_hz<10)
									{
											if(Foc_input.Iq_ref<5.0f) Foc_input.Iq_ref += 0.1f;
									}
									else 
									{
											motor_run_flag = 2;
									}
									break;
									
						  case 2:
								  if(Foc_observer.Gain<100000.0f) Foc_observer.Gain += 10.0f;
							
//								  if(D2_IN==1)
//									{
											if(Foc_input.Iq_ref<3.0f) Foc_input.Iq_ref += 0.05f;
											else if(Foc_input.Iq_ref>3.0f)  Foc_input.Iq_ref -= 0.05f;	
//									}
//									else 
//									{
//										  if(Foc_input.Iq_ref<-3.0f) Foc_input.Iq_ref += 0.05f;
//											else if(Foc_input.Iq_ref>-3.0f)  Foc_input.Iq_ref -= 0.05f;	
//									}
                  break;

							
							default:break;		
					}

          Foc_calc.Vq = IQ_PID_Proc(Foc_calc.Iq);
					Foc_calc.Vd = ID_PID_Proc(Foc_calc.Id);	
									

					Foc_input.Theta = Foc_observer.Theta;
					
					Foc_calc.sin_Theta = arm_sin_f32(Foc_input.Theta);
			    Foc_calc.cos_Theta = arm_cos_f32(Foc_input.Theta);				
					
			    //Rev park
					Foc_calc.Valpha =	Foc_calc.Vd*Foc_calc.cos_Theta - Foc_calc.Vq*Foc_calc.sin_Theta;	
          Foc_calc.Vbeta = Foc_calc.Vd*Foc_calc.sin_Theta + Foc_calc.Vq*Foc_calc.cos_Theta;		

          flux_observer();

					//SVPWM
			    SVPWM_Calc();
			 
			    if(motor_run_flag>0)
					{
						  TMR1->CC1 = (u16)(Foc_output.Tcmp1);     //通过SVPWM得到的占空比赋值给定时器的寄存器
						  TMR1->CC2 = (u16)(Foc_output.Tcmp2);
						  TMR1->CC3 = (u16)(Foc_output.Tcmp3);
					}
					else
					{
							TIM1_shutdown();
					}
			 
			    LED1_OFF;
	        ADC_ClearINTPendingBit(ADC1, ADC_INT_JEC);
		 }
}


/***************************************/
//函数功能：IQ PID控制
//输入参数：feedback:检测输入
//返回值：	PID输出
//备注： 
/***************************************/
float IQ_PID_Proc(float feedback)
{
	  float Err = 0.0f;
	  float P_term = 0.0f;
	  float I_term = 0.0f;
	  float output = 0.0f;
	
	  Err = Foc_input.Iq_ref - feedback;
	
	  P_term = Err*Iq_PID.P_Gain;
	  I_term = Err*Iq_PID.I_Gain;
	
	  Iq_PID.I_Sum += I_term;
	  if(Iq_PID.I_Sum>Iq_PID.I_Sum_max) Iq_PID.I_Sum = Iq_PID.I_Sum_max;
	  else if(Iq_PID.I_Sum<Iq_PID.I_Sum_min)  Iq_PID.I_Sum = Iq_PID.I_Sum_min;
	
	  output = P_term + Iq_PID.I_Sum;
	  if(output>Iq_PID.Max_Output) output = Iq_PID.Max_Output;
	  else if(output<Iq_PID.Min_Output)  output = Iq_PID.Min_Output;
	
	  return output;
}

/***************************************/
//函数功能：ID PID控制
//输入参数：feedback:检测输入
//返回值：	PID输出
//备注： 
/***************************************/
float ID_PID_Proc(float feedback)
{
	  float Err = 0.0f;
	  float P_term = 0.0f;
	  float I_term = 0.0f;
	  float output = 0.0f;
	
	  Err = Foc_input.Id_ref - feedback;
	
	  P_term = Err*Id_PID.P_Gain;
	  I_term = Err*Id_PID.I_Gain;
	
	  Id_PID.I_Sum += I_term;
	  if(Id_PID.I_Sum>Id_PID.I_Sum_max) Id_PID.I_Sum = Id_PID.I_Sum_max;
	  else if(Id_PID.I_Sum<Id_PID.I_Sum_min)  Id_PID.I_Sum = Id_PID.I_Sum_min;
	
	  output = P_term + Id_PID.I_Sum;
	  if(output>Id_PID.Max_Output) output = Id_PID.Max_Output;
	  else if(output<Id_PID.Min_Output)  output = Id_PID.Min_Output;
	
	  return output;
}



/***************************************/
//函数功能：SVPWM计算
//输入参数：无
//返回值：	无
//备注： 
/***************************************/
void SVPWM_Calc(void)
{
	uint8_t sector = 0;
  float Tcmp1,Tcmp2,Tcmp3,Tx,Ty,f_temp,Ta,Tb,Tc;
	float modulate_param = 0.0f;
	
  sector = 0;
  Tcmp1 = 0.0f;
  Tcmp2 = 0.0f;
  Tcmp3 = 0.0f;	
	modulate_param = Foc_input.TPWM / Foc_input.Vbus;
	
  if(Foc_calc.Vbeta > 0.0f) {
    sector = 1;
  }
  
  if ((SQRT3 * Foc_calc.Valpha - Foc_calc.Vbeta) / 2.0f > 0.0f) {
    sector += 2;
  }
  
  if ((-SQRT3 * Foc_calc.Valpha - Foc_calc.Vbeta) / 2.0f > 0.0f) {
    sector += 4;
  }
  
  switch(sector) 
	{
			case 1: //2扇区
						Tx = (-3.0f * Foc_calc.Valpha + SQRT3 * Foc_calc.Vbeta)/2.0f * modulate_param;
						Ty = (3.0f * Foc_calc.Valpha + SQRT3 * Foc_calc.Vbeta)/2.0f * modulate_param;
						break;
				
			case 2: //6扇区
						Tx = (3.0f * Foc_calc.Valpha + SQRT3 * Foc_calc.Vbeta)/2.0f * modulate_param;
						Ty = -(SQRT3 * Foc_calc.Vbeta * modulate_param);
						break;
				
			case 3: //1扇区
						Tx = -((-3.0f * Foc_calc.Valpha + SQRT3 * Foc_calc.Vbeta)/2.0f * modulate_param);
						Ty = SQRT3 * Foc_calc.Vbeta * modulate_param;
						break;
				
			case 4: //4扇区
						Tx = -(SQRT3 * Foc_calc.Vbeta * modulate_param);
						Ty = (-3.0f * Foc_calc.Valpha + SQRT3 * Foc_calc.Vbeta)/2.0f * modulate_param;
						break;
				
			case 5: //3扇区
						Tx = SQRT3 * Foc_calc.Vbeta * modulate_param;
						Ty = -((3.0f * Foc_calc.Valpha + SQRT3 * Foc_calc.Vbeta)/2.0f *modulate_param);
						break;
				
			default: //5扇区
						Tx = -((3.0f * Foc_calc.Valpha + SQRT3 * Foc_calc.Vbeta)/2.0f * modulate_param);
						Ty = -((-3.0f * Foc_calc.Valpha + SQRT3 * Foc_calc.Vbeta)/2.0f * modulate_param);
						break;
  }
  
  f_temp = Tx + Ty;
  if(f_temp > Foc_input.TPWM) 
	{
			Tx = Tx/f_temp*Foc_input.TPWM;
			Ty = Ty/f_temp*Foc_input.TPWM;
  }
  
  Ta = (Foc_input.TPWM - (Tx + Ty)) / 4.0f;
  Tb = Tx / 2.0f + Ta;
  Tc = Ty / 2.0f + Tb;
  switch (sector) 
	{
			case 1:
					Tcmp1 = Tb;
					Tcmp2 = Ta;
					Tcmp3 = Tc;
					break;
				
			case 2:
					Tcmp1 = Ta;
					Tcmp2 = Tc;
					Tcmp3 = Tb;
					break;
				
			case 3:
					Tcmp1 = Ta;
					Tcmp2 = Tb;
					Tcmp3 = Tc;
					break;
				
			case 4:
					Tcmp1 = Tc;
					Tcmp2 = Tb;
					Tcmp3 = Ta;
					break;
				
			case 5:
					Tcmp1 = Tc;
					Tcmp2 = Ta;
					Tcmp3 = Tb;
					break;
				
			case 6:
					Tcmp1 = Tb;
					Tcmp2 = Tc;
					Tcmp3 = Ta;
					break;
  }
  
  Foc_output.Tcmp1 = Tcmp1;
  Foc_output.Tcmp2 = Tcmp2;
  Foc_output.Tcmp3 = Tcmp3;
	
}




