//文件名CP13_Ultrasound_DisMeasure.c
#include <reg52.h>
#include <intrins.h> //包含汇编指令NOP
#include <absacc.h> //包含算术运算
#include "user.c"
sbit TX = P1^0; //串口2发射引脚
sbit RX = P1^1; //串口2接收引脚
//数码管显示数据缓冲区,初值为不显示
unsigned char DTbuf[] =
{17,17,17,17,17,17,17,17};
//定时器T1初始化
void Timer1Init(void)
{
//设置T1为定时器，模式为1
TMOD = TMOD & 0x0f | 0x10;
ET1= 0; //禁止T1中断，以查询方式处理
}

//超声专用12μs延时子程序,@12MHz
void Delay12us()
{ //针对1T单片机
unsigned char i; _nop_(); _nop_();
i = 33; while (--i);
}

//发送8个40kHz超声脉冲子程序
void Send_Wave()
{
unsigned char j;
for ( j = 0; j< 8; j++) //发送8个超声脉冲
{
TX = 1; Delay12us();
TX = 0; Delay12us();
}
}

//超声波测距子程序
void Distance_Measure()
{
unsigned int time = 0; //时间计数值变量定义
unsigned int distance = 0; //距离值变量定义
//将T1用作13位定时器，赋初值。注2^13=8192
TH1 = (65536-8192) / 256;
TL1 = (65536-8192) % 256;
Send_Wave(); //发送超声波脉冲
TR1 = 1; //启动T1计时
while ((RX == 1) && (TF1 == 0)); //未收到超声返回信号并且未发出溢出时等待
TR1 = 0; //停止计时
if ( TF1 == 0 ) //如果未溢出，则在正常测量范围
{
time = (TH1<<8 | TL1) - 57344; //计算计间计数值。注：57344 = 65536 - 8192
distance = time * 0.017 * 10; //计算距离。距离值扩大10位将数位转化为整数处理
DTbuf[0] = 18; //显示“L”，需要在user.c的SEGcode中补加段码0xc7
	if ((distance/1000) != 0 ) //如果百位不为零
DTbuf[4] = distance / 1000; //显示百位
else
DTbuf[4] = 17; //否则百位不显示
//如果百位或者十位不为零
if ((( distance/1000) != 0 ) || (((distance%1000 )/100) != 0 ))
DTbuf[5] = ( distance % 1000) / 100; //显示十位
else
DTbuf[5] = 17; //否则十位不显示
DTbuf[6] = ( distance % 100 ) / 10; //显示个位
DTbuf[7] = distance % 10; //显示小数位
}
else //定时器溢出，超出了测量范围
{
TF1 = 0; //清除溢出标志
DTbuf[0] = 15; //设置标志F
DTbuf[5] = 17; //不显示
DTbuf[6] = 17; //不显示
DTbuf[7] = 17; //不显示
}
}
//数码管动态扫描子程序
void DTdisp_dynamic()
{
DT_drv (0,DTbuf[0]); Delay1ms(2); //显示标识
DT_drv (4,DTbuf[4]); Delay1ms(2); //显示百位
DT_drv (5,DTbuf[5]); Delay1ms(2); //显示十位
//正常显示时个位带小数儿，超出测距范围时不显示，因此需要特殊处理。
if (DTbuf[6] != 17)
P0 = SEGcode[DTbuf[6]] & 0x7f; //给段码加小数点
else
P0 = 0xff; //不显示
DTseg_en; //打开段码通道锁存器
ALL_off; //关闭锁存器
P0 = 0x01<<6; //送位码
DTbit_en; //打开位码通道锁存器
ALL_off; //关闭锁存器
Delay1ms(2); //延时2ms
DT_drv (7,DTbuf[7]); //显示小数位
Delay1ms(2);
}

void main()
{
unsigned char LOOPcnt = 0;
BEEP_off();
RELAY_off();
LED_drv(0xff);
Timer1Init();
while(1)
{
DTdisp_dynamic();
LOOPcnt++;
//调整测距频度，每10个循环周期只测一次
if ( LOOPcnt % 10 == 0 )
{
LOOPcnt = 0;
Distance_Measure();
}
}
}