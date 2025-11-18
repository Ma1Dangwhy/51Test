#include <STC15F2K60S2.h>
#include <User.c>

//串口初始化子程序
void UartS1Init(void) //9600bps@11.0592MHz
{
	PCON &= 0x7F; //波特率不倍速
	SCON = 0x50; //8位数据,可变波特率
	AUXR &= 0xBF; //设置定时器1时钟为Fosc/12,即12T
	AUXR &= 0xFE; //选择定时器1为波特率发生器
	TMOD &= 0x0F; //清除定时器1模式位
	TMOD |= 0x20; //设定定时器1为8位自动重装方式
	TL1 = 0xFD; //设定定时初值
	TH1 = 0xFD; //设定定时器重装值
	ET1 = 0; //禁止定时器1中断
	TR1 = 1; //启动定时器1
	ES = 1; //允放串口中断
	EA = 1; //开放总中断
}

//发送字节子程序
void Send_byte(unsigned char TxData)
{
	SBUF = TxData; //将发送数据送入SBUF时，自动启动发送过程
	while ( TI == 0 ); //等待发送结束 (发送结束TI由硬件自动置1)
	TI = 0; //发送结束，将TI清零，允许发送下一个字节数据。
}

//发送字符串子程序
void Send_string(unsigned char *str)
{
	while( *str != '\0' ) // '\0'为字符串结束标志
	{
		Send_byte(*str); //发送1个字符
		str++; //指向下一个要发送的字符
	}
}

//串口接收中断服务程序
void UART_RecvByte (void) interrupt 4
{
	unsigned char RxData;
	//将接收中断标志位清零，允许串口继续接收数据
	RI = 0;
	RxData = SBUF; //读取接收到的数据
	LED_drv(~RxData); //用于分析数据编码
	Send_byte (RxData); //发回接收到的数据进行验证
	Send_string("received\r\n"); //发送反馈信息“received”
}

void main(void)
{
	BEEP_off(); //关闭蜂鸣器
	RELAY_off(); //断开继电器
	LED_drv(0xff); //熄灭LED
	UartS1Init(); //串口S1初始化
	while(1) ; //空循环,等待接收中断
}