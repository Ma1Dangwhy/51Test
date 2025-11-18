/*#include <reg52.h>

sbit K1=P3^1;
sbit K2=P3^0;
code char Num1[]={0xFE,0xFD,0XFB,0XF7,0xEF,0xDF,0xBF,0x7F};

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

void OPEN()//按键控制开关灯函数
{
	 while(1)
	{
		while(K1==1)
		{
			Delay1ms(100);
			if(K1==0)
		 {
			P2=~P2;
		 }
		}	
	}
}

void Move()
{
	 while(1)
	{
		unsigned char i;
		while(K1==0)
		{
			if(i<8)
			{
				Delay1ms(100);
			  P2=Num1[i++];
				Delay1ms(100);
			}
			else
				i=0;
		}	
	}
}

		
void main()
{
	while(1)
	{
	  Move();
	}
}	*/
#include<REG52.H>
unsigned char LEDNum=0;
sbit K1=P3^1;
sbit K2=P3^0;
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

void main()
{
		P2=~0x01;
		while(1)
	{
		if(K1==0)
		{
			Delay1ms(20);
			while(K1==0);
			Delay1ms(20);
			LEDNum++;
			if(LEDNum>=8)
				LEDNum=0;
			P2=~(0x01<<LEDNum);			
	 }
		if(K2==0)
		{
			Delay1ms(20);
			while(K2==0);
			Delay1ms(20);
			if(LEDNum==0)
      LEDNum=7;
			else
			LEDNum--;
			P2=~(0x01<<LEDNum);	
		}
	}
}



