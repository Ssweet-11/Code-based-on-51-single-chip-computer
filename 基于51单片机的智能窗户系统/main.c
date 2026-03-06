#include "public.h"
#include "xpt2046.h"
#include "LCD1602.h"
#include "DS18B20.h"
#include "Onewire.h"
#include "delay.h"
 
 unsigned char ack;
unsigned char flag;
int temp; //保存接收温度数据
int intTemp,decTemp;//分离温度数据的整数部分与小数部分
unsigned char str[12];//保存数据转字符串
unsigned char len;

void temper_dis();
void Timer0Init(void);
uchar light_limit=40;
uchar temper=20;
uchar  smog=10;

u16 adc_value=0;
u16 adc_value_YW=0;
float adc_vol;  //ADC电压值
float adc_vol_yw;

//步进电机部分
sbit key1=P3^2;
sbit key2=P3^3;
sbit in1=P1^0;
sbit in2=P1^1;
sbit in3=P1^2;
sbit in4=P1^3;
sbit yudi=P1^4;
sbit RELAY=P1^5;//继电器引脚
bit direction;
bit flag1;//步进电机标志位

u8 num=1;//总模式切换标志
sbit key3=P3^1;//模式切换按键
u8 flag3;
#define A0 in4=1;in3=0;in2=0;in1=0
#define A1 in4=1;in3=1;in2=0;in1=0
#define A2 in4=0;in3=1;in2=0;in1=0
#define A3 in4=0;in3=1;in2=1;in1=0
#define A4 in4=0;in3=0;in2=1;in1=0
#define A5 in4=0;in3=0;in2=1;in1=1
#define A6 in4=0;in3=0;in2=0;in1=1
#define A7 in4=1;in3=0;in2=0;in1=1
#define A8 in4=0;in3=0;in2=0;in1=0 
u32 beats;
void Timer0_init();
void StartMotor(u32 angel);
void Delay_ms(u8 t);
void delayms(unsigned int t);

// 定义系统模式
#define MODE_AUTO 1
#define MODE_MANUAL 2


unsigned char device_status = 0;        //设备状态 关闭为0，开启为1




void main()
{	
    Timer0Init();
    LCD_Init();
    LCD_ShowStr(0,1,"GQ:");
    LCD_ShowStr(0,8,"TEM:");
		LCD_ShowStr(1,1,"YW:");
    Config18B20(0x1f);
	   Start18B20();
    
    delay(800);
	while(1)
	{		
        if(num==1)
        {
             temper_dis();	
            adc_value=xpt2046_read_adc_value(0x94);//测量电位器
            adc_vol=adc_value/4096.0;//将读取的AD值转换为电压
            adc_value=100-adc_vol*100;//放大10倍，即保留小数点后一位
            LCD_WriteCommand(0x84);  
            LCD_WriteData('0'+adc_value/10);     
            LCD_WriteData('0'+adc_value%10);
            LCD_WriteData('%');
            delay(5);
            
            
            adc_value_YW=xpt2046_read_adc_value(0xE4);//测量电位器      
            adc_vol_yw=adc_value_YW/4096.0;
            adc_value_YW=adc_vol_yw*100;    
            LCD_WriteCommand(0xc4);        
            LCD_WriteData('0'+adc_value_YW/10);     
            LCD_WriteData('0'+adc_value_YW%10);
            LCD_WriteData('%');
             delay(5);   
            

    if (adc_value_YW > 20) {
      
        if (device_status == 0) { 
            direction = 0;    
            StartMotor(90);   
            delay(10);        
            LCD_ShowStr(1, 9, "ON "); 
            RELAY = 1;        
            device_status = 1;
        }
    } 
    else {
       
        if ((adc_value > 30 && adc_value < 70) && (yudi == 1)) {
            if (device_status == 0) { 
                direction = 0;
                StartMotor(90);
                delay(10);
                LCD_ShowStr(1, 9, "ON ");
                device_status = 1;
            }
        } 
        else {
          
            if (device_status == 1) { 
                direction = 1;    
                StartMotor(90);   
                delay(10);        
                LCD_ShowStr(1, 9, "OFF"); 
                RELAY = 0;        
                device_status = 0;
            }
        }
    }



   
			if(!key3)
            {
              delay(5);
                if(!key3)
                {
									LCD_ShowStr(1,13,"SD");
                   num++;   
                  if(num>2)num=1;                
                }
            }while(!key3);
       }
            if(num==2)
            {
                
                 if(!key3)
                {
                  delay(5);
                    if(!key3)
                    {
											LCD_ShowStr(1,13,"ZD");
                       num++;   
                      if(num>2)num=1;                
                    }
                }while(!key3);
 

								
             temper_dis();	
            adc_value=xpt2046_read_adc_value(0x94);//测量电位器
            adc_vol=adc_value/4096.0;//将读取的AD值转换为电压
            adc_value=100-adc_vol*100;//放大10倍，即保留小数点后一位
            LCD_WriteCommand(0x84);  
            LCD_WriteData('0'+adc_value/10);     
            LCD_WriteData('0'+adc_value%10);
            LCD_WriteData('%');
            delay(5);
     
            adc_value_YW=xpt2046_read_adc_value(0xE4);//测量电位器      
            adc_vol_yw=adc_value_YW/4096.0;
            adc_value_YW=adc_vol_yw*100;    
            LCD_WriteCommand(0xc4);        
            LCD_WriteData('0'+adc_value_YW/10);     
            LCD_WriteData('0'+adc_value_YW%10);
            LCD_WriteData('%');
             delay(5);
                      if(!key1)   //逆时针，表示关窗
                 { 
                     delay(5);
                     if(!key1)
                     {
                         direction=1;
                     StartMotor(90);	
                     delay(10);
                     LCD_ShowStr(1,9,"OFF");
                     }
                 }while(!key1);
                 
                    if(!key2)    //顺时针，表示开窗
                     { delay(5);
                        if(!key2) 
                        {
                         direction=0;
                      StartMotor(90);	
                         delay(10);
                         LCD_ShowStr(1,9,"ON ");
                        }
                     }	while(!key2);                    
            }
        
        
	}		
}

