#include "NEUQ_lib_include.h"

SPI_HandleTypeDef Hard_SPI_1_Handle={0};
SPI_HandleTypeDef Hard_SPI_2_Handle={0};
SPI_HandleTypeDef Hard_SPI_3_Handle={0};

void NEUQ_Hard_SPI_init(Hard_SPI_DEV_ENUM DEV_select,Hard_SPI_SCK_ENUM SCK_select,Hard_SPI_SDA_ENUM SDA_select,GPIO_Ports_ENUM CS_select){
    SPI_HandleTypeDef *Handle_use=NULL;

    switch(DEV_select){
        case Hard_SPI_1:{
            switch(SCK_select){
                case Hard_SPI_1_SCK_PA5:{
                    __HAL_RCC_GPIOA_CLK_ENABLE();
                    GPIO_InitTypeDef GPIO_initure={0};

                    GPIO_initure.Pin=GPIO_PIN_5;
                    GPIO_initure.Mode=GPIO_MODE_AF_PP;
                    GPIO_initure.Pull=GPIO_PULLUP;
                    GPIO_initure.Speed=GPIO_SPEED_FREQ_HIGH;
                    GPIO_initure.Alternate=GPIO_AF5_SPI1;
                    HAL_GPIO_Init(GPIOA,&GPIO_initure);
                    break;
                }
                case Hard_SPI_1_SCK_PB3:{
                    __HAL_RCC_GPIOB_CLK_ENABLE();
                    GPIO_InitTypeDef GPIO_initure={0};

                    GPIO_initure.Pin=GPIO_PIN_3;
                    GPIO_initure.Mode=GPIO_MODE_AF_PP;
                    GPIO_initure.Pull=GPIO_PULLUP;
                    GPIO_initure.Speed=GPIO_SPEED_FREQ_HIGH;
                    GPIO_initure.Alternate=GPIO_AF5_SPI1;
                    HAL_GPIO_Init(GPIOB,&GPIO_initure);
                    break;
                }
            }
            
            switch(SDA_select){
                case Hard_SPI_1_SDA_PA7:{
                    __HAL_RCC_GPIOA_CLK_ENABLE();
                    GPIO_InitTypeDef GPIO_initure={0};

                    GPIO_initure.Pin=GPIO_PIN_7;
                    GPIO_initure.Mode=GPIO_MODE_AF_PP;
                    GPIO_initure.Pull=GPIO_PULLUP;
                    GPIO_initure.Speed=GPIO_SPEED_FREQ_HIGH;
                    GPIO_initure.Alternate=GPIO_AF5_SPI1;
                    HAL_GPIO_Init(GPIOA,&GPIO_initure);
                    break;
                }
                case Hard_SPI_1_SDA_PB5:{
                    __HAL_RCC_GPIOB_CLK_ENABLE();
                    GPIO_InitTypeDef GPIO_initure={0};

                    GPIO_initure.Pin=GPIO_PIN_5;
                    GPIO_initure.Mode=GPIO_MODE_AF_PP;
                    GPIO_initure.Pull=GPIO_PULLUP;
                    GPIO_initure.Speed=GPIO_SPEED_FREQ_HIGH;
                    GPIO_initure.Alternate=GPIO_AF5_SPI1;
                    HAL_GPIO_Init(GPIOB,&GPIO_initure);
                    break;
                }
            }
            __HAL_RCC_SPI1_CLK_ENABLE();
            Hard_SPI_1_Handle.Instance=SPI1;
            Handle_use=&Hard_SPI_1_Handle;
            break;
        }
    }

    Handle_use->Init.Mode=SPI_MODE_MASTER;                            //SPI：主机模式
    Handle_use->Init.Direction=SPI_DIRECTION_1LINE;                   //SPI：单线发送
    Handle_use->Init.DataSize=SPI_DATASIZE_8BIT;                      //数据宽度：8bit
    Handle_use->Init.CLKPolarity=SPI_POLARITY_LOW;                    //CLK空闲为低
    Handle_use->Init.CLKPhase=SPI_PHASE_1EDGE;                        //数据在第一个边沿有效
    Handle_use->Init.NSS=SPI_NSS_SOFT;                                //软件片选
    Handle_use->Init.BaudRatePrescaler=SPI_BAUDRATEPRESCALER_2;       //二分频，最高频率
    Handle_use->Init.FirstBit=SPI_FIRSTBIT_MSB;                       //大端序
    Handle_use->Init.TIMode=SPI_TIMODE_DISABLE;                       //禁止TI模式，使用摩托罗拉协议
    Handle_use->Init.CRCCalculation=SPI_CRCCALCULATION_DISABLE;       //禁止CRC校验
    Handle_use->Init.CRCPolynomial=1;                                 //CRC校验，无效

    printf("spi init res:%d\n",HAL_SPI_Init(Handle_use));
    

    NEUQ_GPIO_init(CS_select,GPIO_Mode_Output_PushPull,GPIO_High);    //初始化片选引脚并拉高

    __HAL_SPI_ENABLE(Handle_use);   // 使能SPI
    SPI_1LINE_TX(Handle_use);       // 单线发送模式

    // HAL_SPI_Transmit
}

