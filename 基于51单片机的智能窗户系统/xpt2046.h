#ifndef _xpt2046_H
#define _xpt2046_H
 #include <reg52.h>

#include "public.h"

 
//管脚定义
sbit DOUT = P2^5;	  //输出
sbit CLK  = P2^1;	  //时钟
sbit DIN  = P2^0;	  //输入
sbit CS   = P3^7;	  //片选
 
 
//函数声明
u16 xpt2046_read_adc_value(u8 cmd);
 
#endif