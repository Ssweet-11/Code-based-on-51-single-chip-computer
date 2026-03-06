#ifndef _public_H
#define _public_H
 
#include "reg52.h"
 
#define  u16 unsigned int	//对系统默认数据类型进行重定义
#define  u8  unsigned char
#define  u32 unsigned long
 
void delay_10us(u16 ten_us);
void delay_ms(u16 ms);
 
#endif