#ifndef _NEUQ_HARD_IIC_H_
#define _NEUQ_HARD_IIC_H_

#include "stm32f4xx_hal.h"

typedef enum{
    Hard_IIC_1,     /*SCL:PB6 SDA:PB7*/
    Hard_IIC_2,     /*SCL:PB10 SDA:PB11*/
    Hard_IIC_3,     /*SCL:PA8 SDA:PC9*/
}Hard_IIC_DEV_ENUM;

void NEUQ_Hard_IIC_init(Hard_IIC_DEV_ENUM DEV_select,uint32_t Speed);
uint8_t NEUQ_Hard_IIC_read_8bit_reg(Hard_IIC_DEV_ENUM DEV_select,uint8_t dev_addr,uint8_t reg,uint8_t *pData, uint16_t Size);
uint8_t NEUQ_Hard_IIC_write_8bit_reg(Hard_IIC_DEV_ENUM DEV_select,uint8_t dev_addr,uint8_t reg,uint8_t Data);

void I2C_Scan(I2C_HandleTypeDef *hi2c);
#endif 