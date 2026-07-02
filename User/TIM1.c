#include "at32f4xx.h"
#include "hw_config.h"
#include "main.h"
#include "FOC.h"
#include "TIM1.h"




TMR_TimerBaseInitType  TMR_TimeBaseStructure;
TMR_OCInitType  TMR_OCInitStructure;
TMR_BRKDTInitType TMR_BDTRInitStructure;



/****************************************************/
//函数功能：TIM配置
//输入参数：无
//返回值：无
//备注： 
/****************************************************/
void TIM1_Configuration(void)
{  	

		/* Time Base configuration */
		TMR_TimeBaseStructInit(&TMR_TimeBaseStructure);
		TMR_TimeBaseStructure.TMR_DIV = 0;
		TMR_TimeBaseStructure.TMR_CounterMode = TMR_CounterDIR_CenterAligned1;
		TMR_TimeBaseStructure.TMR_Period = PWM_PERIOD;
		TMR_TimeBaseStructure.TMR_ClockDivision = TMR_CKD_DIV1;
		TMR_TimeBaseStructure.TMR_RepetitionCounter = 0;

		TMR_TimeBaseInit(TMR1, &TMR_TimeBaseStructure);

		/* Channel 1, 2 and 3 Configuration in PWM mode */
		TMR_OCStructInit(&TMR_OCInitStructure);
		TMR_OCInitStructure.TMR_OCMode = TMR_OCMode_PWM2;
		TMR_OCInitStructure.TMR_OutputState = TMR_OutputState_Enable;
		TMR_OCInitStructure.TMR_OutputNState = TMR_OutputNState_Enable;
		TMR_OCInitStructure.TMR_Pulse = PWM_TIM_PULSE>>1;
		TMR_OCInitStructure.TMR_OCPolarity = TMR_OCPolarity_High;
		TMR_OCInitStructure.TMR_OCNPolarity = TMR_OCNPolarity_High;
		TMR_OCInitStructure.TMR_OCIdleState = TMR_OCIdleState_Reset;
		TMR_OCInitStructure.TMR_OCNIdleState = TMR_OCIdleState_Reset;

		TMR_OC1Init(TMR1, &TMR_OCInitStructure);
		TMR_OC2Init(TMR1, &TMR_OCInitStructure);
		TMR_OC3Init(TMR1, &TMR_OCInitStructure);
		
    /* Channel 4 Configuration in PWM mode */
		TMR_OCStructInit(&TMR_OCInitStructure);
		TMR_OCInitStructure.TMR_OCMode = TMR_OCMode_PWM1;
		TMR_OCInitStructure.TMR_OutputState = TMR_OutputState_Enable;
		TMR_OCInitStructure.TMR_OutputNState = TMR_OutputNState_Enable;
		TMR_OCInitStructure.TMR_Pulse = 1;
		TMR_OCInitStructure.TMR_OCPolarity = TMR_OCPolarity_High;
		TMR_OCInitStructure.TMR_OCNPolarity = TMR_OCNPolarity_High;
		TMR_OCInitStructure.TMR_OCIdleState = TMR_OCIdleState_Reset;
		TMR_OCInitStructure.TMR_OCNIdleState = TMR_OCIdleState_Reset;

		TMR_OC4Init(TMR1, &TMR_OCInitStructure);
		
		/* Enables the TIM1 Preload on CC1 Register */
		TMR_OC1PreloadConfig(TMR1, TMR_OCPreload_Enable);
		/* Enables the TIM1 Preload on CC2 Register */
		TMR_OC2PreloadConfig(TMR1, TMR_OCPreload_Enable);
		/* Enables the TIM1 Preload on CC3 Register */
		TMR_OC3PreloadConfig(TMR1, TMR_OCPreload_Enable);
		/* Enables the TIM1 Preload on CC4 Register */
		TMR_OC4PreloadConfig(TMR1, TMR_OCPreload_Enable);


		/* Automatic Output enable, Break, dead time and lock configuration*/
		TMR_BRKDTStructInit(&TMR_BDTRInitStructure);
		TMR_BDTRInitStructure.TMR_OSIMRState = TMR_OSIMRState_Enable;
		TMR_BDTRInitStructure.TMR_OSIMIState = TMR_OSIMIState_Enable;
		TMR_BDTRInitStructure.TMR_LOCKgrade = TMR_LOCKgrade_1;
		TMR_BDTRInitStructure.TMR_DeadTime = DEADTIME;
		TMR_BDTRInitStructure.TMR_Break = TMR_Break_Enable;
		TMR_BDTRInitStructure.TMR_BreakPolarity = TMR_BreakPolarity_Low;
		TMR_BDTRInitStructure.TMR_AutomaticOutput = TMR_AutomaticOutput_Disable;

		TMR_BRKDTConfig(TMR1, &TMR_BDTRInitStructure);

    TMR_ARPreloadConfig(TMR1,ENABLE);


    TMR_SelectOutputTrigger(TMR1, TMR_TRGOSource_OC4Ref);
    TMR_ClearITPendingBit(TMR1, TMR_INT_Break);
    TMR_INTConfig(TMR1, TMR_INT_Break, ENABLE); 


		/* TMR1 counter enable */
		TMR_Cmd(TMR1, ENABLE);

		/* Main Output Enable */
		TMR_CtrlPWMOutputs(TMR1, DISABLE);
		
		//TMR_INTConfig(TMR1, TMR_INT_Overflow, ENABLE);//打开中断，中断需要这行代码 
}


/****************************************************/
//函数功能：TIM输出
//输入参数：无
//返回值：无
//备注： 
/****************************************************/
void TIM1_output(void)
{
	  TMR1->CC1 = PWM_TIM_PULSE>>1;
		TMR1->CC2 = PWM_TIM_PULSE>>1;
		TMR1->CC3 = PWM_TIM_PULSE>>1;
	 
		TMR_CtrlPWMOutputs(TMR1, ENABLE);
}



/****************************************************/
//函数功能：TIM关闭输出
//输入参数：无
//返回值：无
//备注： 
/****************************************************/
void TIM1_shutdown(void)
{
	  TMR1->CC1 = PWM_TIM_PULSE>>1;
		TMR1->CC2 = PWM_TIM_PULSE>>1;
		TMR1->CC3 = PWM_TIM_PULSE>>1;
	 
		TMR_CtrlPWMOutputs(TMR1, DISABLE);
}


extern uint8_t motor_run_flag;
extern uint8_t sys_state;

/****************************************************/
//函数功能：TIM中断处理
//输入参数：无
//返回值：无
//备注： 
/****************************************************/
void TMR1_BRK_TMR9_IRQHandler(void)
{
	 if(TMR_GetFlagStatus(TMR1, TMR_FLAG_Break) != RESET)       //判断中断来源 
	 {
		   /* Clear TIM1Capture compare interrupt pending bit */
       TMR_ClearITPendingBit(TMR1, TMR_FLAG_Break);
	  	
		   TIM1_shutdown();
		   motor_run_flag = 0;
		   sys_state =FAULT;
	 }	
}





