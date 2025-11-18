#include <reg52.h>

sbit K1=P3^1;
//sbit LED1=P2^0;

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