#include <reg52.h>
#include <User.c>

sbit S4=P3^3;//显示当前状态信息键
sbit S7=P3^0;//呼吸灯流动方向控制键

unsigned char S4no = 0; //S4按键次数统计：0~2
unsigned char Duty = 0; //占空比,初值为0
unsigned char LEDno = 0; //当前LED灯号：0~7

bit KEYpressed; //按键按下状态标志
bit PWM; //PWM信号

//状态信息显示子程序
void LEDinfo_display(void)
{
	DT_drv (0,LEDno+1); Delay1ms(5); //显示LED号
	DT_drv (6, Duty); Delay1ms(5); //显示占空比
	DT_drv (7,0); Delay1ms(5); //显示0
}

//定义关闭所有数码管子程序
void AllDTs_off(void)
{
	P0 = 0xff; DTseg_en; ALL_off;
	P0 = 0xff; DTbit_en; ALL_off;
}

//T0初始化子程序
void Timer0Init()
{
//AUXR &= 0x7F; //设置定时器T0为12T时钟
//设置T0为16位定时器，自动重装初值方式
TMOD &= 0xf0; //位与后赋值
//定时0.5ms,@12MHz
TH0 = (65536 - 500) / 256;
TL0 = (65536 - 500) % 256;
ET0 = 1; //开T0中断
EA = 1; //开放总中断
TR0 = 1; //启动T0
}

//T0中断服务程序
void Timer0isr() interrupt 1
{	
	static unsigned int times = 0;//中断次数统计变量：0~2000
	if(S4==0)
	{
		LED_drv(~0x18);
		AllDTs_off();
		return;
	}
//如果按键处于按下状态,不处理直接返回
	if ( KEYpressed ) return;
//PWM信号生成与LED驱动
	times++; //中断次数计数
	//如果一次呼吸过程结束
	if ( times == 2000 )
	{
		times = 0; //重新开始计数
		if ( S4no == 1 )//根据S4按键的次数调整呼吸灯流动方向
		LEDno++;
		else
		LEDno--;
		LEDno &= 0x07;//LED序号越界处理,截取变量LEDno后3位
	}
	//每计数100次重新定义占空比(0~9)
	if ((times % 100) == 0 )
	if (times < 1000) Duty = ( times / 100 ) ;
	else Duty = 19 - (times / 100) ;
	PWM = ( (times % 10) < Duty ) ? 1:0;//每计数10次生成一个PWM周期
	if ( PWM ) LED_drv(~(0x01<<LEDno));	//驱动LED显示
	else LED_drv(0xff);
}
	
//按键扫描子程序
void ScanKeys()
{
//如果S4按下
	if ( S4 == 0 )
	{ Delay1ms(20); //延时消抖
	if ( S4 == 0) KEYpressed = 1; //如果S4仍处于按下状态,设置KEYpressed有效
	while( S4 == 0); //等待S4释放
	KEYpressed = 0;//S4已释放,设置KEYpressed无效
	S4no++; //S4按键次数加1
	if( S4no > 2 ) S4no = 1;//如果S4按键次数大于2，则转为1
	}
	//如果S7按下
	if ( S7 == 0)
	{ Delay1ms(20); //延时消抖
		if ( S7 == 0) //如果S7仍处于按下状态
		{
			KEYpressed = 1; //设置KEYpressed有效
			while (S7 == 0) LEDinfo_display();//S7按下期间,显示当前灯号及占空比
			KEYpressed = 0;// S7已释放,设置KEYpressed无效
			AllDTs_off(); //关闭所有数码管
		}
	}
}

void main()
{
	BEEP_off();
	RELAY_off();
	AllDTs_off();
	//T0初值化
	Timer0Init();
	//主循环,只检测按键
	while(1) ScanKeys();
}