#include "NEUQ_lib_include.h"

I2C_HandleTypeDef Hard_IIC_1_Handle={0};
I2C_HandleTypeDef Hard_IIC_2_Handle={0};
I2C_HandleTypeDef Hard_IIC_3_Handle={0};

void NEUQ_Hard_IIC_init(Hard_IIC_DEV_ENUM DEV_select,uint32_t Speed){
    I2C_HandleTypeDef *Handle_use=NULL;
    switch(DEV_select){
        case Hard_IIC_1:{
            __HAL_RCC_I2C1_CLK_ENABLE();
            __HAL_RCC_GPIOB_CLK_ENABLE();
            GPIO_InitTypeDef GPIO_initure={0};

            GPIO_initure.Pin=GPIO_PIN_6;
            GPIO_initure.Mode=GPIO_MODE_AF_PP;
            GPIO_initure.Pull=GPIO_NOPULL;
            GPIO_initure.Speed=GPIO_SPEED_FREQ_HIGH;
            GPIO_initure.Alternate=GPIO_AF4_I2C1;
            HAL_GPIO_Init(GPIOB,&GPIO_initure);
            GPIO_initure.Pin=GPIO_PIN_7;
            GPIO_initure.Mode=GPIO_MODE_AF_OD;
            HAL_GPIO_Init(GPIOB,&GPIO_initure);

            Handle_use=&Hard_IIC_1_Handle;
            Hard_IIC_1_Handle.Instance=I2C1;

            break;
        }

        case Hard_IIC_2:{
            __HAL_RCC_I2C2_CLK_ENABLE();
            __HAL_RCC_GPIOB_CLK_ENABLE();
            GPIO_InitTypeDef GPIO_initure={0};

            GPIO_initure.Pin=GPIO_PIN_10;
            GPIO_initure.Mode=GPIO_MODE_AF_PP;
            GPIO_initure.Pull=GPIO_NOPULL;
            GPIO_initure.Speed=GPIO_SPEED_FREQ_HIGH;
            GPIO_initure.Alternate=GPIO_AF4_I2C1;
            HAL_GPIO_Init(GPIOB,&GPIO_initure);
            GPIO_initure.Pin=GPIO_PIN_11;
            GPIO_initure.Mode=GPIO_MODE_AF_OD;
            HAL_GPIO_Init(GPIOB,&GPIO_initure);

            Handle_use=&Hard_IIC_2_Handle;
            Hard_IIC_2_Handle.Instance=I2C2;

            break;
        }

        case Hard_IIC_3:{
            __HAL_RCC_I2C3_CLK_ENABLE();
            __HAL_RCC_GPIOA_CLK_ENABLE();
            __HAL_RCC_GPIOC_CLK_ENABLE();
            GPIO_InitTypeDef GPIO_initure={0};

            GPIO_initure.Pin=GPIO_PIN_8;
            GPIO_initure.Mode=GPIO_MODE_AF_PP;
            GPIO_initure.Pull=GPIO_NOPULL;
            GPIO_initure.Speed=GPIO_SPEED_FREQ_HIGH;
            GPIO_initure.Alternate=GPIO_AF4_I2C1;
            HAL_GPIO_Init(GPIOA,&GPIO_initure);
            GPIO_initure.Pin=GPIO_PIN_9;
            GPIO_initure.Mode=GPIO_MODE_AF_OD;
            HAL_GPIO_Init(GPIOC,&GPIO_initure);

            Handle_use=&Hard_IIC_3_Handle;
            Hard_IIC_3_Handle.Instance=I2C3;

            break;
        }
    }

    if(Speed>400000){Speed=400000;}

    Handle_use->Init.ClockSpeed=Speed;
    Handle_use->Init.DutyCycle=I2C_DUTYCYCLE_16_9;
    Handle_use->Init.OwnAddress1=0;
    Handle_use->Init.AddressingMode=I2C_ADDRESSINGMODE_7BIT;
    Handle_use->Init.DualAddressMode=I2C_DUALADDRESS_DISABLE;
    Handle_use->Init.OwnAddress2=0;
    Handle_use->Init.GeneralCallMode=I2C_GENERALCALL_DISABLE;
    Handle_use->Init.NoStretchMode=I2C_NOSTRETCH_DISABLE;

    printf("iic init res:%d\n",HAL_I2C_Init(Handle_use));
    

}

uint8_t NEUQ_Hard_IIC_read_8bit_reg(Hard_IIC_DEV_ENUM DEV_select,uint8_t dev_addr,uint8_t reg,uint8_t *pData, uint16_t Size){
    I2C_HandleTypeDef *Handle_use=NULL;
    switch(DEV_select){
        case Hard_IIC_1:{
            Handle_use=&Hard_IIC_1_Handle;
            break;
        }
        case Hard_IIC_2:{
            Handle_use=&Hard_IIC_2_Handle;
            break;
        }
        case Hard_IIC_3:{
            Handle_use=&Hard_IIC_3_Handle;
            break;
        }
    }
    
    uint8_t res=HAL_I2C_Mem_Read(Handle_use,dev_addr,reg,I2C_MEMADD_SIZE_8BIT,pData,Size,100);

    if(res==HAL_OK){
        return 1;
    }
    else{
        printf("read err:%d\n",res);
        return 0;
    }
}

uint8_t NEUQ_Hard_IIC_write_8bit_reg(Hard_IIC_DEV_ENUM DEV_select,uint8_t dev_addr,uint8_t reg,uint8_t Data){
    I2C_HandleTypeDef *Handle_use=NULL;
    switch(DEV_select){
        case Hard_IIC_1:{
            Handle_use=&Hard_IIC_1_Handle;
            break;
        }
        case Hard_IIC_2:{
            Handle_use=&Hard_IIC_2_Handle;
            break;
        }
        case Hard_IIC_3:{
            Handle_use=&Hard_IIC_3_Handle;
            break;
        }
    }
    
    uint8_t res=HAL_I2C_Mem_Write(Handle_use,dev_addr,reg,I2C_MEMADD_SIZE_8BIT,&Data,1,100);

    if(res==HAL_OK){
        return 1;
    }
    else{
        printf("write err:%d\n",res);
        return 0;
    }
}

void I2C_Scan(I2C_HandleTypeDef *hi2c)
{
    printf("Scanning I2C bus...\r\n");
    for (uint8_t addr = 1; addr < 127; addr++) {
        if (HAL_I2C_IsDeviceReady(hi2c, addr << 1, 2, 10) == HAL_OK) {
            printf("I2C device found at address 0x%02X\r\n", addr);
        }
    }
    printf("scan done\n");
}