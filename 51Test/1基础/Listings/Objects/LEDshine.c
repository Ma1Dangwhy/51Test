#include<reg52.h>
code char LED[]={0xFE,0xFD,0xFB,0xF7,0xEF,0xDF,0xBF,0x7F};
void Delayms(unsigned int xms)		
{
	while(xms)
	{
	unsigned char i, j;
	i = 2;
	j = 239;
	do
	{
		while (--j);
		} while (--i);
	   xms=xms-1;
	}
}
void main()
{
		 unsigned char x;
		 unsigned char a=0;
		 while(1)
		{ 
		 for(x=0;x<8;x++)
		{
		 Delayms(250);
		 P2=LED[x];
		 Delayms(250);
		 P2=0xFF;
		}
		 for(x=8;x>0;x--)
		{
		 Delayms(250);
		 P2=LED[x];
		 Delayms(250);
		 P2=0xFF;
		}
		 Delayms(250);
		 P2=0xFE;
		 Delayms(250);
		 P2=0xFF;
		for(a=0;a<3;a++)
		{Delayms(250);
		 P2=0;
		 Delayms(250);
		 P2=~P2;}
	}	
}