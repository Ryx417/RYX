#include "NEUQ_lib_include.h"

TIM_HandleTypeDef TIM_14_Handle={0};

void NEUQ_Delay_init(void){
    __HAL_RCC_TIM14_CLK_ENABLE();
    TIM_14_Handle.Instance=TIM14;

    TIM_14_Handle.Init.Prescaler = 84-1;  // 84MHz / 84 = 1mhz
    TIM_14_Handle.Init.CounterMode = TIM_COUNTERMODE_UP;
    TIM_14_Handle.Init.Period = 1-1;
    TIM_14_Handle.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    TIM_14_Handle.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;

    HAL_TIM_Base_Init(&TIM_14_Handle);
    HAL_TIM_Base_Start(&TIM_14_Handle);
}

void NEUQ_Delay_us(uint16_t us){
    __HAL_TIM_SET_COUNTER(&TIM_14_Handle, 0);  // 清零计数器
    while (__HAL_TIM_GET_COUNTER(&TIM_14_Handle) < us); // 等待
}

void NEUQ_Delay_ms(uint16_t ms){
    while(ms--){
        NEUQ_Delay_us(1000);
    }
}