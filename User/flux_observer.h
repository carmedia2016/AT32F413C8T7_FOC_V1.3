#ifndef _FLUX_OBSERVER_H_
#define _FLUX_OBSERVER_H_




typedef struct {
  float Rs;                         
  float Ls;                         
  float Flux; 
  float Gain;
  float PLL_ki;
  float PLL_kp;	
	float PLL_Err;	
	float PLL_Interg;
	float PLL_Ui;
	float Ctrl_ts;	
	float Err;	
	float Theta;	
	float speed_hz;	
} FOC_OBSERVER_DEF;







/***************************************/
//函数功能：观测器初始化
//输入参数：无
//返回值：	无
//备注： 
/***************************************/
void flux_observer_init(void);

/***************************************/
//函数功能：  磁链观测器
//输入参数：无
//返回值：	无
//备注： 
/***************************************/
void flux_observer(void);






#endif


