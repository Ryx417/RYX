#ifndef _NEUQ_ENCODER_H_
#define _NEUQ_ENCODER_H_

#include "stm32f4xx_hal.h"

typedef enum{
    Encoder_TIM2,
    Encoder_TIM3,
    Encoder_TIM4,
    Encoder_TIM5
}Encoder_DEV_ENUM;

typedef enum{
    Encoder_TIM2_PhaseA_PA0,
    Encoder_TIM2_PhaseA_PA5,
    Encoder_TIM2_PhaseA_PA15,

    Encoder_TIM3_PhaseA_PA6,
    Encoder_TIM3_PhaseA_PB4,
    Encoder_TIM3_PhaseA_PC6,

    Encoder_TIM4_PhaseA_PB6,
    Encoder_TIM4_PhaseA_PD12,

    Encoder_TIM5_PhaseA_PA0,
}Encoder_PhaseA_ENUM;

typedef enum{
    Encoder_TIM2_PhaseB_PA1,
    Encoder_TIM2_PhaseB_PB3,

    Encoder_TIM3_PhaseB_PA7,
    Encoder_TIM3_PhaseB_PB5,
    Encoder_TIM3_PhaseB_PC7,

    Encoder_TIM4_PhaseB_PB7,
    Encoder_TIM4_PhaseB_PD13,

    Encoder_TIM5_PhaseB_PA1,
}Encoder_PhaseB_ENUM;

void NEUQ_Encoder_init(Encoder_DEV_ENUM DEV_select,Encoder_PhaseA_ENUM PhaseA_select,Encoder_PhaseB_ENUM PhaseB_select);
int32_t NEUQ_Encoder_Read(Encoder_DEV_ENUM DEV_select);
void NEUQ_Encoder_Clear(Encoder_DEV_ENUM DEV_select);

#endif 