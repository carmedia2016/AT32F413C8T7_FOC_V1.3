#include "at32f4xx.h"
#include "hw_config.h"




/****************************************************/
//函数功能：系统时钟配置
//输入参数：无
//返回值：无
//备注： 
/****************************************************/
void RCC_Configuration(void)
{
  /* TMR1 clock enable */
  RCC_APB2PeriphClockCmd(RCC_APB2PERIPH_TMR1, ENABLE);
	/* Enable ADC1,ADC2 clock */
	RCC_APB2PeriphClockCmd(RCC_APB2PERIPH_ADC1|RCC_APB2PERIPH_ADC2, ENABLE);
	/* Enable DMA clock */
	RCC_AHBPeriphClockCmd(RCC_AHBPERIPH_DMA1, ENABLE);
	
	RCC_APB2PeriphClockCmd(RCC_APB2PERIPH_USART1, ENABLE);
  RCC_APB1PeriphClockCmd(RCC_APB1PERIPH_TMR2, ENABLE);
	RCC_APB1PeriphClockCmd(RCC_APB1PERIPH_TMR3, ENABLE);
	
  /* GPIOA and GPIOB clock enable */
  RCC_APB2PeriphClockCmd(RCC_APB2PERIPH_GPIOA | RCC_APB2PERIPH_GPIOB |
                         RCC_APB2PERIPH_GPIOC | RCC_APB2PERIPH_GPIOD |RCC_APB2PERIPH_AFIO, ENABLE);
}





/****************************************************/
//函数功能：GPIO配置
//输入参数：无
//返回值：无
//备注： 
/****************************************************/
void GPIO_Configuration(void)
{
		GPIO_InitType GPIO_InitStructure = {0};

		//PA8,PA9,PA10
		GPIO_StructInit(&GPIO_InitStructure);
		GPIO_InitStructure.GPIO_Pins = GPIO_Pins_8|GPIO_Pins_9|GPIO_Pins_10;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
		GPIO_InitStructure.GPIO_MaxSpeed = GPIO_MaxSpeed_50MHz;
		GPIO_Init(GPIOA, &GPIO_InitStructure);

    //PB13,PB14,PB15
		GPIO_StructInit(&GPIO_InitStructure);
		GPIO_InitStructure.GPIO_Pins = GPIO_Pins_13|GPIO_Pins_14|GPIO_Pins_15;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
		GPIO_InitStructure.GPIO_MaxSpeed = GPIO_MaxSpeed_50MHz;
		GPIO_Init(GPIOB, &GPIO_InitStructure);
		
		//PB12
		GPIO_StructInit(&GPIO_InitStructure);
		GPIO_InitStructure.GPIO_Pins = GPIO_Pins_12;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
		GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	
	  //USART1管脚配置
	  GPIO_PinsRemapConfig(GPIO_Remap_USART1,ENABLE);
		//Configure USART1 Tx (PB.06) as alternate function push-pull
		GPIO_InitStructure.GPIO_Pins = GPIO_Pins_6;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
		GPIO_InitStructure.GPIO_MaxSpeed = GPIO_MaxSpeed_50MHz;
		GPIO_Init(GPIOB, &GPIO_InitStructure);
				
		//Configure USART1 Rx (PB.07) as input floating
		GPIO_InitStructure.GPIO_Pins = GPIO_Pins_7;
		GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
		GPIO_Init(GPIOB, &GPIO_InitStructure);	
		
		GPIO_PinsRemapConfig(GPIO_PartialRemap_TMR3, ENABLE);
		 
		 //编码器输入
		 GPIO_InitStructure.GPIO_Pins = GPIO_Pins_4|GPIO_Pins_5|GPIO_Pins_8;
		 GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
		 GPIO_InitStructure.GPIO_MaxSpeed = GPIO_MaxSpeed_50MHz;
		 GPIO_Init(GPIOB, &GPIO_InitStructure);	
		  
		 //PD0
		 GPIO_InitStructure.GPIO_Pins = GPIO_Pins_0;
		 GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
		 GPIO_InitStructure.GPIO_MaxSpeed = GPIO_MaxSpeed_2MHz;
		 GPIO_Init(GPIOD, &GPIO_InitStructure);	
		 
		 //PC14,PC15
		 GPIO_InitStructure.GPIO_Pins = GPIO_Pins_14|GPIO_Pins_15;
		 GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
		 GPIO_InitStructure.GPIO_MaxSpeed = GPIO_MaxSpeed_2MHz;
		 GPIO_Init(GPIOC, &GPIO_InitStructure);	
		 
		 //PA1,PA2,PA3,PA4
		 GPIO_InitStructure.GPIO_Pins = GPIO_Pins_1|GPIO_Pins_2|GPIO_Pins_3|GPIO_Pins_4;
		 GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;
		 GPIO_InitStructure.GPIO_MaxSpeed = GPIO_MaxSpeed_2MHz;
		 GPIO_Init(GPIOA, &GPIO_InitStructure);	
		 	 
		 //ADC
		 GPIO_InitStructure.GPIO_Pins = GPIO_Pins_5|GPIO_Pins_6|GPIO_Pins_7;
		 GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_ANALOG;
		 GPIO_Init(GPIOA, &GPIO_InitStructure);	
		 
		 //LED
		 GPIO_InitStructure.GPIO_Pins = GPIO_Pins_0|GPIO_Pins_1;
		 GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT_PP;
		 GPIO_InitStructure.GPIO_MaxSpeed = GPIO_MaxSpeed_2MHz;
		 GPIO_Init(GPIOB, &GPIO_InitStructure);	
	
	   LED1_OFF;
		 LED2_OFF;
}




/***************************************/
//函数功能：NVIC配置函数
//输入参数：无
//返回值：	无
//备注：
/***************************************/
void NVIC_Configuration(void)
{
  	NVIC_InitType NVIC_InitStructure;
	  EXTI_InitType EXTI_InitStructure;
	
	  NVIC_PriorityGroupConfig(NVIC_PriorityGroup_1);

		/* Enable the TMR3 global Interrupt */
		NVIC_InitStructure.NVIC_IRQChannel = TMR1_BRK_TMR9_IRQn;
		NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
		NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
		NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
		NVIC_Init(&NVIC_InitStructure);
	
	  NVIC_InitStructure.NVIC_IRQChannel = TMR2_GLOBAL_IRQn;
		NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;
		NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
		NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
		NVIC_Init(&NVIC_InitStructure);
	
	  //UART1中断配置
//		NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn; 
//		NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1; 
//		NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;   
//		NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;   
//		NVIC_Init(&NVIC_InitStructure);
	
	
	  //IIF C相中断输入
	  GPIO_EXTILineConfig(GPIO_PortSourceGPIOB,GPIO_PinsSource8);
	  EXTI_InitStructure.EXTI_Line=EXTI_Line8;
	  EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;//中断模式
		EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;//触发方式
		EXTI_InitStructure.EXTI_LineEnable = ENABLE;
		EXTI_Init(&EXTI_InitStructure);
	
	  NVIC_InitStructure.NVIC_IRQChannel = EXTI9_5_IRQn; 
		NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	  NVIC_Init(&NVIC_InitStructure);
	
	  //ADC 中断配置	
    NVIC_InitStructure.NVIC_IRQChannel = ADC1_2_IRQn;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}







