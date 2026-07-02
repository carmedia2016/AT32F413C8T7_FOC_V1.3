#ifndef _HW_CONFIG_H_
#define _HW_CONFIG_H_



#define LED1_ON  GPIO_ResetBits(GPIOB,GPIO_Pins_0)
#define LED1_OFF GPIO_SetBits(GPIOB,GPIO_Pins_0)

#define LED2_ON  GPIO_ResetBits(GPIOB,GPIO_Pins_1)
#define LED2_OFF GPIO_SetBits(GPIOB,GPIO_Pins_1)

#define  D1_IN   GPIO_ReadInputDataBit(GPIOC,GPIO_Pins_14)
#define  D2_IN   GPIO_ReadInputDataBit(GPIOC,GPIO_Pins_15)
#define  D3_IN   GPIO_ReadInputDataBit(GPIOD,GPIO_Pins_0)
#define  D4_IN   GPIO_ReadInputDataBit(GPIOA,GPIO_Pins_1)
#define  D5_IN   GPIO_ReadInputDataBit(GPIOA,GPIO_Pins_2)
#define  D6_IN   GPIO_ReadInputDataBit(GPIOA,GPIO_Pins_3)
#define  D7_IN   GPIO_ReadInputDataBit(GPIOA,GPIO_Pins_4)


/****************************************************/
//函数功能：系统时钟配置
//输入参数：无
//返回值：无
//备注： 
/****************************************************/
void RCC_Configuration(void);


/****************************************************/
//函数功能：GPIO配置
//输入参数：无
//返回值：无
//备注： 
/****************************************************/
void GPIO_Configuration(void);

/***************************************/
//函数功能：NVIC配置函数
//输入参数：无
//返回值：	无
//备注：
/***************************************/
void NVIC_Configuration(void);










#endif




