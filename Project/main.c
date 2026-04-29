//=============================================================================
//文件名称:main.c
//功能概要:
//版本更新:2025-01-22 v1.0 By BrainXu
//调试方式:ST-Link
//=============================================================================


//头文件
#include "stm32f10x.h"
#include "GPIOLIKE51.h"
#include "usart.h"
#include "RTC_Time.h" 
#include <stdio.h>
#include <string.h>

//宏定义
//板载LED指示灯
#define       LEDsys_ON   GPIO_ResetBits(GPIOC, GPIO_Pin_13)
#define       LEDsys_OFF  GPIO_SetBits(GPIOC, GPIO_Pin_13)
//PA0~PA7 LEDs
#define       LED0_OFF  GPIO_SetBits(GPIOA, GPIO_Pin_0)
#define       LED0_ON  	GPIO_ResetBits(GPIOA, GPIO_Pin_0)
#define       LED1_OFF  GPIO_SetBits(GPIOA, GPIO_Pin_1)
#define       LED1_ON  	GPIO_ResetBits(GPIOA, GPIO_Pin_1)
#define       LED2_OFF  GPIO_SetBits(GPIOA, GPIO_Pin_2)
#define       LED2_ON  	GPIO_ResetBits(GPIOA, GPIO_Pin_2)
#define       LED3_OFF  GPIO_SetBits(GPIOA, GPIO_Pin_3)
#define       LED3_ON  	GPIO_ResetBits(GPIOA, GPIO_Pin_3)
#define       LED4_OFF  GPIO_SetBits(GPIOA, GPIO_Pin_4)
#define       LED4_ON  	GPIO_ResetBits(GPIOA, GPIO_Pin_4)
#define       LED5_OFF  GPIO_SetBits(GPIOA, GPIO_Pin_5)
#define       LED5_ON  	GPIO_ResetBits(GPIOA, GPIO_Pin_5)
#define       LED6_OFF  GPIO_SetBits(GPIOA, GPIO_Pin_6)
#define       LED6_ON  	GPIO_ResetBits(GPIOA, GPIO_Pin_6)
#define       LED7_OFF  GPIO_SetBits(GPIOA, GPIO_Pin_7)
#define       LED7_ON  	GPIO_ResetBits(GPIOA, GPIO_Pin_7)

//全局变量定义
uint16_t RecvVal = 0;			//用于存储读取到的AD电压值，进行判读用
char StrData[15];			//接收字符成串
uint16_t StrId=0;					//记录最后一个字符的在数组中的位置
uint16_t StrFlg=0;				//记录是否一个完整的字符串已经被接收完毕

//=============================================================================
//函数名称:Delay
//功能概要:延时函数
//参数说明:无
//函数返回:无
//=============================================================================
void  Delay (uint32_t nCount)
{
	
  for(; nCount != 0; nCount--);
}

//=============================================================================
//文件名称：main
//功能概要：GPIO初始化
//参数说明：无
//函数返回：无
//=============================================================================
void GPIO_Configuration(void)
{
	
  GPIO_InitTypeDef GPIO_InitStructure;
	
//=============================================================================
// 8 LEDs -> PA0~PA7
//=============================================================================		
	//使能GPIOC的外设时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC,ENABLE);
	//选择要用的GPIO引脚		
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
	///设置引脚模式为推免输出模式			 
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 		 
	//设置引脚速度为50MHZ
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	//调用库函数，初始化GPIO
	GPIO_Init(GPIOC, &GPIO_InitStructure);
  
//=============================================================================
// 8 LEDs -> PA0~PA7
//=============================================================================		
  RCC_APB2PeriphClockCmd( RCC_APB2Periph_GPIOA , ENABLE); 						 	 
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_5|GPIO_Pin_6|GPIO_Pin_7;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 
  GPIO_Init(GPIOA, &GPIO_InitStructure);
	
//	PAout(0)=0;			//低电平点亮
//	Delay(0xfffff);
//	PAout(0)=1;			//高电平熄灭
//	Delay(0xfffff);
//=============================================================================
// 4 Buttons -> PB12~PB15
// 1 AD -> PB0
//=============================================================================		
	 
  RCC_APB2PeriphClockCmd( RCC_APB2Periph_GPIOB , ENABLE); 	
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_12|GPIO_Pin_13|GPIO_Pin_14|GPIO_Pin_15;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING; 
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
	RCC_APB2PeriphClockCmd( RCC_APB2Periph_ADC1 , ENABLE);
	RCC_APB2PeriphClockCmd( RCC_APB2Periph_GPIOB , ENABLE);
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;
	GPIO_Init(GPIOB, &GPIO_InitStructure);
	
//		a = PBin(12);
}

