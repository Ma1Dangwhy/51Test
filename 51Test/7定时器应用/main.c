#include <STC15F2K60S2.h>
#include "User.c" //中断次数变量定义

unsigned char times = 0;
unsigned char led = 0xff;
//定时器T0初始化子程序

void Timer0init ()
{ // T0设置为Mode 0：16位定时,自动重装初值
TMOD &= 0xf0; //xxxx_0000
//计算并赋初值,50ms定时
TH0 = (65536 - 50000) / 256;
TL0 = (65536 - 50000) % 256;
ET0 = 1; // 允许T0中断
EA = 1; // 开中断
TR0 = 1; } // 启动T0
//定时器T0中断服务程序

void Timer0isr () interrupt 1
{ times++; // 中断次数加1
if( times % 10 == 0 ) // 500ms到？
{ led^=0x01; LED_drv(led); } // 是,L1翻转
if ( times == 100 ) // 5000ms到？
// 是,LED8翻转,同时将次数清0
{ led^=0x80; LED_drv(led); times = 0; }
}
//主程序

void main()
{ BEEP_off();
  RELAY_off();
  LED_drv(0xff);
  Timer0init();
  LED_en;
  while(1) ;
}