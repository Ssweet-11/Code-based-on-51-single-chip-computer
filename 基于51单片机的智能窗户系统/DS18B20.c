#include "DS18B20.h"

bit Start18B20()
{
  bit ack;
	//1 初始化
	ack =OneWireRst();
	if(ack==0)
	{
		//2 ROM指令
	  WriteOneWire(SKIP_ROM);
	  //3 功能指令 启动温度转换
		WriteOneWire(CONVERT_T);
	}
  return ~ack;
}

bit Read18B20(int *temp)
{
  bit ack;
	unsigned char MSB,LSB;
	//1 初始化
	ack =OneWireRst();
  if(ack==0)
	{
	   //2 ROM指令
	  WriteOneWire(SKIP_ROM);
	  //3 功能指令 读取温度转换
		WriteOneWire(READ_REGISTER);	
		//4 读转换结果 根据功能指令来确定
		LSB=ReadOneWire();
		MSB=ReadOneWire();
		*temp =((int)MSB<<8)+LSB;
	}
	return ~ack;
}
void Config18B20(unsigned char dat)
{
  bit ack;
	ack=OneWireRst();
	if(ack==0)
	{
	WriteOneWire(SKIP_ROM);
	WriteOneWire(WEITE_REGISTER);//功能指令
	WriteOneWire(0x4b);	
		WriteOneWire(0x00);
		WriteOneWire(dat);
	}

	ack=OneWireRst();
	if(ack==0)
	{
	WriteOneWire(SKIP_ROM);
	WriteOneWire(COPY_REGISTER );//功能指令 
	}
}
