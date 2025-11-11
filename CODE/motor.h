#ifndef __MOTOR_H
#define __MOTOR_H

#include "stm32f4xx_hal.h"
#include "NEUQ_lib_include.h"
#include <math.h>

typedef struct {
    float target_speed;    // 目标转速 (RPM)
    float current_speed;   // 当前转速 (RPM)
    int32_t last_count;    // 上次编码器计数值
    uint32_t last_time;    // 上次更新时间
    TIM_HandleTypeDef* htim_enc; // 编码器定时器
    TIM_HandleTypeDef* htim_pwm; // PWM定时器
} MotorController;

extern int32_t count_l;
extern int32_t count_r;
extern float output_l;
extern float output_r;
extern MotorController motor_l;     
extern MotorController motor_r;
// 函数声明
void Motor_Init(TIM_HandleTypeDef* htim_enc, TIM_HandleTypeDef* htim_pwm);
void Motor_Run(void);
void Motor_SetSpeed(float speed_rpm);
void Motor_SetOutput(float output_l, float output_r);
int get_target_speed(void);
int judge_target_speed(void);
void motor_set_duty(float duty_l, float duty_r);

#endif