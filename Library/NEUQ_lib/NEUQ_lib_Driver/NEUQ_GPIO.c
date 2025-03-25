#include "NEUQ_lib_include.h"

void NEUQ_GPIO_init(GPIO_Ports_ENUM Port_select, GPIO_Mode_ENUM Mode, GPIO_Level Level) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    // 计算端口号和引脚号
    uint8_t port_index = Port_select / 16;
    uint8_t pin_index  = Port_select % 16;

    // 获取对应的 GPIO_TypeDef*
    GPIO_TypeDef* GPIOx;

    switch (port_index) {
        case 0: GPIOx = GPIOA; __HAL_RCC_GPIOA_CLK_ENABLE(); break;
        case 1: GPIOx = GPIOB; __HAL_RCC_GPIOB_CLK_ENABLE(); break;
        case 2: GPIOx = GPIOC; __HAL_RCC_GPIOC_CLK_ENABLE(); break;
        case 3: GPIOx = GPIOD; __HAL_RCC_GPIOD_CLK_ENABLE(); break;
        case 4: GPIOx = GPIOE; __HAL_RCC_GPIOE_CLK_ENABLE(); break;
        default: return; // 错误端口，直接返回
    }

    // 配置 GPIO_Pin
    GPIO_InitStruct.Pin = 1 << pin_index;

    // 配置 Mode
    if (Mode == GPIO_Mode_Input_Floating) {
        GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
    } else if (Mode == GPIO_Mode_Input_PullUp) {
        GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
        GPIO_InitStruct.Pull = GPIO_PULLUP;
    } else if (Mode == GPIO_Mode_Input_PullDown) {
        GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
        GPIO_InitStruct.Pull = GPIO_PULLDOWN;
    } else if (Mode == GPIO_Mode_Output_PushPull) {
        GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    } else if (Mode == GPIO_Mode_Output_OpenDrain) {
        GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    } else {
        return; // 无效模式
    }

    // 初始化 GPIO
    HAL_GPIO_Init(GPIOx, &GPIO_InitStruct);

    // 如果是输出模式，设置初始电平
    if (Mode == GPIO_Mode_Output_PushPull || Mode == GPIO_Mode_Output_OpenDrain) {
        HAL_GPIO_WritePin(GPIOx, 1 << pin_index, (Level == GPIO_High) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    }
}

void NEUQ_GPIO_write(GPIO_Ports_ENUM Port_select, GPIO_Level Level) {
    uint8_t port_index = Port_select / 16;
    uint8_t pin_index  = Port_select % 16;

    GPIO_TypeDef* GPIOx;

    switch (port_index) {
        case 0: GPIOx = GPIOA; break;
        case 1: GPIOx = GPIOB; break;
        case 2: GPIOx = GPIOC; break;
        case 3: GPIOx = GPIOD; break;
        case 4: GPIOx = GPIOE; break;
        default: return;
    }

    HAL_GPIO_WritePin(GPIOx, 1 << pin_index, (Level == GPIO_High) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

GPIO_Level NEUQ_GPIO_read(GPIO_Ports_ENUM Port_select) {
    uint8_t port_index = Port_select / 16;
    uint8_t pin_index  = Port_select % 16;

    GPIO_TypeDef* GPIOx;

    switch (port_index) {
        case 0: GPIOx = GPIOA; break;
        case 1: GPIOx = GPIOB; break;
        case 2: GPIOx = GPIOC; break;
        case 3: GPIOx = GPIOD; break;
        case 4: GPIOx = GPIOE; break;
        default: return GPIO_Low;
    }

    GPIO_PinState state = HAL_GPIO_ReadPin(GPIOx, 1 << pin_index);
    return (state == GPIO_PIN_SET) ? GPIO_High : GPIO_Low;
}

void NEUQ_GPIO_toggle(GPIO_Ports_ENUM Port_select) {
    uint8_t port_index = Port_select / 16;
    uint8_t pin_index  = Port_select % 16;

    GPIO_TypeDef* GPIOx;

    switch (port_index) {
        case 0: GPIOx = GPIOA; break;
        case 1: GPIOx = GPIOB; break;
        case 2: GPIOx = GPIOC; break;
        case 3: GPIOx = GPIOD; break;
        case 4: GPIOx = GPIOE; break;
        default: return;
    }

    HAL_GPIO_TogglePin(GPIOx, 1 << pin_index);
}