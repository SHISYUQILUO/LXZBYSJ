#ifndef _ESP01_H_
#define _ESP01_H_

#define REV_OK		0	//接收完成标志
#define REV_WAIT	1	//接收未完成标志

void Air724_Init(void);
void Air724_Init2(void);
void Air724_Clear(void);
void Air724_SendData(unsigned char *data, unsigned short len);
unsigned char *Air724_GetIPD(unsigned short timeOut);

#endif

