#include "reg52.h"
#include "User.c"
#include <intrins.h>
sbit SCK = P1^7;
sbit SDA = P2^3;
sbit RST = P1^3;
#include "DS1302.c"
sbit S6 = P3^1;
sbit S5 = P3^2;
sbit S4 = P3^3;

unsigned char code RTC_Waddr[7] =
{0x80,0x82,0x84,0x86,0x88,0x8a,0x8c};
//定义RTC读地址
unsigned char code RTC_Raddr[7] =
{0x81,0x83,0x85,0x87,0x89,0x8b,0x8d};
//定义初始时间：秒,分,时,日,月,week,年
unsigned char RTCtime[7] =
{0x24,0x58,0x23,0x03,0x01,0x05,0x25};
//启停标志,高电平时停止
unsigned char ClkHalt = 0;
//时分秒变量
unsigned char hour,min,sec;
//数码显示数据缓存区
unsigned char DTbuf[] = {0,0,16,0,0,16,0,0};
//定义按键消抖缓存变量
unsigned char S4buf=0xff,S5buf=0xff,S6buf=0xff;
//数码管序号变量
unsigned char DTno=0xff;

//定时器T1初始化子程序
void Timer1init()
{ //设置T1为模式0：16位定时,自动重装初值
TMOD &= 0x0f; //0000_xxxx
//2ms定时,[12T]赋初值
TH1 = (65536 - 2000) / 256;
TL1 = (65536 - 2000) % 256;
ET1 = 1; // 允许T1中断
EA = 1; // 开总中断
TR1 = 1; } // 启动T1

//DS1302初始化子程序
void Init_DS1302_time(void)
{ unsigned char i; //定义循环变量
//解除DS1302写保护(WP=0)
Write_Ds1302_Byte(0x8E,0x00);
//依次写入7个时间参数
for(i = 0; i < 7; i++)
Write_Ds1302_Byte(RTC_Waddr[i],RTCtime[i]);
}

//读取时、分、秒子程序
void Read_DS1302_time()
{ //注：秒分时数据为BCD码
sec = Read_Ds1302_Byte(0x81);
min = Read_Ds1302_Byte(0x83);
hour = Read_Ds1302_Byte(0x85);
sec &= 0x7f;
DTbuf[6] = sec >>4;
DTbuf[7] = sec & 0x0f;
min &= 0x7f;
DTbuf[3] = min >>4;
DTbuf[4] = min & 0x0f;
hour &= 0x3f;
DTbuf[0] = hour >>4 ;
DTbuf[1] = hour & 0x0f;
}

//定时器T1中断服务程序
void Timer1isr () interrupt 3
{ //数码管刷新
	DTno++;
	DTno &= 0x07;
	DT_drv( DTno, DTbuf[DTno]);
//检测按键状态,左移存入缓冲区
	S4buf = (S4buf << 1) | S4;
	S5buf = (S5buf << 1) | S5;
	S6buf = (S6buf << 1) | S6;
}

//按键检测与处理子程序
void ScanKey_Alone()
{ //检测S4 - 启停控制
	if (S4buf == 0x00 )
	{ ClkHalt = ~ClkHalt;
		if ( ClkHalt )
			Write_Ds1302_Byte(0x80,sec | 0x80 );
		else
			Write_Ds1302_Byte(0x80,sec & 0x7f );
		while ( S4buf != 0xff ); }
//检测S5 - 分钟减
	if ( ClkHalt & ( S5buf == 0x00 ))
	{ //将分钟BCD码转换为二进制数
		min = (min>>4)*10 + min%16;
		if ( min == 0 ) min = 59;
		else min--; //分钟减1
//再将二进制数还原为BCD码	
		min = ((min/10)<<4) + min%10;
//写入并更新显示数据
		Write_Ds1302_Byte(0x82,min);
		DTbuf[3] = min >>4;
		DTbuf[4] = min & 0x0f;
		while ( S5buf != 0xff ); }
//检测S6 - 分钟加
	if ( ClkHalt & ( S6buf == 0x00 ))
	{ //将分钟BCD码转换为二进制数
		min = (min>>4)*10 + min%16;
		if (min == 59) min = 0;
		else min++; //分钟加1
//再将二进制数还原为BCD码
		min = (( min/10)<<4 ) + min%10;
//写入并更新显示数据
		Write_Ds1302_Byte(0x82,min);
		DTbuf[3] = min >>4;
		DTbuf[4] = min & 0x0f;
		while(( S6buf != 0xff));
		}
if ( !ClkHalt ) Read_DS1302_time();
}

// 主程序
void main()
{ BEEP_off();
RELAY_off();
LED_drv(0xff);
//初始化,设置初始时间
Init_DS1302_time();
	Timer1init(); //定时器初始化
while(1) {
LED_drv(~min); //显示分,for DEBUG
//按键检测与处理
ScanKey_Alone(); }
}