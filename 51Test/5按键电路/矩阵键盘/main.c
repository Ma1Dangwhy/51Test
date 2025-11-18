#include <reg52.h>
#include <User.h>
//矩阵键盘I/O连接定义
sfr  P4 = 0xc0;
sbit Row1 = P3^0; //行连接
sbit Row2 = P3^1;
sbit Row3 = P3^2;
sbit Row4 = P3^3;
sbit Col4 = P3^4; //列连接
sbit Col3 = P3^5;
sbit Col2 = P4^2; //开发板
sbit Col1 = P4^4; //开发板

unsigned char ScanKeys_matrix()
{ unsigned char KeyVal = 0; //定义键值变量，并赋初值为0
Col1 =0; Col2=1;Col3=1;Col4=1; //扫描第1列4个键
if (Row1 == 0) { Delay1ms(20); if (Row1 == 0) KeyVal = 7; }
if (Row2 == 0) { Delay1ms(20); if (Row2 == 0) KeyVal = 6; }
if (Row3 == 0) { Delay1ms(20); if (Row3 == 0) KeyVal = 5; }
if (Row4 == 0) { Delay1ms(20); if (Row4 == 0) KeyVal = 4; }

Col1 =1; Col2=0;Col3=1;Col4=1; //扫描第2列4个键
if (Row1 == 0) { Delay1ms(20); if (Row1 == 0) KeyVal = 11; }
if (Row2 == 0) { Delay1ms(20); if (Row2 == 0) KeyVal = 10; }
if (Row3 == 0) { Delay1ms(20); if (Row3 == 0) KeyVal = 9; }
if (Row4 == 0) { Delay1ms(20); if (Row4 == 0) KeyVal = 8; }

Col1 =1; Col2=1;Col3=0;Col4=1; //扫描第3列4个键
if (Row1 == 0) { Delay1ms(20); if (Row1 == 0) KeyVal = 15; }
if (Row2 == 0) { Delay1ms(20); if (Row2 == 0) KeyVal = 14; }
if (Row3 == 0) { Delay1ms(20); if (Row3 == 0) KeyVal = 13; }
if (Row4 == 0) { Delay1ms(20); if (Row4 == 0) KeyVal = 12; }

Col1 =1; Col2=1;Col3=1;Col4=0; //扫描第4列4个键
if (Row1 == 0) { Delay1ms(20); if(Row1 == 0); KeyVal = 19; }
if (Row2 == 0) { Delay1ms(20); if(Row2 == 0); KeyVal = 18; }
if (Row3 == 0) { Delay1ms(20); if(Row3 == 0); KeyVal = 17; }
if (Row4 == 0) { Delay1ms(20); if(Row4 == 0); KeyVal = 16; }
return KeyVal; } //返回按键值，为0表示无键按下

void KeyVal_disp( unsigned char DIGdat )
{ DT_drv(0,DIGdat/10); Delay1ms(5);
DT_drv(1,DIGdat%10); Delay1ms(5);
}

void main()
{ //定义键值变量
unsigned char keycode;
while(1) {
//读取键值
keycode = ScanKeys_matrix();
//P1 = key; //for DEBUG
//驱动LED显示键值
LED_drv(~keycode);
//驱动数码管显示键值
KeyVal_disp(keycode);
}
}