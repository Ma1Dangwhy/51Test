#include <reg52.h>
#include <User.c>

sbit S7 = P3^0;
sbit S6 = P3^1;
sbit S5 = P3^2;
sbit S4 = P3^3;

//定义按键扫描缓冲区
unsigned char S7buf = 0xff, S6buf = 0xff;
unsigned char S5buf = 0xff, S4buf = 0xff;

//定时器T1初始化子程序
void Timer1init ()
{ 
	//设置T1为模式0：16位定时,自动重装
	TMOD &= 0x0f; // bits:0000_xxxx
	// 2ms定时,[12T]赋初值
	TH1 = (65536 - 2000)/256;
	TL1 = (65536 - 2000)%256;
	ET1 = 1; // 允许T1中断
	EA = 1; // 开总中断
	TR1 = 1; 
} // 启动T1

//定时器T1中断服务程序
void Timer1isr() interrupt 3
{ //读取按键状态,左移存入缓冲区
	S7buf=(S7buf << 1)|S7;
	S6buf=(S6buf << 1)|S6;
	S5buf=(S5buf << 1)|S5;
	S4buf=(S4buf << 1)|S4;
}

//主程序
void main()
{ 
	BEEP_off(); //关蜂鸣器
	RELAY_off(); //关继电器
	LED_drv(0xff); //关LED
	DT_drv(0,27); //关第1个数码管
	Timer1init();
//循环检测按状态,驱动0号数码管显示键值
while(1)
{ 
	if ( S7buf == 0x00 ) DT_drv(0,7);
  else if ( S6buf == 0x00 ) DT_drv(0,6);
	else if ( S5buf == 0x00 ) DT_drv(0,5);
	else if ( S4buf == 0x00 ) DT_drv(0,4);
	else DT_drv(0,17);
 }
}