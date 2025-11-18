#include <reg52.h> //包含头文件reg52.h
#include "User.c" //包含用户自定义文件
#include <intrins.h> //其中包含_nop()
sbit sda = P2^1; //I2C总线连接定义
sbit scl = P2^0;
#include "iic.h" //I2C驱动子程序库
//定义数码管显示缓冲区
unsigned char DTbuf []
= { 0, 0, 16, 0 , 0 , 16, 0 , 0 };
//定时器T1初始化子程序
void Timer1Init()
{
	//设置T1为定时器，模式0
	TMOD &= 0x0f; //0000_xxxx
	//2ms定时,[12T]赋初值
		TH1 = (65536 - 2000) / 256;
	TL1 = (65536 - 2000) % 256;
	ET1 = 1; //允许T1中断
	EA = 1; //开总中断
	TR1 = 1; //启动T1
}
	
//定时器T1中断服务程序
void Timer1isr () interrupt 3
{
	//定义数码管序号变量
	static unsigned char DTno = 0xff;
	//刷新显示
	DTno++;
	DTno &= 0x07;
	DT_drv( DTno, DTbuf[DTno] );
}

//存储单元字节数据写入子程序
void Write_24C02 (unsigned char addr, unsigned char dat)
{
	I2CStart(); //产生起始信号
	I2CSendByte(0xa0); //发送写地址
	I2CWaitAck(); //等待器件应答
	I2CSendByte(addr); //发送单元地址
	I2CWaitAck(); //等待器件应答
	I2CSendByte(dat); //发送字节数据
	I2CWaitAck(); //等待器件应答
	I2CStop(); //产生停止信号
}

//存储单元字节数据读取子程序
unsigned char Read_24C02(unsigned char addr)
{
	unsigned char dat;
	//先进行空写操作
		I2CStart(); //产生起始信号
	I2CSendByte(0xa0); //发送器件写地址
	I2CWaitAck(); //等待器件应答
	I2CSendByte(addr); //发送单元地址
	I2CWaitAck(); //等待器件应答
	//再开始读操作
	I2CStart(); //产生起始信号
	I2CSendByte(0xa1); //发送器件读地址
	I2CWaitAck(); //等待器件应答
	dat = I2CReceiveByte(); //读取单元数据
	I2CSendAck(1); //发送非应答信号
	I2CStop(); //产生停止信号
	//返回读取数据
	return dat;
}

//主程序
void main()
{
	//存储数据数组定义
	unsigned char dat[4] = { 0,0,0,0 };
	unsigned char i; //循环变量定义
	BEEP_off();
	RELAY_off();
	LED_drv(0xff);
	Timer1Init();
	while(1)
	{
		for ( i=0; i<4; i++ )
		{
			dat[i]= Read_24C02(i); //读数据
			dat[i] += i+1; //加1
			dat[i] = ( dat[i] > 99 )? 0 : dat[i]; //调整
			DTbuf[2*i] = dat[i] / 10; //刷新显示数据
			DTbuf[2*i+1] = dat[i] % 10;
			Write_24C02(i, dat[i] ); //写入
			Delay1ms(5); //延迟5ms
		}
	//读写频度调整
	Delay1ms(1000); //延迟1s
	}
}