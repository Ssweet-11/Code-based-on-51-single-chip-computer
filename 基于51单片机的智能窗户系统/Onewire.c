#include "Onewire.h"

bit OneWireRst()
{
   bit ack;
   EA=0;
   DS18B20=0;     //拉低总线，发复位脉冲
   Delay600us();  //480-960us 取600us
   DS18B20=1;  //释放总线
   Delay60us();  //15-60us 取60us
   ack=DS18B20; //读取IO口 18B20
   while(!DS18B20); //等待18B20释放总线，等待存在脉冲结束
   EA=1;
   return ack; 
}

void WriteOneWire(unsigned char dat)  // 0x01
{
   unsigned char tmp;
   EA=0;
   for(tmp=0x01;tmp!=0;tmp<<=1)	//0000 0010
   {
   	  DS18B20=0;     //拉低至少1us
	  _nop_();
	  _nop_();//1us
   	  if((dat & tmp)==0) //判断写0 还是写1
	  DS18B20=0;  
	  else 
	  DS18B20=1;  
		
	  Delay60us();
	  DS18B20=1;  //把总线释放掉
   }
   EA=1;
	 
}
unsigned char ReadOneWire()
{	
	unsigned char dat;
	unsigned char tmp;
	EA=0;
	for(tmp=0x01;tmp!=0;tmp<<=1)	  //0000 0101
	{								  //0000 0010  tmp
	 DS18B20=0;						  //  dat 0000 0001
	 _nop_();						  //	  1111 1101 1us
	 _nop_();
	 DS18B20=1;	//把总线释放掉
	 _nop_();
	 _nop_();
	 if(!DS18B20)
	 dat&=~tmp;  //其他位不变，最低位变
	 else 
	  dat|=tmp; 
	  Delay60us();
	}
	EA=1;
	return dat;
}