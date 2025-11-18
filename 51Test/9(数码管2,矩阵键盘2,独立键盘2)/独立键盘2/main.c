#include <reg52.h>
#include <User.c>
sbit S7=P3^0;
sbit S6=P3^1;
sbit S5=P3^2;
sbit S4=P3^3;

unsigned char ScanKey_Alone()
{
	unsigned char KEYno = 0;
	if(S7==0){Delay1ms(10);if(S7==0)KEYno=7;}
	if(S6==0){Delay1ms(10);if(S6==0)KEYno=6;}
	if(S5==0){Delay1ms(10);if(S5==0)KEYno=5;}
  if(S4==0){Delay1ms(10);if(S4==0)KEYno=4;}
	return KEYno; 
}

void main()
{ unsigned char keycode;
	LED_drv(0xff);
	while(1) 
 {
//读取按键值
	keycode = ScanKey_Alone();
//驱动LED显示键值
	  switch(keycode)
	 {
			case 7:{LED_drv(~0x07);break;}
			case 6:{LED_drv(~0x06);break;}
			case 5:{LED_drv(~0x05);break;}
			case 4:{LED_drv(~0x04);break;}
			default:{LED_drv(~0x00);break;}
	 }
 }
}