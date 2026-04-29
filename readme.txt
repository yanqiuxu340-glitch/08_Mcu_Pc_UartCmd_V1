//=============================================================================
//ÎÄ¼þÃû³Æ:main.c
//¹¦ÄÜ¸ÅÒª:
//°æ±¾¸üÐÂ:2025-01-22 v1.0 By BrainXu
//µ÷ÊÔ·½Ê½:ST-Link
//=============================================================================


//Í·ÎÄ¼þ
#include "stm32f10x.h"
#include "GPIOLIKE51.h"
#include "usart.h"
#include "RTC_Time.h" 
#include <stdio.h>
#include <string.h>

//ºê¶¨Òå
//°åÔØLEDÖ¸Ê¾µÆ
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

//È«¾Ö±äÁ¿¶¨Òå
uint16_t RecvVal = 0;			//ÓÃÓÚ´æ´¢¶ÁÈ¡µ½µÄADµçÑ¹Öµ£¬½øÐÐÅÐ¶ÁÓÃ
char StrData[15];			//½ÓÊÕ×Ö·û³É´®
uint16_t StrId=0;					//¼ÇÂ¼×îºóÒ»¸ö×Ö·ûµÄÔÚÊý×éÖÐµÄÎ»ÖÃ
uint16_t StrFlg=0;				//¼ÇÂ¼ÊÇ·ñÒ»¸öÍêÕûµÄ×Ö·û´®ÒÑ¾­±»½ÓÊÕÍê±Ï

//=============================================================================
//º¯ÊýÃû³Æ:Delay
//¹¦ÄÜ¸ÅÒª:ÑÓÊ±º¯Êý
//²ÎÊýËµÃ÷:ÎÞ
//º¯Êý·µ»Ø:ÎÞ
//=============================================================================
void  Delay (uint32_t nCount)
{
	
  for(; nCount != 0; nCount--);
}

//=============================================================================
//ÎÄ¼þÃû³Æ£ºmain
//¹¦ÄÜ¸ÅÒª£ºGPIO³õÊ¼»¯
//²ÎÊýËµÃ÷£ºÎÞ
//º¯Êý·µ»Ø£ºÎÞ
//=============================================================================
void GPIO_Configuration(void)
{
	
  GPIO_InitTypeDef GPIO_InitStructure;
	
//=============================================================================
// 8 LEDs -> PA0~PA7
//=============================================================================		
	//Ê¹ÄÜGPIOCµÄÍâÉèÊ±ÖÓ
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC,ENABLE);
	//Ñ¡ÔñÒªÓÃµÄGPIOÒý½Å		
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_13;
	///ÉèÖÃÒý½ÅÄ£Ê½ÎªÍÆÃâÊä³öÄ£Ê½			 
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 		 
	//ÉèÖÃÒý½ÅËÙ¶ÈÎª50MHZ
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	//µ÷ÓÃ¿âº¯Êý£¬³õÊ¼»¯GPIO
	GPIO_Init(GPIOC, &GPIO_InitStructure);
  
//=============================================================================
// 8 LEDs -> PA0~PA7
//=============================================================================		
  RCC_APB2PeriphClockCmd( RCC_APB2Periph_GPIOA , ENABLE); 						 	 
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_2|GPIO_Pin_3|GPIO_Pin_4|GPIO_Pin_5|GPIO_Pin_6|GPIO_Pin_7;
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 
  GPIO_Init(GPIOA, &GPIO_InitStructure);
	
//	PAout(0)=0;			//µÍµçÆ½µãÁÁ
//	Delay(0xfffff);
//	PAout(0)=1;			//¸ßµçÆ½Ï¨Ãð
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
//ÎÄ¼þÃû³Æ£ºmain
//¹¦ÄÜ¸ÅÒª£ºGPIO³õÊ¼»¯
//²ÎÊýËµÃ÷£ºÎÞ
//º¯Êý·µ»Ø£ºÎÞ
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
//ÎÄ¼þÃû³Æ£ºmain
//¹¦ÄÜ¸ÅÒª£ºÏµÍ³ÅäÖÃ³õÊ¼»¯
//²ÎÊýËµÃ÷£ºÎÞ
//º¯Êý·µ»Ø£ºÎÞ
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
	LED0_OFF;	//Ö´ÐÐÏ¨Ãð		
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
	LED0_ON;	//Ö´ÐÐÏ¨Ãð		
	LED1_ON;
	LED2_ON;
	LED3_ON;
	LED4_ON;
	LED5_ON;
	LED6_ON;
	LED7_ON;
}

//=============================================================================
//ÎÄ¼þÃû³Æ£ºmain
//¹¦ÄÜ¸ÅÒª£ºÏµÍ³ÉÏµçºó´òÓ¡µÄ»¶Ó­ÐÅÏ¢
//²ÎÊýËµÃ÷£ºÎÞ
//º¯Êý·µ»Ø£ºÎÞ
//=============================================================================
void Welcome(void)
{
	Led_All_On();
	Delay(0xfffff);
	printf("*********************************\r\n");
	printf("*     Ðí²©ÀÊµÄµÚÒ»½ÚÊµÕ½¿Î ^_^  *\r\n");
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
		
		if((StrFlg==1) && (RecvVal != 0x0D) && (RecvVal != 0x0A))	//´ËÊ±ËµÃ÷ÐÂµÄ×Ö·û´®¿ªÊ¼ÁË,ÇåÁã½ÓÊÕÆ÷£¬ÖØÐÂ½ÓÊÕÐÂ×Ö·û´®
		{
			StrId = 0;
			StrFlg = 0;
		}
	}
	
	if(RecvVal != 0)
	{
		if(RecvVal == 0x0D) //Ñ°ÕÒ»»ÐÐ»Ø³µ×Ö·û£¬À´È·¶¨ÊÇ·ñ×Ö·û´®ÒÑ¾­½áÊø
		{
			StrFlg = 1;	//Ö¤Ã÷Ò»¸öÍêÕûµÄ×Ö·û´®ÒÑ¾­±»½ÓÊÕÍê±Ï
			StrData[StrId+1] = 0x0D;	//½«»»ÐÐ»Ø³µ²¹µ½ºó±ß£¬ÎªÁËÐÎ³ÉÍêÕûµÄ×Ö·û´®£¬±ãÓÚ×Ö·û´®º¯Êý²Ù×÷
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
//º¯ÊýÃû³Æ:main
//¹¦ÄÜ¸ÅÒª:Ö÷º¯Êý
//²ÎÊýËµÃ÷:ÎÞ
//º¯Êý·µ»Ø:int
//=============================================================================
int main(void)
{
	char *strPos = NULL;
	
	Sys_Init();
	Welcome();
 

	
	while (1)
	{	
		Detc_Str_Rev();		//¼ì²â²¢½ÓÊÕ×Ö·û´®(×Ö·û´®ÐèÒÔ»»ÐÐ»Ø³µÎª½áÎ²)
	  
		if(StrFlg == 1)
		{
			//StrData[]
			//StrId			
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





