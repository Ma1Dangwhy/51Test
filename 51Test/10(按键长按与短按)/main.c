#include <reg52.h>
#include <User.c>

sbit S7=P3^0;
sbit S6=P3^1;
sbit S5=P3^2;
sbit S4=P3^3;
//按键的长短按阈值定义。2ms定时，500次对应1s。
#define Pressed_TruesHold 500
//keycode为后续判断是否长按短按后的赋值，用于指令判断
unsigned char keycode=0;

void Timer1Init()
{
	TMOD &= 0x0f;//位与后赋值，将高四位清0
	TH1 = (65536-2000)/256;
	TL1 = (65536-2000)%256;
	ET1=1;
	EA=1;
	TR1=1;
}

void Time1isr() interrupt 3
{
	//独立按键消抖采样字节变量定义
	static unsigned char S7buf = 0xff, S6buf = 0xff, S5buf = 0xff, S4buf = 0xff;
	//独立按键按下时长计数变量定义
	static unsigned int S7Pressed_cnt=0,S6Pressed_cnt=0,S5Pressed_cnt=0,S4Pressed_cnt=0;
	//按键消抖过程，读取按键值左移存入采样字节
	S7buf = (S7buf << 1) | S7;
	S6buf = (S6buf << 1) | S6;
	S5buf = (S5buf << 1) | S5;
	S4buf = (S4buf << 1) | S4;
	//按键按下检测与时长统计
	if ( S7buf == 0x00 ) S7Pressed_cnt++;
	if ( S6buf == 0x00 ) S6Pressed_cnt++;
	if ( S5buf == 0x00 ) S5Pressed_cnt++;
	if ( S4buf == 0x00 ) S4Pressed_cnt++;
	if ((S7buf == 0xff) && ( S7Pressed_cnt !=0 )) //按键S7已释放并且按下过
  {
	if ( S7Pressed_cnt > Pressed_TruesHold ) //时长判断
	keycode = 0x87; //赋长按编码（定义最高位为1）
	else
	keycode = 0x07; //赋短按编码（定义最高位为0）
	S7Pressed_cnt = 0;
  }
	
	if ((S6buf == 0xff) && ( S6Pressed_cnt !=0 )) //按键S6已释放并且按下过
  {
	if ( S6Pressed_cnt > Pressed_TruesHold )
	keycode = 0x86;
	else
	keycode = 0x06;
	S6Pressed_cnt = 0;
  }	
	
	if ((S5buf == 0xff) && ( S5Pressed_cnt !=0 )) //按键S5已释放并且按下过
  {
	if ( S5Pressed_cnt > Pressed_TruesHold )
	keycode = 0x85;
	else
	keycode = 0x05;
	S5Pressed_cnt = 0;
  }
	
	if ((S4buf == 0xff) && ( S4Pressed_cnt !=0 )) //按键S4已释放并且按下过
  {
	if ( S4Pressed_cnt > Pressed_TruesHold )
	keycode = 0x84;
	else
	keycode = 0x04;
	S4Pressed_cnt = 0;
  }	
}

void main()
{
	BEEP_off(); //关蜂鸣器
	RELAY_off(); //断开继电器
	LED_drv(0xff); //熄灭LED
	DT_drv(0,17); //关数码管
	Timer1Init();
	while(1)
	{
	//短按驱动数码管显示按键编码
	DT_drv(0,(keycode&0x0f));
	//长按则驱动LED闪烁表示
		if (keycode & 0x80)
    {
			LED_drv(0x00);
			Delay1ms(500);	
			LED_drv(0xff);
			Delay1ms(500);
		
    }
	}
}