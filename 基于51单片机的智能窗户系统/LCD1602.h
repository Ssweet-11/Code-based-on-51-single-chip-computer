#ifndef  _LCD1602_H
#define   _LCD1602_H
void Delay1ms();
void LCD_WriteCommand(unsigned char Command);
void LCD_WriteData(unsigned char Data);
void LCD_Init();
void LCD_Showchar(unsigned char Line,unsigned char Columu,unsigned char Char);
void LCD_ShowStr(unsigned char Line,unsigned char Columu,unsigned char *str);
void LCD_SetCursor(unsigned char Line,unsigned char Columu);
void LcdPrintNum(unsigned char num);
void LCD_ShowNum(unsigned char Line,unsigned char Columu,unsigned int Num,unsigned int Length);
int LCD_Pow(int x,int y);
void LcdGotoXY(unsigned char line,unsigned char column);
 unsigned char IntegerToStr(long dat,unsigned char *str);
#endif
