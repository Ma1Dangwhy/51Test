#include <STC15F2K60S2.h>
#include "User.c"

unsigned char DTbuf[]={1,9,4,9,1,0,0,1};

void Timer2Init(void)
{
	AUXR &= 0xf3;//1111_0011
	T2H = (65536-2000)/256;
	T2L = (65536-2000)%256;
	AUXR |= 0x10;
}	

void Timer2isr() interrupt 12
{
	static unsigned char DTno = 0xFF;//1111 1111
	DTno++;
	DTno &= 0x07;
	DT_drv(DTno,DTbuf[DTno]);
}

void main()
{
		BEEP_off();
		RELAY_off();
		LED_drv(0xff);
		Timer2Init();
		IE2 |= 0x04;
		EA = 1;
		while(1);
}