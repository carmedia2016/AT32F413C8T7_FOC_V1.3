#include "at32f4xx.h"
#include "hw_config.h"
#include "main.h"
#include "Encoder.h"

uint16_t encoder_offset_num = 0;


uint16_t encoder_num = 0;

float encoder_theta = 0.0f;


uint8_t iifc_circle_cnt = 0;
uint8_t iifc_circle_flag = 0;




uint8_t z_pulse_get_cnt = 0; 

uint8_t  motor_run_dir = 0;


/***************************************/
//函数功能：编码器初始化函数
//输入参数：无
//返回值：	无
//备注：
/***************************************/
void Encoder_init(void)
{
	  TMR_TimerBaseInitType  TMR_TimeBaseStructure;
    TMR_ICInitType TMR_ICInitStructure;
	
	  /* Timer configuration in Encoder mode */
		TMR_Reset(TMR3);
		TMR_TimeBaseStructInit(&TMR_TimeBaseStructure);
		
		TMR_TimeBaseStructure.TMR_DIV = 7;  // No prescaling 
		TMR_TimeBaseStructure.TMR_Period = 2*ENCODER_PPR-1;  
		TMR_TimeBaseStructure.TMR_ClockDivision = TMR_CKD_DIV1;
		TMR_TimeBaseStructure.TMR_CounterMode = TMR_CounterDIR_Up;   
		TMR_TimeBaseInit(TMR3, &TMR_TimeBaseStructure);
	 
		TMR_EncoderInterfaceConfig(TMR3, TMR_EncoderMode_TI1,TMR_ICPolarity_Rising, TMR_ICPolarity_Rising); 
															 
		TMR_ICStructInit(&TMR_ICInitStructure);
		
		TMR_ICInitStructure.TMR_ICFilter = ICx_FILTER;
		TMR_ICInit(TMR3, &TMR_ICInitStructure);
				
	 // Clear all pending interrupts
		TMR_ClearFlag(TMR3, TMR_FLAG_Update);
		TMR_INTConfig(TMR3, TMR_INT_Overflow, ENABLE);
		//Reset counter
		TMR3->CNT = 0;
		
		TMR_Cmd(TMR3, ENABLE);
	  encoder_offset_num = 900;
}


/***************************************/
//函数功能：TIM3中断函数
//输入参数：无
//返回值：	无
//备注：
/***************************************/
void TIM3_IRQHandler(void)
{

    if(TMR_GetINTStatus(TMR3,TMR_INT_Overflow)!=RESET)
    {
			  //表示IIF C相信号丢失
			
        //必须清楚标志位
				TMR_ClearITPendingBit(TMR3,TMR_INT_Overflow);  
    }

}


/***************************************/
//函数功能：PB8中断函数
//输入参数：无
//返回值：	无
//备注：
/***************************************/
void EXTI9_5_IRQHandler(void)
{
	
	  if(EXTI_GetIntStatus(EXTI_Line8)!=RESET)//判断某个线上的中断是否发生 
	  {			   				
				 //Reset counter
			  encoder_num = TMR3->CNT;
			
		     TMR3->CNT = 0;				   							 		
			
			
			   if(z_pulse_get_cnt<80)
				 {
					   z_pulse_get_cnt++; 
				 }
			
			   if(iifc_circle_cnt<7)
				 {
					   iifc_circle_cnt++;
				 }
				 else
				 {
					   iifc_circle_cnt = 0;
					   iifc_circle_flag = 1;
				 }  
			
				 EXTI_ClearIntPendingBit(EXTI_Line8); 			 
		}
}



/***************************************/
//函数功能：获取编码器偏移角度
//输入参数：无
//返回值：	无
//备注：
/***************************************/
void ENC_Get_offset_num(void)
{
	  encoder_offset_num = TMR_GetCounter(TMR3);
}



/***************************************/
//函数功能：获取编码器角度
//输入参数：无
//返回值：	无
//备注：
/***************************************/
void ENC_Get_Electrical_Angle(void)
{
	  float theta_temp = 0.0f;
	  encoder_num = TMR_GetCounter(TMR3);	
	
	  if(encoder_num>encoder_offset_num)  encoder_num = encoder_num - encoder_offset_num;
	  else encoder_num = 1024 + encoder_num - encoder_offset_num;
	
	  theta_temp = encoder_num;	
		encoder_theta = theta_temp*6.28f/1024.f;	
}




/***************************************/
//函数功能：获取编码器初始角度
//输入参数：无
//返回值：	无
//备注：
/***************************************/
void ENC_Get_init_Angle(void)
{  
	  encoder_num = TMR_GetCounter(TMR3);
		encoder_num = 1024 - encoder_num;	
	  TMR_SetCounter(TMR3,encoder_num);
}



