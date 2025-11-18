#include <reg52.h>
#include <User.c>

//数码管段码
unsigned char DTseg_tap[24] = {0xff,0xff,0xff,0xff,0xff,0xff,0xff,0xff, 
															 0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,
															 0x80,0x90,0x88,0x80,0xc6,0xa1,0x86,0x8e};

//数码管位码
unsigned char code DTbit_tab[8] = {0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80};

void Timer1Init ()
{
//设置T1为模式0(16位定时,自动重装初值)
TMOD &= 0x0f; // 位与后赋值
// 2ms定时,[12T]赋初值
TH1 = (65536 - 2000) / 256;
TL1 = (65536 - 2000) % 256;
ET1 = 1; // 允许T1中断
EA = 1; // 开放总中断
TR1 = 1; // 启动T1
}

void Timer1isr () interrupt 3
{
  //定义数码管序号变量,并赋初值为255
  static unsigned char DTno = 0xff;
  static unsigned char offset = 0; //定义偏移指针
  static unsigned char times = 0; //定义中断次数统计变量
	DTno++;
	DTno &= 0x07;
	DTseg_en;
	if ( (DTno + offset ) < 24 ) //指针没有超出24（8位blank+16位数码）
	P0 = DTseg_tap[ DTno + offset ]; //直接查找段码
	else
	P0 = DTseg_tap[ DTno+offset-24 ]; //指针超过24位，折返查找段码
	DTbit_en; //打开位码通道
	P0 = DTbit_tab[DTno]; //送位码
	times++; //中断次数加1
	if ( times == 100 ) //如果时间等于2ms*100=200ms
	{
		times =0; //刷新次数清零
		offset++ ; //偏移指针加1
		if ( offset >= 24 ) 
			offset = 0 ; //超出段码表末时折返
	}
}


void main()
{
	BEEP_off(); //关闭蜂鸣器
	RELAY_off(); //断开继电器
	LED_drv(0xff); //熄灭LED
	Timer1Init (); //定时器初始化
	while(1) ;
}