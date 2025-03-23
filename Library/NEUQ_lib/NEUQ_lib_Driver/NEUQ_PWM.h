#ifndef _NEUQ_PWM_H_
#define _NEUQ_PWM_H_
#include "stm32f4xx_hal.h"

#define PWM_MAX (10000)

typedef enum{
    TIM1_CH1_PA8    =0,TIM1_CH1_PE9    =1,
    TIM1_CH2_PA9    =2,TIM1_CH2_PE11   =3,
    TIM1_CH3_PA10   =4,TIM1_CH3_PE13   =5,
    TIM1_CH4_PA11   =6,TIM1_CH4_PE14   =7,

    TIM2_CH1_PA5    =10,TIM2_CH1_PA15   =11,
    TIM2_CH2_PA1    =12,TIM2_CH2_PB3    =13,
    TIM2_CH3_PA2    =14,TIM2_CH3_PB10   =15,
    TIM2_CH4_PA3    =16,TIM2_CH4_PB11   =17,

    TIM3_CH1_PA6    =20,TIM3_CH1_PC6   =21,
    TIM3_CH2_PA7    =22,TIM3_CH2_PC7   =23,
    TIM3_CH3_PB0    =24,TIM3_CH3_PC8   =25,
    TIM3_CH4_PB1    =26,TIM3_CH4_PC9   =27,

    TIM4_CH1_PB6    =30,TIM4_CH1_PD12   =31,
    TIM4_CH2_PB7    =32,TIM4_CH2_PD13   =33,
    TIM4_CH3_PB8    =34,TIM4_CH3_PD14   =35,
    TIM4_CH4_PB9    =36,TIM4_CH4_PC15   =37,

    TIM8_CH1_PC6    =40,TIM8_CH1_PXXX   =41,
    TIM8_CH2_PC7    =42,TIM8_CH2_PXXX   =43,
    TIM8_CH3_PC8    =44,TIM8_CH3_PXXX   =45,
    TIM8_CH4_PC9    =46,TIM8_CH4_PXXX   =47,
}PWM_Ports_ENUM;

/**************************NEUQ_PWM模块接口声明**************************/
void NEUQ_PWM_init(PWM_Ports_ENUM PWM_Port_select,uint32_t frequency,uint32_t duty);
void NEUQ_PWM_set_duty(PWM_Ports_ENUM PWM_Port_select,uint32_t duty);
void NEUQ_PWM_enable_output(PWM_Ports_ENUM PWM_Port_select);
void NEUQ_PWM_diasble_output(PWM_Ports_ENUM PWM_Port_select);
/**************************NEUQ_PWM模块接口声明**************************/

/**************************内部调用**************************/
void PWM_Port_To_GPIO(PWM_Ports_ENUM pwm_port, GPIO_TypeDef **gpio_group, uint16_t *gpio_pin, uint32_t *channel);
/**************************内部调用**************************/


#endif 