void NEUQ_Hard_SPI_write_byte(Hard_SPI_DEV_ENUM DEV_select,GPIO_Ports_ENUM CS_select,uint8_t byte){
    SPI_HandleTypeDef *Handle_use=NULL;
    switch(DEV_select){
        case Hard_SPI_1:{
                Handle_use=&Hard_SPI_1_Handle;
            break;
        }
    }

    #if HARD_SPI_USE_HAL
    NEUQ_GPIO_write(CS_select,GPIO_Low);
    HAL_SPI_Transmit(Handle_use,&byte,1,100);
    NEUQ_GPIO_write(CS_select,GPIO_High);

    #else

    // printf("start write byte\n");
    while (!(Handle_use->Instance->SR & SPI_SR_TXE));    // 等待发送缓冲区空
    // printf("tx fifo empty\n");
    Handle_use->Instance->DR = byte;                     // 写入数据寄存器，开始发送
    // printf("byte written\n");
    while (Handle_use->Instance->SR & SPI_SR_BSY);      // 等待发送完成
    // printf("send complete\n");

    #endif
}

void NEUQ_Hard_SPI_write_2byte(Hard_SPI_DEV_ENUM DEV_select,GPIO_Ports_ENUM CS_select,uint16_t bytes){
    SPI_HandleTypeDef *Handle_use=NULL;
    switch(DEV_select){
        case Hard_SPI_1:{
                Handle_use=&Hard_SPI_1_Handle;
            break;
        }
    }

    #if HARD_SPI_USE_HAL
    NEUQ_GPIO_write(CS_select,GPIO_Low);
    HAL_SPI_Transmit(Handle_use,&byte,1,100);
    NEUQ_GPIO_write(CS_select,GPIO_High);

    #else

    while (!(Handle_use->Instance->SR & SPI_SR_TXE));    // 等待发送缓冲区空
    Handle_use->Instance->DR = bytes;                     // 写入数据寄存器，开始发送
    while (Handle_use->Instance->SR & SPI_SR_BSY);      // 等待发送完成

    #endif
}

void NEUQ_Hard_SPI_write_8bit_data(Hard_SPI_DEV_ENUM DEV_select,GPIO_Ports_ENUM CS_select,uint8_t *data,uint32_t len){
    SPI_HandleTypeDef *Handle_use=NULL;
    switch(DEV_select){
        case Hard_SPI_1:{
                Handle_use=&Hard_SPI_1_Handle;
            break;
        }
    }

    #if HARD_SPI_USE_HAL
    NEUQ_GPIO_write(CS_select,GPIO_Low);
    #endif        

    for(int i=0;i<len;i++){
        #if HARD_SPI_USE_HAL

        HAL_SPI_Transmit(Handle_use,data+i,1,100);

        #else

        while (!(Handle_use->Instance->SR & SPI_SR_TXE));    // 等待发送缓冲区空
        Handle_use->Instance->DR = *(data+i);                     // 写入数据寄存器，开始发送
        while (Handle_use->Instance->SR & SPI_SR_BSY);      // 等待发送完成

        #endif        
    }

    #if HARD_SPI_USE_HAL
    NEUQ_GPIO_write(CS_select,GPIO_High);
    #endif     

}

void NEUQ_Hard_SPI_write_16bit_data(Hard_SPI_DEV_ENUM DEV_select,GPIO_Ports_ENUM CS_select,uint16_t *data,uint32_t len){
    SPI_HandleTypeDef *Handle_use=NULL;
    switch(DEV_select){
        case Hard_SPI_1:{
                Handle_use=&Hard_SPI_1_Handle;
            break;
        }
    }

    #if HARD_SPI_USE_HAL
    NEUQ_GPIO_write(CS_select,GPIO_Low);
    #endif        

    for(int i=0;i<len;i++){
        #if HARD_SPI_USE_HAL

        HAL_SPI_Transmit(Handle_use,data+i,1,100);

        #else

        while (!(Handle_use->Instance->SR & SPI_SR_TXE));    // 等待发送缓冲区空
        Handle_use->Instance->DR = *(data+i);                     // 写入数据寄存器，开始发送
        while (Handle_use->Instance->SR & SPI_SR_BSY);      // 等待发送完成

        #endif        
    }

    #if HARD_SPI_USE_HAL
    NEUQ_GPIO_write(CS_select,GPIO_High);
    #endif     

}

void NEUQ_Hard_SPI_switch_to_16bit_mode(Hard_SPI_DEV_ENUM DEV_select){
    SPI_HandleTypeDef *Handle_use=NULL;
    switch(DEV_select){
        case Hard_SPI_1:{
                Handle_use=&Hard_SPI_1_Handle;
            break;
        }
    }

    Handle_use->Instance->CR1 &= ~SPI_CR1_SPE;
    Handle_use->Instance->CR1 |= SPI_CR1_DFF;   // 16位
    Handle_use->Instance->CR1 |= SPI_CR1_SPE;
}

void NEUQ_Hard_SPI_switch_to_8bit_mode(Hard_SPI_DEV_ENUM DEV_select){
    SPI_HandleTypeDef *Handle_use=NULL;
    switch(DEV_select){
        case Hard_SPI_1:{
                Handle_use=&Hard_SPI_1_Handle;
            break;
        }
    }

    Handle_use->Instance->CR1 &= ~SPI_CR1_SPE;
    Handle_use->Instance->CR1 &= ~SPI_CR1_DFF;  // 8位
    Handle_use->Instance->CR1 |= SPI_CR1_SPE;
}

void NEUQ_Hard_SPI_wait_idle(Hard_SPI_DEV_ENUM DEV_select){
    SPI_HandleTypeDef *Handle_use=NULL;
    switch(DEV_select){
        case Hard_SPI_1:{
                Handle_use=&Hard_SPI_1_Handle;
            break;
        }
    }

    while (Handle_use->Instance->SR & SPI_SR_BSY);      // 等待发送完成
}