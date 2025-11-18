#include <STC15F2K60S2.H>
#include <intrins.h>

#define LED_LE=P2
#define LED=P0

//code char NUM[]={0xFE,0xFD,0xFB,0xF7,0xEF,0xDF,0xBF,0x7F};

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
	 while(1)
	{
		unsigned char i;
		P2=0x9F;
		for(i=0;i<9;i++)
		{
			P0=~(0x01<<i);
			Delay1ms(1000);
			P0=0xFF;
			Delay1ms(1000);
		}
		
		for(i=0;i<9;i++)
		{
			P0=~(0x80>>i);
			Delay1ms(1000);
			P0=0xFF;
			Delay1ms(1000);
		}
		
	}
}
