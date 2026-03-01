
//单片机头文件
#include "main.h"

//网络设备驱动
#include "esp01.h"

//硬件驱动
#include "usart.h"

//C库
#include <string.h>
#include <stdio.h>
#include <string.h>
 


unsigned char Air724_buf[128];
unsigned short Air724_cnt = 0, Air724_cntPre = 0;

uint8_t aRxBuffer;			//接收中断缓冲
//==========================================================
//	函数名称：	Air724_Clear
//
//	函数功能：	清空缓存
//
//	入口参数：	无
//
//	返回参数：	无
//
//	说明：		
//==========================================================
void Air724_Clear(void)
{

	memset(Air724_buf, 0, sizeof(Air724_buf));
	Air724_cnt = 0;

}

//==========================================================
//	函数名称：	Air724_WaitRecive
//
//	函数功能：	等待接收完成
//
//	入口参数：	无
//
//	返回参数：	REV_OK-接收完成		REV_WAIT-接收超时未完成
//
//	说明：		循环调用检测是否接收完成
//==========================================================
_Bool Air724_WaitRecive(void)
{

	if(Air724_cnt == 0) 							//如果接收计数为0 则说明没有处于接收数据中，所以直接跳出，结束函数
		return REV_WAIT;
		
	if(Air724_cnt == Air724_cntPre)				//如果上一次的值和这次相同，则说明接收完毕
	{
		Air724_cnt = 0;							//清0接收计数
			
		return REV_OK;								//返回接收完成标志
	}
		
	Air724_cntPre = Air724_cnt;					//置为相同
	
	return REV_WAIT;								//返回接收未完成标志

}

//==========================================================
//	函数名称：	Air724_SendCmd
//
//	函数功能：	发送命令
//
//	入口参数：	cmd：命令
//				res：需要检查的返回指令
//
//	返回参数：	0-成功	1-失败
//
//	说明：		
//==========================================================
_Bool Air724_SendCmd(char *cmd, char *res)
{
	
	unsigned char timeOut = 200;

	Usart_SendString(huart2, (unsigned char *)cmd, strlen((const char *)cmd));
	
	while(timeOut--)
	{
		if(Air724_WaitRecive() == REV_OK)							//如果收到数据
		{
			if(strstr((const char *)Air724_buf, res) != NULL)		//如果检索到关键词
			{
				Air724_Clear();									//清空缓存
				
				return 0;
			}
		}
		
		HAL_Delay(10);
	}
	
	return 1;

}

//==========================================================
//	函数名称：	Air724_SendData
//
//	函数功能：	发送数据
//
//	入口参数：	data：数据
//				len：长度
//
//	返回参数：	无
//
//	说明：		
//==========================================================
void Air724_SendData(unsigned char *data, unsigned short len)
{

	char cmdBuf[32];
	
	Air724_Clear();								//清空接收缓存
	sprintf(cmdBuf, "AT+CIPSEND=%d\r\n", len);		//发送命令
	if(!Air724_SendCmd(cmdBuf, ">"))				//收到‘>’时可以发送数据
	{
		Usart_SendString(huart2, data, len);		//发送设备连接请求数据
	}

}

//==========================================================
//	函数名称：	Air724_GetIPD
//
//	函数功能：	获取平台返回的数据
//
//	入口参数：	等待的时间(乘以10ms)
//
//	返回参数：	平台返回的原始数据
//
//	说明：		不同网络设备返回的格式不同，需要去调试
//				如Air724的返回格式为	"+IPD,x:yyy"	x代表数据长度，yyy是数据内容
//==========================================================
//unsigned char *Air724_GetIPD(unsigned short timeOut)
//{

//	char *ptrIPD = NULL;
//	
//	do
//	{
//		if(Air724_WaitRecive() == REV_OK)								//如果接收完成
//		{
//			ptrIPD = strstr((char *)Air724_buf, "IPD,");				//搜索“IPD”头
//			if(ptrIPD == NULL)											//如果没找到，可能是IPD头的延迟，还是需要等待一会，但不会超过设定的时间
//			{
//				//UsartPrintf(USART_DEBUG, "\"IPD\" not found\r\n");
//			}
//			else
//			{
//				ptrIPD = strchr(ptrIPD, ':');							//找到':'
//				if(ptrIPD != NULL)
//				{
//					ptrIPD++;
//					return (unsigned char *)(ptrIPD);
//				}
//				else
//					return NULL;
//				
//			}
//		}
//		
//		HAL_Delay(5);
//    timeOut--;		//延时等待
//	} while(timeOut>0);
//	
//	return NULL;														//超时还未找到，返回空指针

