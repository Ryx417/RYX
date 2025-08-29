#include "NEUQ_lib_include.h"

TIM_HandleTypeDef Encoder_TIM2_Handle={0};
TIM_HandleTypeDef Encoder_TIM3_Handle={0};
TIM_HandleTypeDef Encoder_TIM4_Handle={0};
TIM_HandleTypeDef Encoder_TIM5_Handle={0};

void NEUQ_Encoder_init(Encoder_DEV_ENUM DEV_select,Encoder_PhaseA_ENUM PhaseA_select,Encoder_PhaseB_ENUM PhaseB_select){
    TIM_HandleTypeDef *htim_use=NULL;
    switch(DEV_select){
        case Encoder_TIM2:{
            __HAL_RCC_TIM2_CLK_ENABLE();
            __HAL_RCC_GPIOA_CLK_ENABLE();
            __HAL_RCC_GPIOB_CLK_ENABLE();
            htim_use=&Encoder_TIM2_Handle;
            htim_use->Instance=TIM2;

            GPIO_InitTypeDef GPIO_initure={0};

            switch(PhaseA_select){
                case Encoder_TIM2_PhaseA_PA0:{
                    GPIO_initure.Pin=GPIO_PIN_0;
                    GPIO_initure.Mode=GPIO_MODE_AF_PP;
                    GPIO_initure.Pull=GPIO_NOPULL;
                    GPIO_initure.Speed=GPIO_SPEED_FREQ_HIGH;
                    GPIO_initure.Alternate=GPIO_AF1_TIM2;
                    HAL_GPIO_Init(GPIOA,&GPIO_initure);
                    break;
                }
                case Encoder_TIM2_PhaseA_PA5:{
                    GPIO_initure.Pin=GPIO_PIN_5;
                    GPIO_initure.Mode=GPIO_MODE_AF_PP;
                    GPIO_initure.Pull=GPIO_NOPULL;
                    GPIO_initure.Speed=GPIO_SPEED_FREQ_HIGH;
                    GPIO_initure.Alternate=GPIO_AF1_TIM2;
                    HAL_GPIO_Init(GPIOA,&GPIO_initure);
                    break;
                }
                case Encoder_TIM2_PhaseA_PA15:{
                    GPIO_initure.Pin=GPIO_PIN_15;
                    GPIO_initure.Mode=GPIO_MODE_AF_PP;
                    GPIO_initure.Pull=GPIO_NOPULL;
                    GPIO_initure.Speed=GPIO_SPEED_FREQ_HIGH;
                    GPIO_initure.Alternate=GPIO_AF1_TIM2;
                    HAL_GPIO_Init(GPIOA,&GPIO_initure);
                    break;
                }
            }

            switch(PhaseB_select){
                case Encoder_TIM2_PhaseB_PA1:{
                    GPIO_initure.Pin=GPIO_PIN_1;
                    GPIO_initure.Mode=GPIO_MODE_AF_PP;
                    GPIO_initure.Pull=GPIO_NOPULL;
                    GPIO_initure.Speed=GPIO_SPEED_FREQ_HIGH;
                    GPIO_initure.Alternate=GPIO_AF1_TIM2;
                    HAL_GPIO_Init(GPIOA,&GPIO_initure);
                    break;
                }
                case Encoder_TIM2_PhaseB_PB3:{
                    GPIO_initure.Pin=GPIO_PIN_3;
                    GPIO_initure.Mode=GPIO_MODE_AF_PP;
                    GPIO_initure.Pull=GPIO_NOPULL;
                    GPIO_initure.Speed=GPIO_SPEED_FREQ_HIGH;
                    GPIO_initure.Alternate=GPIO_AF1_TIM2;
                    HAL_GPIO_Init(GPIOB,&GPIO_initure);
                    break;
                }
            }
            break;
        }
        
        case Encoder_TIM3:{
            __HAL_RCC_TIM3_CLK_ENABLE();
            __HAL_RCC_GPIOA_CLK_ENABLE();
            __HAL_RCC_GPIOB_CLK_ENABLE();
            __HAL_RCC_GPIOC_CLK_ENABLE();
            htim_use=&Encoder_TIM3_Handle;
            htim_use->Instance=TIM3;
            GPIO_InitTypeDef GPIO_initure={0};

            switch(PhaseA_select){
                case Encoder_TIM3_PhaseA_PA6:{
                    GPIO_initure.Pin=GPIO_PIN_6;
                    GPIO_initure.Mode=GPIO_MODE_AF_PP;
                    GPIO_initure.Pull=GPIO_NOPULL;
                    GPIO_initure.Speed=GPIO_SPEED_FREQ_HIGH;
                    GPIO_initure.Alternate=GPIO_AF2_TIM3;
                    HAL_GPIO_Init(GPIOA,&GPIO_initure);
                    break;
                }
                case Encoder_TIM3_PhaseA_PB4:{
                    GPIO_initure.Pin=GPIO_PIN_4;
                    GPIO_initure.Mode=GPIO_MODE_AF_PP;
                    GPIO_initure.Pull=GPIO_NOPULL;
                    GPIO_initure.Speed=GPIO_SPEED_FREQ_HIGH;
                    GPIO_initure.Alternate=GPIO_AF2_TIM3;
                    HAL_GPIO_Init(GPIOB,&GPIO_initure);
                    break;
                }
                case Encoder_TIM3_PhaseA_PC6:{
                    GPIO_initure.Pin=GPIO_PIN_6;
                    GPIO_initure.Mode=GPIO_MODE_AF_PP;
                    GPIO_initure.Pull=GPIO_NOPULL;
                    GPIO_initure.Speed=GPIO_SPEED_FREQ_HIGH;
                    GPIO_initure.Alternate=GPIO_AF2_TIM3;
                    HAL_GPIO_Init(GPIOC,&GPIO_initure);
                    break;
                }
            }

            switch(PhaseB_select){
                case Encoder_TIM3_PhaseB_PA7:{
                    GPIO_initure.Pin=GPIO_PIN_7;
                    GPIO_initure.Mode=GPIO_MODE_AF_PP;
                    GPIO_initure.Pull=GPIO_NOPULL;
                    GPIO_initure.Speed=GPIO_SPEED_FREQ_HIGH;
                    GPIO_initure.Alternate=GPIO_AF2_TIM3;
                    HAL_GPIO_Init(GPIOA,&GPIO_initure);
                    break;
                }
                case Encoder_TIM3_PhaseB_PB5:{
                    GPIO_initure.Pin=GPIO_PIN_5;
                    GPIO_initure.Mode=GPIO_MODE_AF_PP;
                    GPIO_initure.Pull=GPIO_NOPULL;
                    GPIO_initure.Speed=GPIO_SPEED_FREQ_HIGH;
                    GPIO_initure.Alternate=GPIO_AF2_TIM3;
                    HAL_GPIO_Init(GPIOB,&GPIO_initure);
                    break;
                }
                case Encoder_TIM3_PhaseB_PC7:{
                    GPIO_initure.Pin=GPIO_PIN_7;
                    GPIO_initure.Mode=GPIO_MODE_AF_PP;
                    GPIO_initure.Pull=GPIO_NOPULL;
                    GPIO_initure.Speed=GPIO_SPEED_FREQ_HIGH;
                    GPIO_initure.Alternate=GPIO_AF2_TIM3;
                    HAL_GPIO_Init(GPIOC,&GPIO_initure);
                    break;
                }
            }
            break;
        }
        
        case Encoder_TIM4:{
            __HAL_RCC_TIM4_CLK_ENABLE();
            __HAL_RCC_GPIOB_CLK_ENABLE();
            __HAL_RCC_GPIOD_CLK_ENABLE();
            htim_use=&Encoder_TIM4_Handle;
            htim_use->Instance=TIM4;
            GPIO_InitTypeDef GPIO_initure={0};

            switch(PhaseA_select){
                case Encoder_TIM4_PhaseA_PB6:{
                    GPIO_initure.Pin=GPIO_PIN_6;
                    GPIO_initure.Mode=GPIO_MODE_AF_PP;
                    GPIO_initure.Pull=GPIO_NOPULL;
                    GPIO_initure.Speed=GPIO_SPEED_FREQ_HIGH;
                    GPIO_initure.Alternate=GPIO_AF2_TIM4;
                    HAL_GPIO_Init(GPIOB,&GPIO_initure);
                    break;
                }
                case Encoder_TIM4_PhaseA_PD12:{
                    GPIO_initure.Pin=GPIO_PIN_12;
                    GPIO_initure.Mode=GPIO_MODE_AF_PP;
                    GPIO_initure.Pull=GPIO_NOPULL;
                    GPIO_initure.Speed=GPIO_SPEED_FREQ_HIGH;
                    GPIO_initure.Alternate=GPIO_AF2_TIM4;
                    HAL_GPIO_Init(GPIOD,&GPIO_initure);
                    break;
                }
            }

            switch(PhaseB_select){
                case Encoder_TIM4_PhaseB_PB7:{
                    GPIO_initure.Pin=GPIO_PIN_7;
                    GPIO_initure.Mode=GPIO_MODE_AF_PP;
                    GPIO_initure.Pull=GPIO_NOPULL;
                    GPIO_initure.Speed=GPIO_SPEED_FREQ_HIGH;
                    GPIO_initure.Alternate=GPIO_AF2_TIM4;
                    HAL_GPIO_Init(GPIOB,&GPIO_initure);
                    break;
                }
                case Encoder_TIM4_PhaseB_PD13:{
                    GPIO_initure.Pin=GPIO_PIN_13;
                    GPIO_initure.Mode=GPIO_MODE_AF_PP;
                    GPIO_initure.Pull=GPIO_NOPULL;
                    GPIO_initure.Speed=GPIO_SPEED_FREQ_HIGH;
                    GPIO_initure.Alternate=GPIO_AF2_TIM4;
                    HAL_GPIO_Init(GPIOD,&GPIO_initure);
                    break;
                }
            }
            break;
        }
        
        case Encoder_TIM5:{
            __HAL_RCC_TIM5_CLK_ENABLE();
            __HAL_RCC_GPIOA_CLK_ENABLE();
            htim_use=&Encoder_TIM5_Handle;
            htim_use->Instance=TIM5;
            GPIO_InitTypeDef GPIO_initure={0};

            switch(PhaseA_select){
                case Encoder_TIM5_PhaseA_PA0:{
                    GPIO_initure.Pin=GPIO_PIN_0;
                    GPIO_initure.Mode=GPIO_MODE_AF_PP;
                    GPIO_initure.Pull=GPIO_NOPULL;
                    GPIO_initure.Speed=GPIO_SPEED_FREQ_HIGH;
                    GPIO_initure.Alternate=GPIO_AF2_TIM5;
                    HAL_GPIO_Init(GPIOA,&GPIO_initure);
                    break;
                }
            }

            switch(PhaseB_select){
                case Encoder_TIM5_PhaseB_PA1:{
                    GPIO_initure.Pin=GPIO_PIN_1;
                    GPIO_initure.Mode=GPIO_MODE_AF_PP;
                    GPIO_initure.Pull=GPIO_NOPULL;
                    GPIO_initure.Speed=GPIO_SPEED_FREQ_HIGH;
                    GPIO_initure.Alternate=GPIO_AF2_TIM5;
                    HAL_GPIO_Init(GPIOA,&GPIO_initure);
                    break;
                }
            }
            break;
        }
    }

    htim_use->Init.ClockDivision=TIM_CLOCKDIVISION_DIV1;
    htim_use->Init.Prescaler=1-1;
    htim_use->Init.CounterMode=TIM_COUNTERMODE_UP;
    htim_use->Init.Period=0xFFFF;
    htim_use->Init.AutoReloadPreload=TIM_AUTORELOAD_PRELOAD_DISABLE;

	TIM_Encoder_InitTypeDef TIM_ENC_init;
	TIM_ENC_init.EncoderMode = TIM_ENCODERMODE_TI12;  // 设置为编码器模式
	TIM_ENC_init.IC1Polarity = TIM_ICPOLARITY_RISING; // 输入1极性，通常选择上升沿或下降沿
	TIM_ENC_init.IC1Selection = TIM_ICSELECTION_DIRECTTI; // 输入选择：直接TI（编码器模式）
	TIM_ENC_init.IC2Polarity = TIM_ICPOLARITY_RISING; // 输入2极性
	TIM_ENC_init.IC2Selection = TIM_ICSELECTION_DIRECTTI; // 输入选择：直接TI

    HAL_TIM_Encoder_Init(htim_use, &TIM_ENC_init);
    HAL_TIM_Encoder_Start(htim_use,TIM_CHANNEL_ALL);

}

