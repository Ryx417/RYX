#ifndef _NEUQ_HARD_SPI_H_
#define _NEUQ_HARD_SPI_H_

#include "stm32f4xx_hal.h"
#include "NEUQ_GPIO.h"

#define HARD_SPI_USE_HAL    (0)//快速模式，绕开hal库并持续拉低CS，适用于与单一元件通信，快速模式下必须手动操作CS

typedef enum{
    Hard_SPI_1,     /*SCL:PB6 SDA:PB7*/
    Hard_SPI_2,     /*SCL:PB10 SDA:PB11*/
    Hard_SPI_3,     /*SCL:PA8 SDA:PC9*/
}Hard_SPI_DEV_ENUM;

typedef enum{
    Hard_SPI_1_SCK_PA5,   
    Hard_SPI_1_SCK_PB3,
}Hard_SPI_SCK_ENUM;

typedef enum{
    Hard_SPI_1_SDA_PA7,   
    Hard_SPI_1_SDA_PB5,
}Hard_SPI_SDA_ENUM;

void NEUQ_Hard_SPI_init(Hard_SPI_DEV_ENUM DEV_select,Hard_SPI_SCK_ENUM SCK_select,Hard_SPI_SDA_ENUM SDA_select,GPIO_Ports_ENUM CS_select);
void NEUQ_Hard_SPI_write_byte(Hard_SPI_DEV_ENUM DEV_select,GPIO_Ports_ENUM CS_select,uint8_t byte);
void NEUQ_Hard_SPI_write_2byte(Hard_SPI_DEV_ENUM DEV_select,GPIO_Ports_ENUM CS_select,uint16_t bytes);
void NEUQ_Hard_SPI_write_8bit_data(Hard_SPI_DEV_ENUM DEV_select,GPIO_Ports_ENUM CS_select,uint8_t *data,uint32_t len);
void NEUQ_Hard_SPI_write_16bit_data(Hard_SPI_DEV_ENUM DEV_select,GPIO_Ports_ENUM CS_select,uint16_t *data,uint32_t len);
void NEUQ_Hard_SPI_switch_to_16bit_mode(Hard_SPI_DEV_ENUM DEV_select);
void NEUQ_Hard_SPI_switch_to_8bit_mode(Hard_SPI_DEV_ENUM DEV_select);
void NEUQ_Hard_SPI_wait_idle(Hard_SPI_DEV_ENUM DEV_select);


#endif 