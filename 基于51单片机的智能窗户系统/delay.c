#include "delay.h"

void delay(uint n)
{  
	uint x,y; 
   for(x=n;x>0;x--) 
       for(y=110;y>0;y--); 
} 
void Delay600us()		//@12.000MHz
{
	unsigned char i, j;

	i = 2;
	j = 39;
	do
	{
		while (--j);
	} while (--i);
}
void Delay60us()		//@12.000MHz
{
	unsigned char i;

	_nop_();
	i = 27;
	while (--i);
}