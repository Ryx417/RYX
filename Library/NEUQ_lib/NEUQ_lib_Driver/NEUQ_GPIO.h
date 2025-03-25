#ifndef _NEUQ_GPIO_H_
#define _NEUQ_GPIO_H_

#include "stm32f4xx_hal.h"

typedef enum {
    // Port A
    PA0 = 0 * 16,  PA1,  PA2,  PA3,  PA4,  PA5,  PA6,  PA7,
    PA8,           PA9,  PA10, PA11, PA12, PA13, PA14, PA15,

    // Port B
    PB0 = 1 * 16,  PB1,  PB2,  PB3,  PB4,  PB5,  PB6,  PB7,
    PB8,           PB9,  PB10, PB11, PB12, PB13, PB14, PB15,

    // Port C
    PC0 = 2 * 16,  PC1,  PC2,  PC3,  PC4,  PC5,  PC6,  PC7,
    PC8,           PC9,  PC10, PC11, PC12, PC13, PC14, PC15,

    // Port D
    PD0 = 3 * 16,  PD1,  PD2,  PD3,  PD4,  PD5,  PD6,  PD7,
    PD8,           PD9,  PD10, PD11, PD12, PD13, PD14, PD15,

    // Port E
    PE0 = 4 * 16,  PE1,  PE2,  PE3,  PE4,  PE5,  PE6,  PE7,
    PE8,           PE9,  PE10, PE11, PE12, PE13, PE14, PE15
} GPIO_Ports_ENUM;

typedef enum{
    GPIO_Mode_Input_Floating,
    GPIO_Mode_Input_PullUp,
    GPIO_Mode_Input_PullDown,

    GPIO_Mode_Output_PushPull,
    GPIO_Mode_Output_OpenDrain,
}GPIO_Mode_ENUM;

typedef enum{
    GPIO_Low,
    GPIO_High,
}GPIO_Level;

void NEUQ_GPIO_init(GPIO_Ports_ENUM Port_select, GPIO_Mode_ENUM Mode, GPIO_Level Level);
void NEUQ_GPIO_write(GPIO_Ports_ENUM Port_select, GPIO_Level Level);
GPIO_Level NEUQ_GPIO_read(GPIO_Ports_ENUM Port_select);
void NEUQ_GPIO_toggle(GPIO_Ports_ENUM Port_select);

#endif 