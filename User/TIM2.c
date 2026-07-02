#include "at32f4xx.h"
#include "hw_config.h"
#include "TIM2.h"



uint8_t tim2_1ms_flag = 0;
uint8_t tim2_10ms_flag = 0;
uint8_t tim2_10ms_cnt = 0;
uint8_t tim2_100ms_flag = 0;
uint8_t tim2_100ms_cnt = 0;

uint8_t uart_send_flag = 0;
uint16_t uart_send_cnt = 0;


/***************************************/
//函数功能：TIM2配置函数
//输入参数：无
//返回值：	无
//备注：
/***************************************/
void TIM2_Configuration(void)
{
    TMR_TimerBaseInitType TMR2_TimeBaseStructure;

	  //清除中断标志位
    TMR_ClearITPendingBit(TMR2,TMR_INT_Overflow);
    TMR_TimeBaseStructInit(&TMR2_TimeBaseStructure);
	
	  //自动装载的周期值0-0xffff，72M/36000=2000
    TMR2_TimeBaseStructure.TMR_Period = 10;
    //时钟除数预分频值0-oxffff，下面是36000分频	
    TMR2_TimeBaseStructure.TMR_DIV = 20000 - 1;
    //时钟分割，暂时为0，高级应用才用
    TMR2_TimeBaseStructure.TMR_ClockDivision = TMR_CKD_DIV1;
    //计数模式，向上
    TMR2_TimeBaseStructure.TMR_CounterMode = TMR_CounterDIR_Up;

    TMR_TimeBaseInit(TMR2,&TMR2_TimeBaseStructure);

    //开启中断
    TMR_INTConfig(TMR2,TMR_INT_Overflow,ENABLE);
    //开启外设
    TMR_Cmd(TMR2,ENABLE);

}


uint8_t switch_flag = 0;

/***************************************/
//函数功能：TIM2中断函数
//输入参数：无
//返回值：	无
//备注：
/***************************************/
void TMR2_GLOBAL_IRQHandler(void)
{
	  //判断TIM2更新中断是否发生
    if(TMR_GetFlagStatus(TMR2, TMR_FLAG_Update) != RESET) 
    {
        //必须清楚标志位
				TMR_ClearITPendingBit(TMR2,TMR_INT_Overflow);
				tim2_1ms_flag = 1;
			 			
	      if(tim2_10ms_cnt<10)
				{
					  tim2_10ms_cnt++;
				}
				else
				{
					  tim2_10ms_cnt = 0;
					  tim2_10ms_flag = 1;
				}
				
				if(uart_send_cnt<2)
				{
					  uart_send_cnt++;
				}
				else
				{
					  uart_send_cnt = 0;
					  uart_send_flag = 1;
				}
    }  
}















