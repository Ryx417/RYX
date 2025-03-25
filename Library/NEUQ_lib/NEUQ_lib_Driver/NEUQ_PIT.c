#include "NEUQ_lib_include.h"

TIM_HandleTypeDef TIM_6_Handle={0};
TIM_HandleTypeDef TIM_7_Handle={0};

void NEUQ_PIT_init_ms(PIT_Channel_ENUM DEV_select,uint32_t period){//最大32000ms
    TIM_HandleTypeDef *Handle_use=NULL;

    switch(DEV_select){
        case PIT_CH1:{
            __HAL_RCC_TIM6_CLK_ENABLE();
            TIM_6_Handle.Instance=TIM6;
            Handle_use=&TIM_6_Handle;
            HAL_NVIC_SetPriority(TIM6_DAC_IRQn, 0, 0);
            HAL_NVIC_EnableIRQ(TIM6_DAC_IRQn);
            break;
        }
        case PIT_CH2:{
            __HAL_RCC_TIM7_CLK_ENABLE();
            TIM_7_Handle.Instance=TIM7;
            Handle_use=&TIM_7_Handle;
            HAL_NVIC_SetPriority(TIM7_IRQn, 0, 0);
            HAL_NVIC_EnableIRQ(TIM7_IRQn);
            break;
        }
    }

    uint32_t TIM_clk=84*1000*1000;

    Handle_use->Init.Prescaler = 42*1000-1;  // 84MHz / (42*1000) = 2khz
    Handle_use->Init.CounterMode = TIM_COUNTERMODE_UP;
    Handle_use->Init.Period = period*2-1;
    Handle_use->Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    Handle_use->Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;

    HAL_TIM_Base_Init(Handle_use);
    // 注册回调
    HAL_TIM_RegisterCallback(Handle_use, HAL_TIM_PERIOD_ELAPSED_CB_ID, NEUQ_TIM_PeriodElapsedCallback);
    HAL_TIM_Base_Start_IT(Handle_use);  // 开启中断模式
}

void NEUQ_PIT_init_us(PIT_Channel_ENUM DEV_select,uint32_t period){//最大32000us
    TIM_HandleTypeDef *Handle_use=NULL;

    switch(DEV_select){
        case PIT_CH1:{
            __HAL_RCC_TIM6_CLK_ENABLE();
            TIM_6_Handle.Instance=TIM6;
            Handle_use=&TIM_6_Handle;
            HAL_NVIC_SetPriority(TIM6_DAC_IRQn, 0, 0);
            HAL_NVIC_EnableIRQ(TIM6_DAC_IRQn);
            break;
        }
        case PIT_CH2:{
            __HAL_RCC_TIM7_CLK_ENABLE();
            TIM_7_Handle.Instance=TIM7;
            Handle_use=&TIM_7_Handle;
            HAL_NVIC_SetPriority(TIM7_IRQn, 0, 0);
            HAL_NVIC_EnableIRQ(TIM7_IRQn);
            break;
        }
    }

    uint32_t TIM_clk=84*1000*1000;

    Handle_use->Init.Prescaler = 42-1;  // 84MHz / (42) = 2mhz
    Handle_use->Init.CounterMode = TIM_COUNTERMODE_UP;
    Handle_use->Init.Period = period*2-1;
    Handle_use->Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    Handle_use->Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;

    HAL_TIM_Base_Init(Handle_use);
    // 注册回调
    HAL_TIM_RegisterCallback(Handle_use, HAL_TIM_PERIOD_ELAPSED_CB_ID, NEUQ_TIM_PeriodElapsedCallback);
    HAL_TIM_Base_Start_IT(Handle_use);  // 开启中断模式
}

void TIM6_DAC_IRQHandler(void){
    HAL_TIM_IRQHandler(&TIM_6_Handle);  // HAL 会内部调用注册的回调函数
}

void TIM7_IRQHandler(void){
    HAL_TIM_IRQHandler(&TIM_7_Handle);  // HAL 会内部调用注册的回调函数
}

void NEUQ_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim){
    if (htim->Instance == TIM6){
        NEUQ_PIT_1_CALLBACK();
    }
    if (htim->Instance == TIM7){
        NEUQ_PIT_2_CALLBACK();
    }
}
