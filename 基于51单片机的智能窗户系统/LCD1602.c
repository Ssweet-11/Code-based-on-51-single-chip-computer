#include  <reg52.h>
#include "LCD1602.h"
#include <intrins.h>
sbit LCD_RS=P3^5;
sbit LCD_RW=P3^6;
sbit LCD_EN=P3^4;
#define LCD_DataPort P0
void Delay1ms()		//@11.0592MHz
{
	unsigned char i, j;
	_nop_();
	i = 2;
	j = 199;
	do
	{
		while (--j);
	} while (--i);
}
//写指令函数
void LCD_WriteCommand(unsigned char Command)  
{
  LCD_RS=0;   //设置 指令模式
	LCD_RW=0;  //设置  写的模式
	LCD_DataPort=Command;	
	LCD_EN=1;
  Delay1ms();	
  LCD_EN=0;
	Delay1ms();	
}
//写指数据函数
void LCD_WriteData(unsigned char Data)
{
  LCD_RS=1;   //设置 数据模式
	LCD_RW=0;  //设置  写的模式
	LCD_DataPort=Data;	
	LCD_EN=1;
  Delay1ms();	
  LCD_EN=0;
	Delay1ms();	
}
//初始化函数
void LCD_Init()
{
  LCD_WriteCommand(0x38); //配置八位数据接口
	LCD_WriteCommand(0x0c); //显示开，光标关，闪烁开
	LCD_WriteCommand(0x06); //光标加1，画面不动
	LCD_WriteCommand(0x01); //清屏
}
//显示光标
void LCD_SetCursor(unsigned char Line,unsigned char Columu)
{
  if(Line==0)
	{
	  LCD_WriteCommand(0x80|(Columu-1));
	}
	else
	{
	  LCD_WriteCommand(0x80|(Columu-1)+0x40);
	}
}
//显示字符的函数
void LCD_Showchar(unsigned char Line,unsigned char Columu,unsigned char Char)
{
	LCD_SetCursor(Line,Columu);
  LCD_WriteData(Char);
}
//显示字符串 的函数	 
void LCD_ShowStr(unsigned char Line,unsigned char Columu,unsigned char *str)
{
	 unsigned char i;
  LCD_SetCursor(Line,Columu);
	for(i=0;str[i]!='\0';i++)
	{
	   LCD_WriteData(str[i]);
	}
}
//显示次方的函数
int LCD_Pow(int x,int y)
{
  unsigned char i;
	int result=1;
	for(i=0;i<y;i++)
  {
	  result*=x;
	}
  return result;
}
//显示数字的函数
void LCD_ShowNum(unsigned char Line,unsigned char Columu,unsigned int Num,unsigned int Length)
{
  unsigned int i;
	LCD_SetCursor(Line,Columu);
	for(i=Length;i>0;i--)
	{
	LCD_WriteData('0'+Num/LCD_Pow(10,i-1)%10);
	}

}
/*********************************************************/
// 液晶输出数字(0-99)
/*********************************************************/
void LcdPrintNum(unsigned char num)
{
	LCD_WriteData(num/10+48);		// 十位
	LCD_WriteData(num%10+48); 		// 个位
}

/*********************************************************/
// 液晶光标定位函数
/*********************************************************/
void LcdGotoXY(unsigned char line,unsigned char column)
{
	// 第一行
	if(line==0)        
		LCD_WriteCommand(0x80+column); 
	// 第二行
	if(line==1)        
		LCD_WriteCommand(0x80+0x40+column); 
}
//精度转换函数
 unsigned char IntegerToStr(long dat,unsigned char *str)
 {
   unsigned char i=0;
   unsigned char len=0;
   unsigned char buf[6];
   if (dat<0)
   {
   	 dat=-dat;
	 *str++='-';
	 len++;
   }
   do 
   {
   	 buf[i++]=dat%10+'0';  //dat%10+0x30;  buf[0]='8',buf[1]='7',buf[2]='6'
   	dat/=10;
   }
   while(dat>0);
   len+=i;
   while(i-->0)
   {
   	*str++=buf[i];
   }
   *str='\0';
   return len;
 }