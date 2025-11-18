#include <reg52.h>
#include "User.h" 
sbit S7 = P3^0;
sbit S6 = P3^1;
sbit S5 = P3^2;
sbit S4 = P3^3;
unsigned char ScanKeys_Alone()
{ unsigned char KeyVal = 0;
if(S7 == 0) { Delay1ms(500); if(S7 == 0) KeyVal = 7; }
if(S6 == 0) { Delay1ms(500); if(S6 == 0) KeyVal = 6; }
if(S5 == 0) { Delay1ms(500); if(S5 == 0) KeyVal = 5; }
if(S4 == 0) { Delay1ms(500); if(S4 == 0) KeyVal = 4; }
return KeyVal; }

void main()
{ unsigned char keycode;
LED_drv(0xff);
while(1) {
//读取按键编码
keycode = ScanKeys_Alone();
//驱动LED显示按键编码
switch ( keycode ) {
case 7: { LED_drv(~0x07); DT_drv(0,7);keycode=~keycode; break; }
case 6: { LED_drv(~0x06); DT_drv(0,6);keycode=~keycode; break; }
case 5: { LED_drv(~0x05); DT_drv(0,5);keycode=~keycode; break; }
case 4: { LED_drv(~0x04); DT_drv(0,4);keycode=~keycode; break; }
default: { LED_drv(~0x00); DT_drv(0,0);keycode=~keycode; break; }
} } }