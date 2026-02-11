/*
 *-----------------------------------------------------------------------------
 *               (C) Copyright 2022-2032, nbufe. All Rights Reserved 
 *-----------------------------------------------------------------------------
 * File name   : main.c
 * Description : 家用回水器
 * Author      : nbufe
 * Update date : 2024.1.1 
 *-----------------------------------------------------------------------------
 * Note        :
 *
 *
**/

/*----------------------------------------------------------------------------*/
/*                                 INCLUDES                                   */
/*----------------------------------------------------------------------------*/
#include "./SYSTEM/sys/sys.h"
#include "./SYSTEM/usart/usart.h"
#include "./SYSTEM/delay/delay.h"
#include "stdint.h"
#include "./BSP/LED/led.h"
#include "./BSP/EXTI/exti.h"
#include "./BSP/DHT11/dht11.h"
#include "./BSP/OLED/oled.h"

#include "./BSP/RTC/rtc.h"
#include "./BSP/G_TIMER/GeneralTIM.h"
#include "./BSP/G_TIMER/gtim_pwm.h"
#include "./BSP/key/key.h"
#include "./BSP/NTC/NTC.h"

#include "./BSP/DLCD/DLCD.h"
#include "./BSP/DS18B20/bsp_DS18B20.h"

/*----------------------------------------------------------------------------*/
/*                                DECLARATION                                 */
/*----------------------------------------------------------------------------*/

/* 私有变量 ------------------------------------------------------------------*/
/* 定义字符数组用于显示周 */
char* weekdays[] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saterday"};


/*----------------------------------------------------------------------------*/
/*                                   DATA                                     */
/*----------------------------------------------------------------------------*/
DHT11_Data_TypeDef DHT11_Data;
uint8_t i, DS18B20ID[8];
extern char dispnum[7];
const char shuzi[] = 
{
    0XAF, 0XA0, 0XCB, 0XE9, 0XE4, 0X6D, 0X6F, 0XA8, 0XEF, 0XED
};
/*----------------------------------------------------------------------------*/
/*                                 FUNCTION                                   */

/*----------------------------------------------------------------------------*/
/**
 * 功能: 
 * 参数: None
 * 返回: None
 * 说明: None
 */
