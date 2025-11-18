#include <reg52.h>
#include <user.h>
//code char NUM[]={0xFE,0xFD,0xFB,0xF7,0xEF,0xDF,0xBF,0x7F};
void DTdisp_static()
{ unsigned char i,j;

for(i = 0; i < 8; i++) 
{ for(j = 0; j < 10; j++) 
{ DT_drv( i, j ); 
Delay1ms(1000); }
}

for (j = 0; j < 16; j++)
{ 
P0 = SEGcode[j];
DTseg_en; 
ALL_off; 

P0 = 0xff;
DTbit_en; 
ALL_off; 
Delay1ms(1000);
}
}

void DT ()
{ BEEP_off();
RELAY_off();
LED_drv(0xff);
 while(1) 
 {
	 DT_drv(0,1);
	 Delay1ms(1000);
	 DT_drv(1,9);
	 Delay1ms(1000);
	 DT_drv(2,4);
	 Delay1ms(1000);
	 DT_drv(3,9);
	 Delay1ms(1000);
	 DT_drv(4,1);
	 Delay1ms(1000);
	 DT_drv(5,0);
	 Delay1ms(1000);
	 DT_drv(6,0);
	 Delay1ms(1000);
	 DT_drv(7,1);
	 Delay1ms(1000);
 
 }
}

void LED_running()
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

void main()
{
	while(1)
	{
		DT();
	
	}		
}