void temper_dis()
{

		ack=Read18B20(&temp);
 if(ack)
 {
	 intTemp = temp >>4;//保留整数部分
	 decTemp = temp & 0x0f;
	 len=IntegerToStr(intTemp,str);
	 str[len++]='.';
	 
	 decTemp=(decTemp*100)/16; //*0.0625
	 str[len++]=decTemp/10+'0';
		str[len++]=decTemp%10+'0';

	 str[len]='\0';
    LCD_ShowStr(0,12,str);		 
     LCD_ShowStr(0,16,"C");
 }
	Start18B20();	
 delay(500);


}



void Timer0Init() //2ms 定时=2000us  11.0592M
{
   TMOD|=0X01;
	 TH0=(65536-1843)/256;
	 TL0=(65536-1843)%256;
   ET0=1;
	 TR0=1;
    EA=1;
}

void Timer0() interrupt 1
{
    static unsigned int time0Cnt=0;
    
   static u8 i=0;
     unsigned int j=0;  
    
    time0Cnt++;
  
	 TH0=(65536-1843)/256;
	 TL0=(65536-1843)%256;
	j++;if(j>=250)
	{j=0;flag1=1;}
    
     if(time0Cnt>=300)
  {
  	 time0Cnt=0;
	 flag=1;
  }
  
  if(beats!=0) //节拍数不等于0则产生驱动节拍
	{
		 if(direction==1)
		 {	switch(i)
			 {
			 case 0: A0; beats--;i++;break;	//顺时针转	
			 case 1: A1; beats--;i++;break;	
			 case 2: A2; beats--;i++;break;	
			 case 3: A3; beats--;i++;break;	
			 case 4: A4; beats--;i++;break;	
			 case 5: A5; beats--;i++;break;	
			 case 6: A6; beats--;i++;break;	
			 case 7: A7; beats--;i=0;break;			
			 }	     			 
		 }
			else
			{  
				switch(i)		
				{
			 case 0: A7; beats--;i++;break;	//逆时针转
			 case 1: A6; beats--;i++;break;	
			 case 2: A5; beats--;i++;break;	
			 case 3: A4; beats--;i++;break;	
			 case 4: A3; beats--;i++;break;	
			 case 5: A2; beats--;i++;break;	
			 case 6: A1; beats--;i++;break;	
			 case 7: A0; beats--;i=0;break;	
			  } 
			}	 	
		}	  
 else
	{
			A8;
			TR0=0;			
	}	

}
/*步进电机启动函数,angel需转过的角度*/
void StartMotor(u32 angel)
{
   EA=0;
	 TR0=1;
	 beats=angel*4076/360; //实测360°需要4076拍
	 EA=1;
}


 