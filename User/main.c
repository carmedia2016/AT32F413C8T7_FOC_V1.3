#include "at32f4xx.h"
#include "hw_config.h"
#include "UART.h"
#include "ADC.h"
#include "TIM1.h"
#include "TIM2.h"
#include "Encoder.h"
#include "FOC.h"
#include "flux_observer.h"
#include "main.h"


uint8_t motor_run_flag = 0;

uint8_t sys_state = IDLE; //系统状态

extern uint8_t tim2_1ms_flag;
extern uint8_t tim2_10ms_flag;

uint16_t fault_rst_cnt = 0;
uint16_t led_blink_cnt = 0;
uint8_t led_blink_flag = 0;

extern uint8_t uart_send_flag;
extern uint8_t USART1_TxBuffer[20];



/****************************************************/
//函数功能：主函数
//输入参数：无
//返回值：无
//备注： 
/****************************************************/
int main(void)
{  
	 RCC_Configuration();
	 GPIO_Configuration();
	 USART_Configuration();
	 Encoder_init();	
	 TIM1_Configuration();
	 TIM2_Configuration();
	 ADC_init();  
	 NVIC_Configuration();
	
   while(1)	
	 {			 
				switch(sys_state)
				{
					case IDLE:
						      if(D1_IN==0)
									{
										  sys_state = INIT;
									}
									ENC_Get_Electrical_Angle();
									if(tim2_10ms_flag==1)
									{
										  ADC_get_Vbus();
									}
									LED2_OFF;
						      break;
					
					case INIT:
						      FOC_init();
					        flux_observer_init();
					        TIM1_output();
					        sys_state = RUN;
					        motor_run_flag = 1;
						      break;
					
					case RUN:
						      if(D1_IN==1)
									{
										  motor_run_flag = 0;
										  sys_state = IDLE;
									}
						      break;
					
					case FAULT:
						      if(tim2_10ms_flag)
									{
										  fault_rst_cnt++;
										  if(fault_rst_cnt<800)
											{
												  if(led_blink_cnt<30)
													{
														 led_blink_cnt++;
													}
													else
													{
														 led_blink_cnt = 0;
   													 if(led_blink_flag==0)
														 {
															  led_blink_flag = 1;
															  LED2_ON;
														 }
                             else
														 {
															  led_blink_flag = 0;
															  LED2_OFF;
														 }															 
													}
											}
											else
											{
												  led_blink_cnt = 0;
												  led_blink_flag = 0;
												  fault_rst_cnt = 0;
												  sys_state = IDLE;
											}
											
									}									
						      break;
					
					default:break;
				}
				
				if(uart_send_flag==1)
				{
					  debug_data_out();
					  uart_send_flag = 0;
				}
				
					    
			 tim2_1ms_flag = 0;	
			 tim2_10ms_flag = 0;	
	 }		  
}


