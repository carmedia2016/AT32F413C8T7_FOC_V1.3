#include "at32f4xx.h"
#include "hw_config.h"
#include "FOC.h"
#include "ADC.h"




uint32_t Ia_offset = 0;
uint32_t Ib_offset = 0;


extern FOC_INPUT_DEF Foc_input;

/***************************************/
//函数功能：ADC初始化
//输入参数：无
//返回值：	无
//备注： 
/***************************************/
void ADC_init(void)
{
    ADC_InitType ADC_InitStructure;
	
    /* ADCCLK = PCLK2/6 */
    RCC_ADCCLKConfig(RCC_APB2CLK_Div6);
    
  
//使用双ADC模式，ADC1为主，ADC2为从。当ADC转换配置成由外部事件触发时，用户必须设置成仅触发主ADC，从ADC设置成软件触发，这样可以防止意外的触发从转换。
//但是，主和从ADC的外部触发必须同时被激活，要调用 ADC_ExternalTrigConvCmd(ADC2, ENABLE);

		//ADC1配置
		ADC_Reset(ADC1);
    ADC_StructInit(&ADC_InitStructure);
		ADC_InitStructure.ADC_Mode = ADC_Mode_RegInjecSimult;	//ADC1工作在注入模式
		ADC_InitStructure.ADC_ScanMode = ENABLE;		      //模数转换工作在扫描模式（多通道）还是单次（单通道）模式
		ADC_InitStructure.ADC_ContinuousMode = ENABLE;	  //模数转换工作在扫描模式（多通道）还是单次（单通道）模式
		ADC_InitStructure.ADC_ExternalTrig = ADC_ExternalTrig_None;//转换由软件启动
		ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right; //ADC数据左对齐
		ADC_InitStructure.ADC_NumOfChannel = 1;               //规定了顺序进行规则转换的ADC通道的数目。这个数目的取值范围是1到16
		ADC_Init(ADC1, &ADC_InitStructure);

    //ADC规则通道设置
		ADC_RegularChannelConfig(ADC1, ADC_Channel_7, 1, ADC_SampleTime_13_5);

    //ADC2配置
		ADC_Reset(ADC2);
    ADC_StructInit(&ADC_InitStructure);
    ADC_InitStructure.ADC_Mode = ADC_Mode_InjecSimult;  //ADC2工作在注入模式
    ADC_InitStructure.ADC_ScanMode = ENABLE;           
    ADC_InitStructure.ADC_ContinuousMode = DISABLE;     //连续转换模式，触发后就会一直转换
    ADC_InitStructure.ADC_ExternalTrig = ADC_ExternalTrig_None;  //双ADC模式的从ADC必须设置为软件触发
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;
    ADC_InitStructure.ADC_NumOfChannel = 1;               
    ADC_Init(ADC2, &ADC_InitStructure);
     
		
    ADC_Ctrl(ADC1, ENABLE);	                           //ADC1使能
    ADC_RstCalibration(ADC1);                        //复位校准寄存器
    while(ADC_GetResetCalibrationStatus(ADC1));       //等待校准寄存器复位完成
    ADC_StartCalibration(ADC1);                        //ADC1开始校准
    while(ADC_GetCalibrationStatus(ADC1));            //等待校准完成
 
    ADC_Ctrl(ADC2, ENABLE);                             //ADC2使能
    ADC_RstCalibration(ADC2);                        //复位校准寄存器
    while(ADC_GetResetCalibrationStatus(ADC2));        //等待校准寄存器复位完成
    ADC_StartCalibration(ADC2);                        //ADC2开始校准  
    while(ADC_GetCalibrationStatus(ADC2));	           //等待校准完成

    ADC_get_offset();

    //ADC1 注入通道配置
		ADC_InjectedSequencerLengthConfig(ADC1,1); 
		ADC_InjectedChannelConfig(ADC1, ADC_Channel_6, 1, ADC_SampleTime_7_5);     //A相电流
		
    //ADC2 注入通道配置
    ADC_InjectedSequencerLengthConfig(ADC2,1);        //设置ADC2注入组通道数量
    ADC_InjectedChannelConfig(ADC2, ADC_Channel_5, 1,ADC_SampleTime_7_5);       //B相电流  

    ADC_ExternalTrigInjectedConvCtrl(ADC2,ENABLE);	  //使能外部信号触发注入组转换的功能
		ADC_ExternalTrigInjectedConvConfig(ADC1, ADC_ExternalTrigInjec_TMR1_CC4);    //ADC1注入组转换的触发信号选择,注入组转换由TIM1的CC4触发
    ADC_ClearFlag(ADC1, ADC_FLAG_JEC);  
  	ADC_INTConfig(ADC1, ADC_INT_JEC, ENABLE);                                        //这里才能打开注入组转换完成中断
		
		ADC_SoftwareStartConvCtrl(ADC1, ENABLE);
}



/***************************************/
//函数功能：ADC获取偏置电压
//输入参数：无
//返回值：	无
//备注： 
/***************************************/
void ADC_get_offset(void)
{
	  uint8_t bIndex = 0;
	
	  /* ADC1 Injected group of conversions end interrupt disabling */
		ADC_INTConfig(ADC1, ADC_INT_JEC, DISABLE);
		
		Ia_offset = 0;
		Ib_offset = 0;
		
		/* ADC1 Injected conversions trigger is given by software and enabled */ 
		ADC_ExternalTrigInjectedConvConfig(ADC1, ADC_ExternalTrigInjec_None);  
		ADC_ExternalTrigInjectedConvCtrl(ADC1,ENABLE); 
		
		/* ADC1 Injected conversions configuration */ 
		ADC_InjectedSequencerLengthConfig(ADC1,2);
		ADC_InjectedChannelConfig(ADC1, ADC_Channel_6,1,ADC_SampleTime_7_5);
		ADC_InjectedChannelConfig(ADC1, ADC_Channel_5,2,ADC_SampleTime_7_5);
		
		/* Clear the ADC1 JEOC pending flag */
		ADC_ClearFlag(ADC1, ADC_FLAG_JEC);  
		ADC_SoftwareStartInjectedConvCtrl(ADC1,ENABLE);
   
		//读取电流偏置
		for(bIndex=0; bIndex <16; bIndex++)
		{
				while(!ADC_GetFlagStatus(ADC1,ADC_FLAG_JEC));
			
				Ia_offset += ADC_GetInjectedConversionValue(ADC1,ADC_InjectedChannel_1);
				Ib_offset += ADC_GetInjectedConversionValue(ADC1,ADC_InjectedChannel_2);  
					
				/* Clear the ADC1 JEOC pending flag */
				ADC_ClearFlag(ADC1, ADC_FLAG_JEC);    
				ADC_SoftwareStartInjectedConvCtrl(ADC1,ENABLE);
		}	
		Ia_offset = 2047;//Ia_offset>>4;
		Ib_offset = 2047;//Ib_offset>>4;
		
		ADC_ClearFlag(ADC1, ADC_FLAG_JEC);  
}


/***************************************/
//函数功能：ADC获取bus电压
//输入参数：无
//返回值：	无
//备注： 
/***************************************/
void ADC_get_Vbus(void)
{
	  float volt_temp = 0;
	  
	  while(!ADC_GetFlagStatus(ADC1, ADC_FLAG_EC));//等待转换结束
	  volt_temp = ADC_GetConversionValue(ADC1);
	  
	  Foc_input.Vbus = volt_temp*VBUS_CONVERSION_FACTOR;
}

