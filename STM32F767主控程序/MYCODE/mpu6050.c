#include "mpu6050.h"
#include "i2c.h"
#include "main.h"
#include "stdio.h"
#include "lcd.h"
#include "usart.h"

//C库
#include <string.h>
#include <stdio.h>
#include <string.h>

int16_t Accel_X_RAW = 0;
int16_t Accel_Y_RAW = 0;
int16_t Accel_Z_RAW = 0;
//***********************???***********************//
int16_t Gyro_X_RAW = 0;
int16_t Gyro_Y_RAW = 0;
int16_t Gyro_Z_RAW = 0;
int16_t Temp_RAW = 0;
float Ax,Ay,Az,Gx,Gy,Gz;    //??????????????
float Temp;
int8_t zt;
char Data2[5]= " ";
void MPU6050_Init(void)
{
 
	uint8_t check,Data;

	HAL_I2C_Mem_Read (&hi2c1 ,MPU6050_ADDR,WHO_AM_I_REG,1,&check ,1,1000);
	if(check == 104)	
	{
		Data = 0;
		HAL_I2C_Mem_Write (&hi2c1 ,MPU6050_ADDR ,PWR_MGMT_1_REG ,1,&Data ,1,1000);
//		HAL_Delay (500);HAL_Delay (500);HAL_Delay (500);
		Data = 0x07;
		HAL_I2C_Mem_Write (&hi2c1 ,MPU6050_ADDR ,SMPLRT_DIV_REG ,1 ,&Data,1,1000);
//		HAL_Delay (500);HAL_Delay (500);HAL_Delay (500);
		Data = 0x00;
		HAL_I2C_Mem_Write (&hi2c1 ,MPU6050_ADDR, ACCEL_CONFIG_REG, 1, &Data, 1, 1000);
//		HAL_Delay (500);HAL_Delay (500);HAL_Delay (500);
		Data = 0x00;
		HAL_I2C_Mem_Write (&hi2c1 ,MPU6050_ADDR, GYRO_CONFIG_REG, 1, &Data, 1, 1000);
//		HAL_Delay (500);HAL_Delay (500);HAL_Delay (500);
	}
}
//************************************????????*************************************//
void MPU6050_Read_Accel(void)
{
	uint8_t Rec_Data[6];
	//Read 6 BYTES of data starting from ACCEL_XOUT_H register
	HAL_I2C_Mem_Read (&hi2c1 ,MPU6050_ADDR ,ACCEL_XOUT_H_REG ,1,Rec_Data ,6,1000);
	Accel_X_RAW = (int16_t )(Rec_Data [0] <<8 | Rec_Data [1]);
	Accel_Y_RAW = (int16_t )(Rec_Data [2] <<8 | Rec_Data [3]);
	Accel_Z_RAW = (int16_t )(Rec_Data [4] <<8 | Rec_Data [5]);
	Ax = Accel_X_RAW/16384.0;
	Ay = Accel_Y_RAW/16384.0;
	Az = Accel_Z_RAW/16384.0;
	if(Ay>=0.7|Ay<=-0.7)
			{
			
			HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, GPIO_PIN_RESET);
						Chinese_Show_one1(355,200,14,32,0);//异
						Chinese_Show_one1(390,200,15,32,0);//常
						zt=1;
		  }	
			
				else
				{
								
								HAL_GPIO_WritePin(GPIOC, GPIO_PIN_8, GPIO_PIN_SET);
								Chinese_Show_one(355,200,12,32,0); //正
						    Chinese_Show_one(390,200,13,32,0);//常
						   zt=0;
				}

}


void MPU6050_Read_Temp(void )
{    uint8_t buf[2]; 
    short raw;
//	float Temp;
	HAL_I2C_Mem_Read(&hi2c1,MPU6050_ADDR,TEMP_OUT_H_REG,1,buf,2,1000); 
  raw=((uint16_t)buf[0]<<8)|buf[1];  
	Temp=36.53+((double)raw)/340+7; 
	sprintf(Data2,"%.1f",Temp); //保留小数点后3位小数，打印到Data数组中 
	LCD_ShowString(180,160,150,32,32,	(uint8_t*)Data2); //显示体温
	Chinese_Show_one(250,160,38,32,0);//摄氏度
	if(Temp>37)
	 {
						
							LCD_ShowString1(180,160,150,32,32,	(uint8_t*)Data2); //显示体温
							Chinese_Show_one1(355,160,14,32,0);//异
						  Chinese_Show_one1(390,160,15,32,0);//常
	 }
	 else 
	 {
						
	 		        LCD_ShowString(180,160,150,32,32,	(uint8_t*)Data2); //显示体温
	 					  Chinese_Show_one(355,160,12,32,0); //正
						  Chinese_Show_one(390,160,13,32,0);//常
	 
	 }
}