#include<reg52.h>
sbit LED1=P2^2;
sbit LED2=P2^3;
sbit LED3=P2^4;

code char NUM[]={0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07
,0x7f,0x6f,0x77,0x7c,0x39,0x5e,0x79,0x71};//显示数字
code char LOCATED[]={0x1F,0x1B,0x17,0x10,0x0F,0x0B,0x07,0x00};//数码管第一位到第八位

void Delay1ms(unsigned char Time)
{
		unsigned int i;
	while(Time--)
		for(i=0;i<628;i++);
}

void Location(unsigned char x,y)
{
		 switch(x)
		{
			case 1:LED3=1;LED2=1;LED1=1;break;
			case 2:LED3=1;LED2=1;LED1=0;break;
			case 3:LED3=1;LED2=0;LED1=1;break;
			case 4:LED3=1;LED2=0;LED1=0;break;
			case 5:LED3=0;LED2=1;LED1=1;break;
			case 6:LED3=0;LED2=1;LED1=0;break;
			case 7:LED3=0;LED2=0;LED1=1;break;
			case 8:LED3=0;LED2=0;LED1=0;break;
		}
			P0=NUM[y];
}

void main()
{
		while(1)
	{
		unsigned char a;
		for(a=1;a<9;a++)
		{
			Location(a,a);
			Delay1ms(50);
			P0=0;
			Delay1ms(50);
	}
		for(a=8;a>0;a--)
		{
			Location(a,a);
			Delay1ms(50);
			P0=0;
			Delay1ms(50);
		}
	}
}





