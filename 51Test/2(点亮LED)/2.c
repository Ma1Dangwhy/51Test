#include<reg52.h>

void Delay1ms(unsigned int num)
{
	unsigned int i;
	while(num--)
		for(i=0;i<628;i++);
}	

void LEDrunning()
{
	unsigned char i;
	for(i=0;i<4;i++)
	 {
	  Delay1ms(50);
	  P1=0;
	  Delay1ms(50);
	  P1=~P1;
	 }
	 
	  
	 for(i=0;i<8;i++)
	 {
		 Delay1ms(50);
		 P1=~(0x80>>i);
	   Delay1ms(50);
		 P1=0xFF;
	 }
	 
	for(i=0;i<8;i++)
	 {
		 Delay1ms(50);
		 P1=~(0x01<<i);
	   Delay1ms(50);
		 P1=0xFF;
	 }
}

void main()
{
	 while(1)
	{
		LEDrunning();
	}
}