int32_t NEUQ_Encoder_Read(Encoder_DEV_ENUM DEV_select){
    TIM_HandleTypeDef *htim_use=NULL;
    switch(DEV_select){
        case Encoder_TIM2:{
            htim_use=&Encoder_TIM2_Handle;
            break;
        }
        
        case Encoder_TIM3:{
            htim_use=&Encoder_TIM3_Handle;
            break;
        }
        
        case Encoder_TIM4:{
            htim_use=&Encoder_TIM4_Handle;
            break;
        }
        
        case Encoder_TIM5:{
            htim_use=&Encoder_TIM5_Handle;
            break;
        }
    }

    int32_t count=(int32_t)((uint16_t)__HAL_TIM_GET_COUNTER(htim_use)-0x7FFF);
    return count;
}

void NEUQ_Encoder_Clear(Encoder_DEV_ENUM DEV_select){
    TIM_HandleTypeDef *htim_use=NULL;
    switch(DEV_select){
        case Encoder_TIM2:{
            htim_use=&Encoder_TIM2_Handle;
            break;
        }

        case Encoder_TIM3:{
            htim_use=&Encoder_TIM3_Handle;
            break;
        }

        case Encoder_TIM4:{
            htim_use=&Encoder_TIM4_Handle;
            break;
        }

        case Encoder_TIM5:{
            htim_use=&Encoder_TIM5_Handle;
            break;
        }
    }
    __HAL_TIM_SET_COUNTER(htim_use, 0x7FFF);
}
