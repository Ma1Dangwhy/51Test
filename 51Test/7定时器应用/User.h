
#define LED_en P2 = P2 & 0x1F | 0x80 //LED模块驱动赋值
#define DTseg_en P2 = P2 & 0x1F | 0xE0 //数码管赋值驱动
#define DTbit_en P2 = P2 & 0x1F | 0xC0 //数码管位赋值
#define BEEP_en P2 = P2 & 0x1F | 0xA0 //蜂鸣器驱动
#define RELAY_en P2 = P2 & 0x1F | 0xA0 //继电器模块驱动
#define ALL_off P2 &= 0x1F //全模块结束关闭赋值

