#include <intrins.h> //其中包含_nop()
#include <reg52.h> //包含头文件reg52.h
#define DELAY_TIME 10
sbit sd = P2^1; //I2C总线连接定义
sbit sl = P2^0;
//I2C专用延时函数(适用于1T单片机)
void I2C_Delay(unsigned char i)
{ 
	do
{ 
	_nop_();_nop_();_nop_();_nop_();_nop_();
	_nop_();_nop_();_nop_();_nop_();_nop_();
	_nop_();_nop_();_nop_();_nop_();_nop_();
}
	while(i--);
}

//产生i2c总线起始信号子程序
void I2CStart(void)
{ 
	sd = 1; // 第1阶段
	sl = 1;
	I2C_Delay(DELAY_TIME);
	sd = 0; // 第2阶段
	I2C_Delay(DELAY_TIME);
	sl = 0; // 第3阶段
}

//发送停止信号
void I2CStop(void)
{ 
	sd = 0; //第1阶段
	sl = 1;
	I2C_Delay(DELAY_TIME);
	sd = 1; //第2阶段
	I2C_Delay(DELAY_TIME);
	sl = 0; // 第3阶段
}

//发送应答或非应答信号子程序
void I2CSendAck(bit ackbit)
{ 
	sl = 0; sd = ackbit;
	I2C_Delay(DELAY_TIME);
	sl = 1;
	I2C_Delay(DELAY_TIME);
	sl = 0; sd = 1;
	I2C_Delay(DELAY_TIME);
}

//等待应答子程序
bit I2CWaitAck(void)
{
	unsigned char ackbit;
	sl = 1;
	I2C_Delay(DELAY_TIME);
	ackbit = sd;
	sl = 0;
	I2C_Delay(DELAY_TIME);
	return ackbit;
}

//单字节发送子程序
void I2CSendByte(unsigned char byt)
{ 
	unsigned char i;
	for ( i=0; i<8; i++) 
	{
		//置时钟为低电平
		sl = 0;
		//确定发送位数据
		if (byt & 0x80) sd = 1;
		else sd = 0;
		I2C_Delay(DELAY_TIME);
		//产生时钟脉冲
		sl = 1;
		I2C_Delay(DELAY_TIME);
		sl = 0;
		byt <<= 1; //数据左移一位, //确定下一位发送的数据
	}
}

//单字节接收子程序
unsigned char I2CReceiveByte(void)
{ 
	unsigned char da;
	unsigned char i;
	for ( i=0; i<8; i++)
	{	//置时钟为高电平
		sl = 1;
		I2C_Delay(DELAY_TIME);
		//数据左移一位
		da <<= 1;
		//接收数据,并存入最低位
		if (sd) da |= 1;
		//时钟返回低电平
		sl = 0;
		I2C_Delay(DELAY_TIME);
	}
	return da;
}