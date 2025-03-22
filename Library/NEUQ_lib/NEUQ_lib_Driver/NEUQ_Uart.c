#include "NEUQ_lib_include.h"
UART_HandleTypeDef UART_0_handle={0};
UART_HandleTypeDef UART_1_handle={0};
UART_HandleTypeDef UART_2_handle={0};
UART_HandleTypeDef UART_3_handle={0};


void NEUQ_Uart_init(UART_DEV_ENUM DEV_select,UART_BAUD_ENUM BAUD_select){
    UART_HandleTypeDef *Handle_use=NULL;
    switch(DEV_select){
        case UART_0:{
            __HAL_RCC_USART1_CLK_ENABLE();
            __HAL_RCC_GPIOA_CLK_ENABLE();
            GPIO_InitTypeDef GPIO_initure={0};

            GPIO_initure.Pin=GPIO_PIN_9|GPIO_PIN_10;
            GPIO_initure.Mode=GPIO_MODE_AF_PP;
            GPIO_initure.Pull=GPIO_PULLUP;
            GPIO_initure.Speed=GPIO_SPEED_FREQ_HIGH;
            GPIO_initure.Alternate=GPIO_AF7_USART1;
            HAL_GPIO_Init(GPIOA,&GPIO_initure);

            UART_0_handle.Instance=USART1;
            Handle_use=&UART_0_handle;
            break;
        }
    }

    switch(BAUD_select){
        case UART_BAUD_115200:{
            Handle_use->Init.BaudRate=115200;
            break;
        }
    }

    Handle_use->Init.WordLength=UART_WORDLENGTH_8B;
    Handle_use->Init.StopBits=UART_STOPBITS_1;
    Handle_use->Init.Parity=UART_PARITY_NONE;
    Handle_use->Init.Mode=UART_MODE_TX_RX;
    Handle_use->Init.HwFlowCtl=UART_HWCONTROL_NONE;
    Handle_use->Init.OverSampling=UART_OVERSAMPLING_16;

    HAL_UART_Init(Handle_use);
}

void NEUQ_Uart_write_byte(UART_DEV_ENUM DEV_select,uint8_t byte){
    switch(DEV_select){
        case UART_0:{
            while (!(USART1->SR & USART_SR_TXE)); // 等待发送缓冲区空
            USART1->DR = byte;                    // 写入数据寄存器
        }
    }
}

void NEUQ_Uart_write_string(UART_DEV_ENUM DEV_select,uint8_t *str){
    int ptr=0;
    while(str[ptr]!='\0'){
        NEUQ_Uart_write_byte(DEV_select,str[ptr++]);
    }
}