int main(void)
{
	
    HAL_Init();                         /* 初始化HAL库 */
    SystemClock_Config(RCC_PLL_MUL9); 	/* 设置时钟, 72Mhz */
    Delay_Init(72);                     /* 延时初始化 */
	usart_init(115200);                 /* 串口1初始化 */
    Led_Init();                         /* LED初始化 */
	DHT11_Init();                       /* DHT11初始化 */
	OLED_I2C_Init();                    /* OLED I2C初始化 */
    OLED_Init();                        /* OLED初始化 */
    rtc_init();                         /* 初始化RTC */
	EXTI_Init();                        /* EXTI初始化 */
	Key_Init();
	GENERAL_TIMx_Init();				 /* 通用定时器初始化并配置PWM输出功能 */
	Temp_ADC_Init();
	ht1621_init();						//HT1621初始化
	ht1621_all_off(24);
	HAL_Delay(100);

    while(1)
    {
				tempsec1=calendar.sec%10;
				tempsec2=calendar.sec/10;
				write_ht1621(0x0d,shuzi[tempsec1]);//第八位数
				write_ht1621(0x0f,shuzi[tempsec2]|0x10);//第七位数		write_ht1621(0x0f,0x10);//边框x9
			
				tempmin1=calendar.min%10;
				tempmin2=calendar.min/10;
				write_ht1621(0x11,shuzi[tempmin1]|0x10);//第六位数
				write_ht1621(0x13,shuzi[tempmin2]);//第五位数
		
				hour1=calendar.hour%10;
				hour2=calendar.hour/10;	
				write_ht1621(0x17,shuzi[hour1]);//第三位数
				write_ht1621(0x19,shuzi[hour2]);//第二位数
		
				uint8_t date1=calendar.date%10;
				uint8_t date2=calendar.date/10;	
				
				uint8_t month1=calendar.month%10;
				uint8_t month2=calendar.month/10;

				uint8_t week1=calendar.week%10;
				write_ht1621(0x1B,shuzi[week1]|0x10);//第一位数
				write_ht1621_4(0x00,0x80);//WEEKx1
				
//				DS18B20_GetTemp_MatchRom(DS18B20ID);
//				temperature=DS18B20_GetTemp_MatchRom(DS18B20ID);
				
//				uint8_t temperatureC1=temperature%10;
//				uint8_t temperatureC2=temperature/10;
//				write_ht1621(0x05,shuzi[temperatureC2]);//第九位数
//				write_ht1621(0x03,shuzi[temperatureC1]|0x10);//第十位数加度  write_ht1621(0x02,0x01);//x39
		
//		
////		uint8_t temperatureF1=(temperature/5*9+32)%10;
////		uint8_t temperatureF2=(temperature*1.8+32)/10;
////		write_ht1621(0x05,shuzi[temperatureF2]|0x10);//第九位数加华氏度  //x40	
////		write_ht1621(0x03,shuzi[temperatureF1]);//第十位数
//			


////			
////		write_ht1621(0x08,0x80);		//风扇旋转x22
////		HAL_Delay(100);
////		write_ht1621(0x08,0x40);		//风扇旋转x23
////		HAL_Delay(100);
////		write_ht1621(0x08,0x04);		//风扇旋转x19
////		HAL_Delay(100);
////		write_ht1621(0x08,0x02);        //风扇旋转x20
//		
//		
////		HAL_Delay(100);
////		write_ht1621(0x08,0x01);//图标判定x21	加热标志
//		
//		if(calendar.hour>=4&&calendar.hour<8)
//		{
//			write_ht1621(0x07,0x80);//时间图标判定x29清晨
//		}
//		else if(calendar.hour>=8&&calendar.hour<11)
//		{
//			write_ht1621(0x07,0x40);//时间图标判定x28早晨
//		}
//		else if(calendar.hour>=11&&calendar.hour<13)
//		{
//			write_ht1621(0x07,0x20);//时间图标判定x27正午
//		}
//		else if(calendar.hour>=13&&calendar.hour<17)
//		{
//			write_ht1621(0x07,0x10);//时间图标判定x26下午
//		}
//		else if(calendar.hour>=17&&calendar.hour<22)
//		{
//			write_ht1621(0x08,0x10);//时间图标判定x25傍晚
//		}
//		else if(calendar.hour>=22&&calendar.hour<=24)
//		{
//			write_ht1621(0x08,0x20);//时间图标判定x24晚上
//		}
//		else if(calendar.hour>0&&calendar.hour<=4)
//		{
//			write_ht1621(0x08,0x20);//时间图标判定x24晚上
//		}
//		
		
		
		
//		write_ht1621(0x01,0x01);//OUTSIDEx34
//		write_ht1621(0x01,0x02);//WATERx35
//		write_ht1621(0x01,0x04);//ROOMx36
//		temperature=DS18B20_GetTemp_MatchRom(DS18B20ID);
		
//		/* 打印通过 DS18B20 序列号获取的温度值 */
//		printf("获取该序列号器件的温度：%.1f\n",temperature);
//		/* 1s 读取一次温度值 */		
		
		
//			temperature=DS18B20_GetTemp_MatchRom(DS18B20ID);
//			/* 打印通过 DS18B20 序列号获取的温度值 */
//			printf("获取该序列号器件的温度：%.1f\n",temperature);
			/* 1s 读取一次温度值 */
		
		
//		write_ht1621(0x08,0x20);//时间图标判定x24
//		HAL_Delay(100);
//		write_ht1621(0x08,0x10);//时间图标判定x25
//		
//		HAL_Delay(100);
//		write_ht1621(0x07,0x10);//时间图标判定x26
//		HAL_Delay(100);
//		write_ht1621(0x07,0x20);//时间图标判定x27
//		HAL_Delay(100);
//		write_ht1621(0x07,0x40);//时间图标判定x28
//		HAL_Delay(100);
//		write_ht1621(0x07,0x80);//时间图标判定x29
			
//		write_ht1621(0x08,0x08);//设置图标x18
//		write_ht1621(0x09,0x01);//设置图标x17
//		write_ht1621(0x09,0x02);//设置图标x16
//		write_ht1621(0x09,0x04);//设置图标x15

//		write_ht1621(0x09,0x08);//设置图标x14
//		write_ht1621(0x0A,0x08);//设置图标x13

//		write_ht1621(0x01,0x10);//图标x33
//		write_ht1621(0x01,0x20);//图标x32
//		write_ht1621(0x01,0x40);//图标x31
//		write_ht1621(0x01,0x80);//图标x30

//		write_ht1621(0x01,0x08);//x37
//		write_ht1621(0x00,0x10);//x38
//		write_ht1621(0x02,0x01);//x39
//		write_ht1621(0x04,0x01);//x40
//		write_ht1621(0x00,0x80);//WEEKx1
//		write_ht1621(0x00,0x40);//FUNCx2
//		write_ht1621(0x00,0x20);//RSIDx3
//		write_ht1621(0x0c,0x01);//小℃x4
//		write_ht1621(0x0c,0x02);//SECx5
//		write_ht1621(0x0c,0x04);//小℉x6
//		write_ht1621(0x0c,0x08);//MINx7

//		write_ht1621(0x0A,0x01);//%x10
//		write_ht1621(0x0A,0x02);//AHx11
//		write_ht1621(0x0A,0x04);//SETx12
			
//		temperature=DS18B20_GetTemp_MatchRom(DS18B20ID);
//		/* 打印通过 DS18B20 序列号获取的温度值 */
//		printf("获取该序列号器件的温度：%.1f\n",temperature);
//		/* 1s 读取一次温度值 */
//		
			
//			HAL_Delay(1000);
//		ht1621_all_off(24);
	//		HAL_Delay(1000);
	//		write_ht1621(0x14,shuzi[calendar.sec]);
	//		//write_ht1621(0x19,0xff);
	//		HAL_Delay(1000);
	//		ht1621_all_off(24);
			HAL_Delay(10);
	//		ht1621_all_on(24);
	//		HAL_Delay(15000);
		

    }
}


/*----------------------------------------------------------------------------*/
/*                END OF FLIE         (C) COPYRIGHT nbufe                     */
/*----------------------------------------------------------------------------*/

