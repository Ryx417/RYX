#ifndef _NEUQ_PIT_H_
#define _NEUQ_PIT_H_

#include "stm32f4xx_hal.h"

typedef enum{
    PIT_CH1,        //TIM6
    PIT_CH2,        //TIM7
}PIT_Channel_ENUM;

void NEUQ_PIT_init_ms(PIT_Channel_ENUM DEV_select,uint32_t period);
void NEUQ_PIT_init_us(PIT_Channel_ENUM DEV_select,uint32_t period);




void NEUQ_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim);

#endif 