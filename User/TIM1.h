#ifndef _TIM1_H_
#define _TIM1_H_



#define SYS_CLK_FREQ ((uint32_t)200000000uL)  //200MHz

#define PWM_PRSC ((uint8_t)0)
#define PWM_FREQ ((uint16_t)10000) //10KHz

//2250
#define PWM_PERIOD ((uint16_t)(SYS_CLK_FREQ /(uint32_t)(2 * PWM_FREQ *(PWM_PRSC+1))))


//死区时间
#define DEADTIME_NS	((uint16_t)2000)  //ns; range is [0...3500] 	

#define DEADTIME  (uint16_t)((unsigned long long)SYS_CLK_FREQ/2 \
                     *(unsigned long long)DEADTIME_NS/1000000000uL) 


/****************************************************/
//函数功能：TIM1配置
//输入参数：无
//返回值：无
//备注： 
/****************************************************/
void TIM1_Configuration(void);


/****************************************************/
//函数功能：TIM输出
//输入参数：无
//返回值：无
//备注： 
/****************************************************/
void TIM1_output(void);


/****************************************************/
//函数功能：TIM关闭输出
//输入参数：无
//返回值：无
//备注： 
/****************************************************/
void TIM1_shutdown(void);









#endif



