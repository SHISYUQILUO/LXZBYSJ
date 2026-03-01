#include "lcd.h"
#include "LCDshow.h"
void LCD_show(void)
{
	Chinese_Show_one(10,160,16,32,0) ;//体
	Chinese_Show_one(40,160,17,32,0); //温
	Chinese_Show_one(10,120,6,32,0); //心
	Chinese_Show_one(40,120,7,32,0); //率
	Chinese_Show_one(10,80,8,32,0); //血
	Chinese_Show_one(40,80,9,32,0); //氧
	Chinese_Show_one(10,200,10,32,0);//姿
	Chinese_Show_one(40,200,11,32,0);//态
	
	Chinese_Show_one(1+5,10,44,32,0);  //基
	Chinese_Show_one(35+5,10,45,32,0); //于
	Chinese_Show_one(70+5,10,46,32,0); //物
	Chinese_Show_one(105+5,10,47,32,0);//联
	Chinese_Show_one(140+5,10,48,32,0);//网
	Chinese_Show_one(175+5,10,49,32,0);//的
	Chinese_Show_one(210+5,10,50,32,0);//便
	Chinese_Show_one(245+5,10,51,32,0); //携
	Chinese_Show_one(280+5,10,52,32,0); //式
	Chinese_Show_one(315+5,10,53,32,0); //心
	Chinese_Show_one(350+5,10,54,32,0);//率
	Chinese_Show_one(385+5,10,55,32,0);//检
	Chinese_Show_one(420+5,10,56,32,0);//测
  Chinese_Show_one(140+5,40,57,32,0);//和
	Chinese_Show_one(175+5,40,58,32,0);//定
	Chinese_Show_one(210+5,40,59,32,0);//位
	Chinese_Show_one(245+5,40,60,32,0); //系
	Chinese_Show_one(280+5,40,61,32,0); //统
		LCD_DrawLine(0, 75, 480, 75);  
		LCD_DrawLine(0, 76, 480, 76);   //  加粗线
		LCD_DrawLine(0, 117, 480, 117); //  第二条
		LCD_DrawLine(0, 157, 480, 157); //  第三条    横线
		LCD_DrawLine(0, 197, 480, 197); //  第四条
		LCD_DrawLine(0, 237, 480, 237); //  第五条
		
		
		LCD_DrawLine(0, 75, 0, 237);
		LCD_DrawLine(100, 75, 100, 237);
		LCD_DrawLine(310, 75, 310, 237);
		LCD_DrawLine(479, 75, 479, 237);
}

void LCD_show1(void)
{
	Chinese_Show_one(10,160,16,32,0) ;//体
	Chinese_Show_one(40,160,17,32,0); //温
	Chinese_Show_one(10,120,6,32,0); //心
	Chinese_Show_one(40,120,7,32,0); //率
	Chinese_Show_one(10,80,8,32,0); //血
	Chinese_Show_one(40,80,9,32,0); //氧
	Chinese_Show_one(10,200,10,32,0);//姿
	Chinese_Show_one(40,200,11,32,0);//态

	Chinese_Show_one(1+5,10,44,32,0);  //基
	Chinese_Show_one(35+5,10,45,32,0); //于
	Chinese_Show_one(70+5,10,46,32,0); //物
	Chinese_Show_one(105+5,10,47,32,0);//联
	Chinese_Show_one(140+5,10,48,32,0);//网
	Chinese_Show_one(175+5,10,49,32,0);//的
	Chinese_Show_one(210+5,10,50,32,0);//便
	Chinese_Show_one(245+5,10,51,32,0); //携
	Chinese_Show_one(280+5,10,52,32,0); //式
	Chinese_Show_one(315+5,10,53,32,0); //心
	Chinese_Show_one(350+5,10,54,32,0);//率
	Chinese_Show_one(385+5,10,55,32,0);//检
	Chinese_Show_one(420+5,10,56,32,0);//测
  Chinese_Show_one(140+5,40,48,32,0);//和
	Chinese_Show_one(175+5,40,49,32,0);//定
	Chinese_Show_one(210+5,40,50,32,0);//位
	Chinese_Show_one(245+5,40,51,32,0); //系
	Chinese_Show_one(280+5,40,52,32,0); //统

	
}
