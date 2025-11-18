#include <reg52.h> //包含头文件
#include "user.h" //包含用户自定义文件
sbit S5 = P3^2; //引脚连接定义
sbit S4 = P3^3; //引脚连接定义
bit LedDir = 0; //方向控制变量
unsigned char LEDno = 0; //灯号变量
void Int01Init(void)
{ EX0 = 1; //允许INT0中断
IT0 = 1; //设置为下降沿触发方式
EX1 = 1; //允许INT1中断
IT1 = 1; //设置为下降沿触发方式
EA = 1; //开启总中断
}
// INT0中断服务程序
void Int0isr (void) interrupt 0
{ LedDir = 1; } //控制LED向左流动
//INT1中断服务程序
void Int1isr (void) interrupt 2
{ LedDir = 0; } //控制LED向右流动
//流水灯驱动子程序
void LEDrunning()
{
if (LedDir == 0 )
{ //向右流动
P0 = ~(0x01 << LEDno);
Delay1ms(500); //延时0.5s
LEDno++; //灯号加
}
else
{
P0 = ~(0x80>>(7-LEDno)); //向左流动
Delay1ms(500); //延时0.5s
LEDno--; //灯号减
}
LEDno &= 0x07; //灯号越界处理
}
//主程序
void main()
{
INT01Init(); //中断初始化
LED_en; //打开LED通道
while(1) LEDrunning(); //调用流水灯驱动子程序
}