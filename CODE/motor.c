#include "motor.h"

MotorController motor_l;     
MotorController motor_r;     
// PIDController motor_pid;  // 位置式PID
int32_t count_l = 0;
int32_t count_r = 0;
float output_l = 0.0f; // 左电机输出值
float output_r = 0.0f; // 右电机输出值
extern float tarrpm = 0.0f;
/* 电机初始化 */
void Motor_Init(TIM_HandleTypeDef* htim_enc, TIM_HandleTypeDef* htim_pwm) {
    // 初始化电机参数
    motor_l.target_speed = 10.0f;
    motor_l.current_speed = 0.0f;
    motor_l.last_count = 0;
    motor_l.last_time = HAL_GetTick();
    motor_l.htim_enc = htim_enc;
    motor_l.htim_pwm = htim_pwm;
    
    motor_r.target_speed = 10.0f;
    motor_r.current_speed = 0.0f;
    motor_r.last_count = 0;
    motor_r.last_time = HAL_GetTick();
    motor_r.htim_enc = htim_enc;
    motor_r.htim_pwm = htim_pwm;
    // 初始化PID控制器
    // PID_Init(&pid);  // 位置式PID初始化
    // Incremental_PID_Init(&pid1); // 增量式PID初始化
}


 /* PID控制循环（主循环调用） */
void Motor_Run(void) {
    // motor.current_speed = get_target_speed(); // 更新当前速度
    motor_l.current_speed = count_l; // 更新当前速度
    motor_r.current_speed = count_r; // 更新当前速度
    // // 计算PID输出并应用
    if(system_state == SYSTEM_RUNNING){
    // output = PID_Compute(&pid, motor.target_speed, motor.current_speed);
    
    output_l = -l_speed_pid_Update(&l_speed_pid, -motor_l.target_speed, motor_l.current_speed);
    output_r = r_speed_pid_Update(&r_speed_pid, -motor_r.target_speed, motor_r.current_speed);
    // output_l = 2000;
    // output_r = 2000;
    motor_set_duty(output_l,output_r);
    }
}
// /* 设置电机输出 *///现在只是检测一侧电机，无法根据实际情况进行差速检测！！！！！！！！
// void Motor_SetOutput(float output_l, float output_r) {

//     NEUQ_PWM_set_duty(TIM8_CH1_PC6, output_r);
//     NEUQ_PWM_set_duty(TIM2_CH3_PA2, output_l);
//     // NEUQ_PWM_set_duty(TIM8_CH1_PC6, output_l);
// }
/* 设置目标速度 */
void Motor_SetSpeed(float speed_rpm) {
    motor_l.target_speed = speed_rpm; // 只存储正值，方向由GPIO控制
    motor_r.target_speed = speed_rpm;
    tarrpm =speed_rpm;
}

int judge_target_speed(void) {
    int direction = 0;
    if(tarrpm> 0) direction = motor_l.target_speed;
    else if(tarrpm < 0) direction = -motor_l.target_speed;
    return direction; 
}


void motor_set_duty(float duty_l, float duty_r) {

    if(duty_l > 0)
    {
        NEUQ_GPIO_write(PC7, GPIO_High);
        NEUQ_PWM_set_duty(TIM8_CH1_PC6,  (uint32_t)duty_l);
    }
    else
    {
        NEUQ_GPIO_write(PC7, GPIO_Low);
        NEUQ_PWM_set_duty(TIM8_CH1_PC6,  (uint32_t)-duty_l);
    }

    if(duty_r > 0)
    {
        NEUQ_GPIO_write(PA5, GPIO_High);
        NEUQ_PWM_set_duty(TIM2_CH3_PA2, (uint32_t)duty_r);
    }
    else
    {
        NEUQ_GPIO_write(PA5, GPIO_Low);
        NEUQ_PWM_set_duty(TIM2_CH3_PA2,  (uint32_t)-duty_r);
    }

}