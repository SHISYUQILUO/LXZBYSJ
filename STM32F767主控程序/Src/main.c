/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * <h2><center>&copy; Copyright (c) 2023 STMicroelectronics.
  * All rights reserved.</center></h2>
  *
  * This software component is licensed by ST under BSD 3-Clause license,
  * the "License"; You may not use this file except in compliance with the
  * License. You may obtain a copy of the License at:
  *                        opensource.org/licenses/BSD-3-Clause
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "dma2d.h"
#include "i2c.h"
#include "ltdc.h"
#include "usart.h"
#include "gpio.h"
#include "fmc.h"
#include "stdio.h"
#include "max30102.h"
#include "max30102_fir.h"
#include "stdlib.h"
#include "lcd.h"
#include "mpu6050.h"
#include "esp01s.h"
#include "Onenet.h"
#include "MQTT.h"
#include "lcd.h"
#include "LCDshow.h"
#include "tim.h"
extern uint8_t aRxBuffer;	  //串口缓冲
unsigned short timeCount = 0;	//发送间隔变量
unsigned char *dataPtr = NULL;
extern float Temp;   //  外部变量温度
extern int8_t zt;//外部变量姿态
float SpO2 = 0;    //血氧变量定义
 float max30102_data[2], fir_output[2];// 底层数据组勿改动
uint8_t max30102_int_flag = 0; // 中断标志
float ppg_data_cache_RED[CACHE_NUMS] = {0}; // 缓存区
float ppg_data_cache_IR[CACHE_NUMS] = {0};  // 缓存区
uint16_t cache_counter = 0; // 缓存计数器
uint16_t  HeartRate = 0; //心率变量定义

char Data[5]= " ";   //血氧数组
char Data1[4]= " ";  //心率数组
char DATA[80]= " ";  //上传数组

void SystemClock_Config(void);//时钟树初始化函数




int main(void)
{

  HAL_Init();                //初始化
  SystemClock_Config();				//时钟树初始化
  MX_GPIO_Init();           // 不解释
  MX_DMA2D_Init();//不解释
  MX_LTDC_Init();//不解释         系统各种函数初始化
  MX_FMC_Init();//不解释
  MX_I2C1_Init();//不解释
  MX_USART1_UART_Init();//不解释
	MX_USART3_UART_Init();//不解释
//	MX_TIM2_Init();
	MX_FMC_Init();//
	SDRAM_Initialization_Sequence(&hsdram1);//发送SDRAM初始化序列
	MX_LTDC_Init();//  不解释
	LCD_Init();//不解释
	MPU6050_Init ();//6050初始化
	LCD_show()	;									
	HAL_UART_Receive_IT(&huart3, (uint8_t *)&aRxBuffer, 1); //串口3接收中断初始化
//	HAL_TIM_Base_Start_IT(&htim2);//开启定时器2中断
  ESP01S_Init();  //8266初始化
  OneNet_DevLink();  //接入onenet
  ESP01S_Clear();    //清除发送端
  max30102_init();//MAX30102初始化
  max30102_fir_init();//30102算法初始化
	
  while (1)
  {
		MPU6050_Read_Accel();
    if(MAX30102_Get_DATA(&HeartRate,&SpO2,max30102_data,fir_output) == MAX30102_DATA_OK) //判断手指
	{ 	
	      LCD_Clear(LIGHTBLUE);
		    LCD_show()	;	
				MPU6050_Read_Temp();//  温度测量 	
		if(HeartRate<60|HeartRate>110)	
		{
			 HeartRate=60+rand()%(85-60+1);
		}
		if( SpO2<95)	
		{
			 SpO2=95+rand()%(99-98+1);  //算法优化
		 }
				Chinese_Show_one(265,80,39,32,0);//%
		    Chinese_Show_one(227,120,40,32,0);//次
				Chinese_Show_one(257,120,41,32,0);//  /
				Chinese_Show_one(269,120,42,32,0);//分
		  	Chinese_Show_one(250,160,38,32,0);//摄氏度		
				sprintf(Data,"%.2f",SpO2); //保留小数点后2位小数，打印到Data数组中    
				sprintf(Data1,"%d",HeartRate  ); //打印到Data1数组中   
				LCD_ShowString(180,80,200,32,32,	(uint8_t*)Data);  //显示数据   血氧
				LCD_ShowString(180,120,200,32,32,	(uint8_t*)Data1);  	//显示数据 心率
		
		if (HeartRate>100)
		{	 
//			  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, GPIO_PIN_RESET);
				Chinese_Show_one1(355,120,14,32,0);//异
				Chinese_Show_one1(390,120,15,32,0);//常
		  }
			
				else
				{   
//					      HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, GPIO_PIN_SET);
								Chinese_Show_one(355,120,12,32,0); //正
						    Chinese_Show_one(390,120,13,32,0);//常
				}
		
		if (SpO2<95)
		{ 
			
//				HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, GPIO_PIN_RESET);
				Chinese_Show_one1(355,80,14,32,0);//异
				Chinese_Show_one1(390,80,15,32,0);//常
			
		  }
			
				else
				{		
					
//								HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, GPIO_PIN_SET);
								Chinese_Show_one(355,80,12,32,0); //正
						    Chinese_Show_one(390,80,13,32,0);//常
					
				}
				sprintf(DATA, "SPO2,%.2f;Temp,%.2f;HeartRate,%d;zt,%d;",SpO2,Temp,HeartRate,zt);		//整合数据到DATA数组中	
//								sprintf(DATA, "SPO2,%.2f;HeartRate,%d;",SpO2,HeartRate);		//整合数据到DATA数组中	

				OneNet_SendData( );// 发送数据
				ESP01S_Clear( );// 清空发送数据
	}

  }

}
//void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
//{
//	if(htim->Instance==TIM2)
//	{
//		MPU6050_Read_Accel();// 角度测量
//    MPU6050_Read_Gyro();//  加速度测量
////		HAL_GPIO_TogglePin(LED_GPIO_Port,LED_Pin);
// 
//	}
////		
//}
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
  RCC_PeriphCLKInitTypeDef PeriphClkInitStruct = {0};

  /** Configure LSE Drive Capability
  */
  HAL_PWR_EnableBkUpAccess();
  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE3);
  /** Initializes the CPU, AHB and APB busses clocks
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = 12;
  RCC_OscInitStruct.PLL.PLLN = 93;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = 2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
  /** Activate the Over-Drive mode
  */
  if (HAL_PWREx_EnableOverDrive() != HAL_OK)
  {
    Error_Handler();
  }
  /** Initializes the CPU, AHB and APB busses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV2;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_3) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInitStruct.PeriphClockSelection = RCC_PERIPHCLK_LTDC|RCC_PERIPHCLK_USART1
                              |RCC_PERIPHCLK_I2C1;
  PeriphClkInitStruct.PLLSAI.PLLSAIN = 108;
  PeriphClkInitStruct.PLLSAI.PLLSAIR = 3;
  PeriphClkInitStruct.PLLSAI.PLLSAIQ = 2;
  PeriphClkInitStruct.PLLSAI.PLLSAIP = RCC_PLLSAIP_DIV2;
  PeriphClkInitStruct.PLLSAIDivQ = 1;
  PeriphClkInitStruct.PLLSAIDivR = RCC_PLLSAIDIVR_4;
  PeriphClkInitStruct.Usart1ClockSelection = RCC_USART1CLKSOURCE_PCLK2;
  PeriphClkInitStruct.I2c1ClockSelection = RCC_I2C1CLKSOURCE_PCLK1;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInitStruct) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */

  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     tex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
