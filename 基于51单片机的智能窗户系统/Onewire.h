#include <reg52.h>
#include "delay.h"
#include <intrins.h>
#ifndef __ONEWIRE_H__
#define __ONEWIRE_H__
sbit DS18B20=P2^2;
bit OneWireRst();
unsigned char ReadOneWire();
void WriteOneWire(unsigned char dat);
#endif