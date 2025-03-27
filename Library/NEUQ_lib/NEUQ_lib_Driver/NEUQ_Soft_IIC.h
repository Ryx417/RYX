#ifndef _NEUQ_SOFT_IIC_H_
#define _NEUQ_SOFT_IIC_H_

#include "stm32f4xx_hal.h"
#include "NEUQ_GPIO.h"

typedef struct{
    GPIO_Ports_ENUM SCL;
    GPIO_Ports_ENUM SDA;
    uint8_t delay_us;
}Soft_IIC_Handle_Type;


/**************************************软件模拟IIC,兼容SCCB**********************************************************/
/**********************************以下是用于配置摄像头的SCCB驱动*****************************************************/
/**********************************以下是用于配置摄像头的SCCB驱动*****************************************************/
/**********************************以下是用于配置摄像头的SCCB驱动*****************************************************/
				
void NEUQ_SCCB_init(Soft_IIC_Handle_Type *Soft_IIC_Handle);
void 		SCCB_Start(void);							// 启动IIC通信
void 		SCCB_Stop(void);							// IIC停止信号
void 		SCCB_ACK(void);							//	发送响应信号
void 		SCCB_NoACK(void);							// 发送非应答信号
uint8_t 	SCCB_WaitACK(void);						//	等待应答信号
uint8_t	    SCCB_WriteByte(uint8_t IIC_Data); 	// 写字节函数
uint8_t 	SCCB_ReadByte(uint8_t ACK_Mode);		// 读字节函数
		
uint8_t     SCCB_WriteReg (uint8_t addr,uint8_t value);     	// 对指定的寄存器(8位地址)写一字节数据，OV2640用到
uint8_t     SCCB_ReadReg (uint8_t addr);                    	// 对指定的寄存器(8位地址)读一字节数据，OV2640用到
									
uint8_t 	SCCB_WriteReg_16Bit(uint16_t addr,uint8_t value);	// 对指定的寄存器(16位地址)写一字节数据，OV5640用到									
uint8_t 	SCCB_ReadReg_16Bit (uint16_t addr);						// 对指定的寄存器(16位地址)读一字节数据，OV5640用到
uint8_t 	SCCB_WriteBuffer_16Bit(uint16_t addr,uint8_t *pData, uint32_t size);	// 对指定的寄存器(16位地址)批量写数据，OV5640 写入自动对焦固件时用到		
					


#endif 