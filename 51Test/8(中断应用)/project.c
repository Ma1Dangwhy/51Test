#include <reg52.h>
#include <user.h> 
sbit S5 = P3^2;
sbit S4 = P3^3;
unsigned char led = 0x00;
//中断初始化子程序
void Int01Init(void)
{ 
	EX0 = 1; // 允许INT0中断
	IT0 = 1; // 下降沿触发方式
	EX1 = 1; // 允许INT1中断
	IT1 = 1; // 下降沿触发方式
	EA = 1; // 开启总中断
}
// INT0中断服务程序
void Int0isr(void) interrupt 0
{ 	Delay1ms(500);
	led ^= 0x01;
	LED_drv (~led);
	BEEP_on();
	Delay1ms(500);
	BEEP_off();
}
//INT1中断服务程序
void Int1isr(void) interrupt 2
{ 	Delay1ms(500);
	led ^= 0x02;
	LED_drv (~led);
	BEEP_on();
	Delay1ms(500);
	BEEP_off();
}
// 主函数
void main (void)
{
BEEP_off();
RELAY_off();
LED_drv(~led);
	Delay1ms(500);
Int01Init();
	Delay1ms(500);
while (1) ;

}