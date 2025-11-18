#include <reg52.h>
#include <User.c>

//内部变量定义
unsigned int pulse_cnt = 0;
unsigned int freq_value = 0;
unsigned int times = 0;
unsigned char DTno = 0xff; //数码管序号

//数码显示数据缓存区,初设数据为”F(灭灭)00000”
unsigned char DTbuf[] = {15,17,17,0,0,0,0,0};

//定时器初始化子程序
void Timer01init ()
{ // T0用于计数,模式2,装初值0xff
TH0 = 0xff; TL0 = 0xff;
//T1用于定时,模式0, [12T]2ms,装初值
TH1 = (65536-2000) / 256;
TL1 = (65536-2000) % 256;
// 设置TMOD
TMOD = 0x06; // bit：0001_0110
ET0= 1;ET1 =1;
EA = 1;
TR0 = 1;TR1 = 1; }

void FreqValue2buf(void)
{ DTbuf[3] = freq_value/10000;
DTbuf[4] = (freq_value/1000)%10;
DTbuf[5] = (freq_value/100)%10;
DTbuf[6] = (freq_value/10)%10;
DTbuf[7] = freq_value%10;
}

//定时器0中断服务子程序
void Timer0isr () interrupt 1
{
pulse_cnt++; }
//定时器1中断服务子程序
void Time1isr() interrupt 3
{ DTno++; //序号变量加1
DTno &= 0x07; //截取后3位
DT_drv( DTno, DTbuf[DTno] ); //驱动数码管
times++;
if ( times == 500 )
{ freq_value = pulse_cnt ;
FreqValue2buf();
pulse_cnt = 0;
times = 0; }
}

//主程序
void main()
{ // 关LED
LED_drv (0xff);
//关BEEP和继电器
BEEP_off();
RELAY_off();
Timer01init();
while (1) ;
}