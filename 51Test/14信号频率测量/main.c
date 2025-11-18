#include <reg52.h>
#include "user.c" //内部变量定义
unsigned int pulse_cnt = 0;
unsigned int freq_value = 0;
unsigned char times = 0;
//数码显示数据缓存区,初设数据为”F(灭灭)00000”
unsigned char DTbuf[] = {15,17,17,0,0,0,0,0};
//定时器初始化子程序
void Timer01init ()
{ // T0用于计数,模式2,装初值0xff
TH0 = 0xff; TL0 = 0xff;
//T1用于定时,模式0, [12T]50ms,装初值
TH1 = (65536-50000) / 256;
TL1 = (65536-50000) % 256;
// 设置TMOD
TMOD = 0x06; // bit：0000_0110
ET0= 1;ET1 =1;
EA = 1;
TR0 = 1;TR1 = 1;
}

//将频率值分解为BCD码存入数码显示缓冲区
void FreqValue2buf(void)
{ DTbuf[3] = freq_value/10000;
DTbuf[4] = (freq_value/1000)%10;
DTbuf[5] = (freq_value/100)%10;
DTbuf[6] = (freq_value/10)%10;
DTbuf[7] = freq_value%10;
}


//计数器0中断服务子程序
void Timer0isr () interrupt 1
{ pulse_cnt++; }
//定时器1中断服务子程序
void Time1isr() interrupt 3
{ times++;
if ( times == 20 )
{ freq_value = pulse_cnt ;
FreqValue2buf();
pulse_cnt = 0;
times = 0; }
}

//频率值显示子程序
void DispFreqValue()
{
DT_drv (0,DTbuf[0]); Delay1ms(2); //显示F
//DT_drv (1,DTbuf[1]); Delay1ms(2); //不驱动
//DT_drv (2,DTbuf[2]); Delay1ms(2); //不驱动
if (DTbuf[3])
DT_drv (3,DTbuf[3]); Delay1ms(2); //万位数
if (DTbuf[3] | DTbuf[4])
DT_drv (4,DTbuf[4]); Delay1ms(2); //千位数
if (DTbuf[3] | DTbuf[4] | DTbuf[5])
DT_drv (5,DTbuf[5]); Delay1ms(2); //百位数
DT_drv (6,DTbuf[6]); Delay1ms(2); //十位数
DT_drv (7,DTbuf[7]); Delay1ms(2); //个位数
}

//主程序
void main()
{ // 关LED
LED_drv (0xff);
//关BEEP和继电器
BEEP_off();
RELAY_off();
Timer01init();
while (1) DispFreqValue();
}