//}

//==========================================================
//	函数名称：	Air724_Init
//
//	函数功能：	初始化Air724
//
//	入口参数：	无
//
//	返回参数：	无
//
//	说明：		
//==========================================================
void Air724_Init(void)
{
	
	
	Air724_Clear();
	
	UsartPrintf(USART_DEBUG, "0.AT\r\n");
	while(Air724_SendCmd("AT\r\n", "OK"))
		HAL_Delay(500);
	
	Air724_SendCmd("AT+CGMI\r\n", "");
		UsartPrintf(USART_DEBUG, "1. RST\r\n");
        HAL_Delay(500);	
		Air724_SendCmd("AT+CGMR\r\n", "");
		UsartPrintf(USART_DEBUG, "2\r\n");
        HAL_Delay(500);	
		Air724_SendCmd("AT+CPIN?\r\n", "");
		UsartPrintf(USART_DEBUG, "3\r\n");
        HAL_Delay(500);	
		Air724_SendCmd("AT+CSQ\r\n", "");
		UsartPrintf(USART_DEBUG, "4\r\n");
        HAL_Delay(500);	
		Air724_SendCmd("AT+CREG?\r\n", "");
		UsartPrintf(USART_DEBUG, "5\r\n");
        HAL_Delay(500);	
		Air724_SendCmd("AT+CGATT?\r\n", "");
		UsartPrintf(USART_DEBUG, "6\r\n");
        HAL_Delay(500);	
			Air724_SendCmd("AT+SETVOLTE=1\r\n", "");
		UsartPrintf(USART_DEBUG, "7\r\n");
        HAL_Delay(500);	
		Air724_SendCmd("ATD18360345409\r\n", "");
//						Air724_SendCmd("ATD17516029129\r\n", "");
//		Air724_SendCmd("ATD13783950821\r\n", "");
						
		UsartPrintf(USART_DEBUG, "cheng gong bo da\r\n");
        HAL_Delay(500);	
}



void Air724_Init2(void)
{
	
	
	Air724_Clear();
	
	UsartPrintf(USART_DEBUG, "0. AT\r\n");
	while(Air724_SendCmd("AT\r\n", "OK"))
		HAL_Delay(50);
	
	Air724_SendCmd("AT+CGMI\r\n", "");
		UsartPrintf(USART_DEBUG, "1. RST\r\n");
        HAL_Delay(50);	
		Air724_SendCmd("AT+CGMR\r\n", "");
		UsartPrintf(USART_DEBUG, "2\r\n");
        HAL_Delay(50);	
		Air724_SendCmd("AT+CPIN?\r\n", "");
		UsartPrintf(USART_DEBUG, "3\r\n");
        HAL_Delay(50);	
		Air724_SendCmd("AT+CSQ\r\n", "");
		UsartPrintf(USART_DEBUG, "4\r\n");
        HAL_Delay(50);	
		Air724_SendCmd("AT+CREG?\r\n", "");
		UsartPrintf(USART_DEBUG, "5\r\n");
        HAL_Delay(50);	
		Air724_SendCmd("AT+CGATT?\r\n", "");
		UsartPrintf(USART_DEBUG, "6\r\n");
        HAL_Delay(50);	
			Air724_SendCmd("AT+SETVOLTE=1\r\n", "");
		UsartPrintf(USART_DEBUG, "7\r\n");
        HAL_Delay(50);	
						Air724_SendCmd("AT+CHUP\r\n", "");
		UsartPrintf(USART_DEBUG, "cheng gong gua duan\r\n");
        HAL_Delay(50);	
}

/* USER CODE BEGIN 4 */
 
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  
    UNUSED(huart);
 
	if(Air724_cnt >= sizeof(Air724_buf))  //溢出判断
	{
		Air724_cnt = 0;
		memset(Air724_buf,0x00,sizeof(Air724_buf));
		HAL_UART_Transmit(&huart1, (uint8_t *)"接收缓存溢出", 10,0xFFFF); 	      
	}
	else
	{
		Air724_buf[Air724_cnt++] = aRxBuffer;   //接收数据转存	

 	}
	
	HAL_UART_Receive_IT(&huart2, (uint8_t *)&aRxBuffer, 1);   //再开启接收中断
}


/* USER CODE END 4 */

