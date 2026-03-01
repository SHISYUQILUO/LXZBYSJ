#ifndef __mpu6050_H
#define __mpu6050_H
 
/*******************************以下根据实际情况设置*******************************/
#include "main.h"
//***************************************MPU6050???***********************************//
#define MPU6050_ADDR 0xD0
//*******************************???????????????**************************//
#define SMPLRT_DIV_REG 0x19
#define GYRO_CONFIG_REG 0x1B
#define ACCEL_CONFIG_REG 0x1c
#define ACCEL_XOUT_H_REG 0x3B
#define TEMP_OUT_H_REG 0x41
#define GYRO_XOUT_H_REG 0x43
#define PWR_MGMT_1_REG 0x6B   //????1???
#define WHO_AM_I_REG 0x75   
//************************????*********************//
extern float Temp;
void MPU6050_Init(void);
void MPU6050_Read_Accel(void);
void MPU6050_Read_Gyro(void );
void MPU6050_Read_Temp(void );

#endif /* __mpu6050_H */
