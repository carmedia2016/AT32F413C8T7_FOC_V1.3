#include "at32f4xx.h"
#include "hw_config.h"
#include "FOC.h"
#include "flux_observer.h"
#include "UART.h"



uint8_t USART1_RxBuffer[20];
uint8_t USART1_TxBuffer[20];
__IO uint8_t USART1_RxCounter = 0;
uint8_t USART1_RxReady = 0;		   
uint8_t USART1_recv_begin = 0;	


USART_InitType USART_InitStructure;


/***************************************/
//函数功能：UART配置函数
//输入参数：无
//返回值：  无
//备注： 
/***************************************/
void USART_Configuration(void)
{	
		//串口1配置
		USART_InitStructure.USART_BaudRate = 115200;
		USART_InitStructure.USART_WordLength = USART_WordLength_8b;
		USART_InitStructure.USART_StopBits = USART_StopBits_1;
		USART_InitStructure.USART_Parity = USART_Parity_No ;
		USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;	
		USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;
		USART_Init(USART1, &USART_InitStructure);

		//USART_INTConfig(USART1, USART_INT_RDNE, ENABLE);      //使能接收中断
		USART_Cmd(USART1, ENABLE);
		
}



/********************************************
//函数功能：串口1发送
//输入参数：Data：发送数据指针
//			    Len:  发送数据长度
//返回值：  无
//备注：    非中断方式 
*********************************************/
void USART1_OUT(uint8_t *Data,uint8_t Len)
{ 
		uint8_t i=0;

		while(USART_GetFlagStatus(USART1, USART_FLAG_TRAC)==RESET); 
		//发送数据
		for(i=0; i<Len; i++)
		{
				USART_SendData(USART1, Data[i]);						   	    
				while(USART_GetFlagStatus(USART1, USART_FLAG_TRAC)==RESET); //判断是否发送完成      
		}

}



float_bytes_union debug_data1;
float_bytes_union debug_data2;
float_bytes_union debug_data3;

extern FOC_INPUT_DEF Foc_input;
extern FOC_CALC_DEF Foc_calc;
extern FOC_OUTPUT_DEF Foc_output;

extern float encoder_theta;


extern FOC_OBSERVER_DEF Foc_observer;
extern float fluxR_in_wb[2];


/***************************************/
//函数功能：uint16数据测试
//输入参数：无
//返回值：	无
//备注： 
/***************************************/
void debug_data_out(void)
{
	  USART1_TxBuffer[0] = 0x55;
		USART1_TxBuffer[1] = 0xAA;
	
	  debug_data1.f = Foc_observer.Theta;
		debug_data2.f = Foc_observer.speed_hz;	
    debug_data3.f = fluxR_in_wb[1]*50.0f;		
	  USART1_TxBuffer[2] = debug_data1.b[0];
		USART1_TxBuffer[3] = debug_data1.b[1];
	  USART1_TxBuffer[4] = debug_data1.b[2];
		USART1_TxBuffer[5] = debug_data1.b[3];
	  USART1_TxBuffer[6] = debug_data2.b[0];
		USART1_TxBuffer[7] = debug_data2.b[1];
	  USART1_TxBuffer[8] = debug_data2.b[2];
		USART1_TxBuffer[9] = debug_data2.b[3];
	  USART1_TxBuffer[10] = debug_data3.b[0];
		USART1_TxBuffer[11] = debug_data3.b[1];
	  USART1_TxBuffer[12] = debug_data3.b[2];
		USART1_TxBuffer[13] = debug_data3.b[3]; 
	
		USART1_OUT(USART1_TxBuffer,14);
}







/***************************************/
//函数功能：UART1中断处理
//输入参数：无
//返回值：	无
//备注： 
/***************************************/
void USART1_IRQHandler(void)
{
		uint8_t RX_Char = 0;	
		
		if(USART_GetITStatus(USART1, USART_INT_RDNE) != RESET)	//接收中断
		{
				 USART_ClearITPendingBit(USART1,USART_INT_RDNE);       //清除中断标志
				 RX_Char = USART_ReceiveData(USART1);                 //读取数据

			    if(USART1_RxReady==0)
					{					
							 if(USART1_recv_begin==0)
							 {
									if(RX_Char==0x3A)
									{			
										  USART1_RxBuffer[USART1_RxCounter] = RX_Char;
											USART1_recv_begin = 1;
											USART1_RxCounter = 1; 
									}
							 }
							 else
							 {
									 USART1_RxBuffer[USART1_RxCounter] = RX_Char;
									 USART1_RxCounter++;
									 if(USART1_RxCounter>=8)
									 {
											 USART1_recv_begin = 0;
											 USART1_RxReady = 1;  
											 USART1_RxCounter = 0;							 
									 }
							 }
					}
		}
}

