#include <reg52.h>

#define LED_en P2 = P2 & 0x1F | 0x80 //LED模块驱动赋值
#define DTseg_en P2 = P2 & 0x1F | 0xE0 //数码管赋值驱动
#define DTbit_en P2 = P2 & 0x1F | 0xC0 //数码管位赋值
#define BEEP_en P2 = P2 & 0x1F | 0xA0 //蜂鸣器驱动
#define RELAY_en P2 = P2 & 0x1F | 0xA0 //继电器模块驱动
#define ALL_off P2 &= 0x1F //全模块结束关闭赋值

//延时函数
void Delay1ms(unsigned int xms)		
{
	while(xms)
	{
	unsigned char i, j;
	i = 2;
	j = 239;
	do
	{while (--j);
		} while (--i);
	   xms=xms-1;
	}
}

//数码管断码(0,1,2,3,4,5,6,7,8,9)
unsigned char code SEGcode[] =
{0xc0,0xf9,0xa4,0xb0,0x99,0x92,0x82,0xf8,0x80,0x90,0x88,
0x80,0xc6,0xc0,0x86,0x8e,0xbf,0xff};

//LED驱动子程序
void LED_drv(unsigned char LEDdat)
{ P0 = LEDdat; LED_en; ALL_off; }

//蜂鸣器驱动子程序
void BEEP_on(void)//蜂鸣器打开
{ P0 |= 0x40; BEEP_en; ALL_off; }
void BEEP_off(void)//蜂鸣器关闭
{ P0 &= 0xBF; BEEP_en; ALL_off; }

//继电器驱动子程序
void RELAY_on(void)//继电器打开
{ P0 |= 0x10; RELAY_en; ALL_off; }
void RELAY_off(void)//继电器关闭
{ P0 &= 0xEF; RELAY_en; ALL_off; }

//数码管驱动子程序
void DT_drv(unsigned char k , unsigned char DIG)
{ P0 = 0x01 << k; DTbit_en; ALL_off;
P0 = SEGcode[DIG]; DTseg_en; ALL_off; }