//=============================================================================
//文件名称：main
//功能概要：GPIO初始化
//参数说明：无
//函数返回：无
//=============================================================================
void Ad_Init(void)
{
	
	ADC_InitTypeDef ADC_InitStruct;
	/* Reset ADC init structure parameters values */
  /* Initialize the ADC_Mode member */
  ADC_InitStruct.ADC_Mode = ADC_Mode_Independent;
  /* initialize the ADC_ScanConvMode member */
  ADC_InitStruct.ADC_ScanConvMode = DISABLE;
  /* Initialize the ADC_ContinuousConvMode member */
  ADC_InitStruct.ADC_ContinuousConvMode = DISABLE;
  /* Initialize the ADC_ExternalTrigConv member */
  ADC_InitStruct.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;
  /* Initialize the ADC_DataAlign member */
  ADC_InitStruct.ADC_DataAlign = ADC_DataAlign_Right;
  /* Initialize the ADC_NbrOfChannel member */
  ADC_InitStruct.ADC_NbrOfChannel = 1;
	ADC_Init(ADC1,&ADC_InitStruct);
	
	ADC_RegularChannelConfig(ADC1,ADC_Channel_8,1,ADC_SampleTime_239Cycles5);
	ADC_Cmd(ADC1,ENABLE);
}

//=============================================================================
//文件名称：main
//功能概要：系统配置初始化
//参数说明：无
//函数返回：无
//=============================================================================
void Sys_Init(void)
{
	
	USART1_Config();
	GPIO_Configuration();
	Ad_Init();
	RTC_Init();
}

void Led_All_Off(void)
{
	LED0_OFF;	//执行熄灭		
	LED1_OFF;
	LED2_OFF;
	LED3_OFF;
	LED4_OFF;
	LED5_OFF;
	LED6_OFF;
	LED7_OFF;
}

void Led_All_On(void)
{
	LED0_ON;	//执行熄灭		
	LED1_ON;
	LED2_ON;
	LED3_ON;
	LED4_ON;
	LED5_ON;
	LED6_ON;
	LED7_ON;
}

//=============================================================================
//文件名称：main
//功能概要：系统上电后打印的欢迎信息
//参数说明：无
//函数返回：无
//=============================================================================
void Welcome(void)
{
	Led_All_On();
	Delay(0xfffff);
	printf("*********************************\r\n");
	printf("*     许博朗的第一节实战课 ^_^  *\r\n");
	printf("*********************************\r\n");
	Delay(0xfffff);
	Time_Display();
	LEDsys_OFF;
	Led_All_Off();
}

uint16_t Ad_getVal(void)
{
	uint16_t value;
	
	ADC_SoftwareStartConvCmd(ADC1,ENABLE);
	while(ADC_GetFlagStatus(ADC1,ADC_FLAG_EOC)==RESET);
	value = ADC_GetConversionValue(ADC1);
	
	return value;
}

void Detc_Str_Rev(void)
{
		
	/* if reveived a data*/
	if(USART_GetFlagStatus(USART1, USART_FLAG_RXNE) != RESET)			
	{
		RecvVal = USART_ReceiveData(USART1);
		
		if((StrFlg==1) && (RecvVal != 0x0D) && (RecvVal != 0x0A))	//此时说明新的字符串开始了,清零接收器，重新接收新字符串
		{
			StrId = 0;
			StrFlg = 0;
		}
	}
	
	if(RecvVal != 0)
	{
		if(RecvVal == 0x0D) //寻找换行回车字符，来确定是否字符串已经结束
		{
			StrFlg = 1;	//证明一个完整的字符串已经被接收完毕
			StrData[StrId+1] = 0x0D;	//将换行回车补到后边，为了形成完整的字符串，便于字符串函数操作
			StrData[StrId+2] = 0x0A;
			printf("string Num: %d \r\n",StrId);
		}
		else
		{
			StrData[StrId++] = RecvVal;
		}
		
		RecvVal = 0;
	}
	
}




















//=============================================================================
//函数名称:main
//功能概要:主函数
//参数说明:无
//函数返回:int
//=============================================================================
int main(void)
{
	char *strPos = NULL;
	
	Sys_Init();
	Welcome();
 

	
	while (1)
	{	
		Detc_Str_Rev();		//检测并接收字符串(字符串需以换行回车为结尾)
	  
		if(StrFlg == 1)
		{

			strPos = strstr(StrData,"start");
			if(strPos != NULL)
			{
				printf("string finded!\r\n");
				StrFlg = 0;
				StrId = 0;
			}
		}

		//Delay(0xfffff);
	}
}



























/*********************************************************************************************************
      END FILE
*********************************************************************************************************/





