#ifndef __IIC_H__
#define __IIC_H__
void I2C_Delay(unsigned char i);
void I2CStart(void);
void I2CStop(void);
void I2CSendAck(bit ackbit);
bit I2CWaitAck(void);
void I2CSendByte(unsigned char byt);
	unsigned char I2CReceiveByte(void);
#endif