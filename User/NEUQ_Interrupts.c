/*********************************************************************************************************************
* NEUQ Library 即（东北大学秦皇岛分校 开源库）是一个基于官方 HAL 库的第三方开源库
* Copyright (c) 2025 NEUQ SmartCar Lab
*
* 本文件是 NEUQ Library 的一部分
*
* NEUQ Library 是免费软件
* 您可以根据自由软件基金会发布的 GPL（GNU General Public License，即 GNU通用公共许可证）的条款
* 即 GPL 的第3版（即 GPL3.0）或（您选择的）任何后来的版本，重新发布和/或修改它
*
* 本开源库的发布是希望它能发挥作用，但并未对其作任何的保证
* 甚至没有隐含的适销性或适合特定用途的保证
* 更多细节请参见 GPL
*
* 您应该在收到本开源库的同时收到一份 GPL 的副本
* 如果没有，请参阅<https://www.gnu.org/licenses/>
*
* 额外注明：
* 本开源库使用 GPL3.0 开源许可证协议 
* 欢迎各位使用并传播本程序 但修改内容时必须保留作者的版权声明（即本声明）
*
* 文件名称          NEUQ_Interrupts
* 组织名称          东北大学秦皇岛分校 智能车实验室
* 版本信息          查看 libraries/doc 文件夹内 version 文件 版本说明
* 开发环境          MDK-ARM v5.38
* 适用平台          STM32F407VE
*
* 修改记录
* 日期              作者                备注
* 2025-09-05        张瑞        first version
* 2025-09-27        张瑞        加入外部中断回调
********************************************************************************************************************/
#include "../Library/NEUQ_lib/NEUQ_lib_include.h"
#include "NEUQ_Interrupts.h"
#include <stdbool.h>  // 布尔类型

// **************************** PIT中断函数 ****************************
void NEUQ_PIT_1_CALLBACK(void){
    static uint8_t enc_t = 0;
    enc_t++;
    if(enc_t % 5 == 0){ // 5ms更新一次速度
        count_l = NEUQ_Encoder_Read(Encoder_TIM3);
        NEUQ_Encoder_Clear(Encoder_TIM3); // 清零计数器
        count_r = -NEUQ_Encoder_Read(Encoder_TIM4);
        NEUQ_Encoder_Clear(Encoder_TIM4); // 清零计数器
        enc_t = 0;
        // count_r = -NEUQ_Encoder_Read(Encoder_TIM3);
        // NEUQ_Encoder_Clear(Encoder_TIM3); // 清零计数器
        // count_l = -NEUQ_Encoder_Read(Encoder_TIM4);
        // NEUQ_Encoder_Clear(Encoder_TIM4); // 清零计数器
        // enc_t = 0;
    }
    Motor_Run();
    motor_r.target_speed = motor_l.target_speed;
    // NEUQ_GPIO_toggle(PA8);
}

void NEUQ_PIT_2_CALLBACK(void){
    // NEUQ_GPIO_toggle(PA8);
    // Motor_Run();
    MPU6050_ReadData();
    process_uart_data(); // 处理接收到的数据
    place_pid_Update(&place_pid,current_yaw);
}   
// **************************** PIT中断函数 ****************************


// **************************** 串口中断函数 ****************************
extern uint16_t buffer_index;
UART_HandleTypeDef huart3;
// UART_HandleTypeDef huart0;
void TS_UART_0_RX_CALLBACK(uint8_t dat){
    //  if (huart0.Instance == UART_0) {
    //     // 循环缓冲区：写入新数据，覆盖最旧的数据（buffer_index循环递增）
    //     uart_buffer[buffer_index] = dat;
    //     buffer_index = (buffer_index + 1) % 128;  // 取模实现循环
    //     // 无需判断缓冲区是否满，因为循环会自动覆盖
    //     NEUQ_Uart_Enable_RX_Interrupt(UART_0, 0);  // 重新使能中断
    // }
}

// 接收回调函数
void TS_UART_1_RX_CALLBACK(uint8_t dat){
}

void TS_UART_2_RX_CALLBACK(uint8_t dat){
    
}

void TS_UART_3_RX_CALLBACK(uint8_t dat){
    //  if (huart3.Instance == USART3) {
        // 循环缓冲区：写入新数据，覆盖最旧的数据（buffer_index循环递增）
        uart_buffer[buffer_index] = dat;
        // // uart_buffer[buffer_index] = buffer_index;
        // // buffer_index++;
        buffer_index = (buffer_index + 1) % 128;  // 取模实现循环
        // 无需判断缓冲区是否满，因为循环会自动覆盖
        // NEUQ_Uart_Enable_RX_Interrupt(UART_3, 1);  // 重新使能中断
    // }
}
// **************************** 串口中断函数 ****************************


// **************************** 外部中断函数 ****************************
void NEUQ_EXTI0_Callback(void)  {

}

void NEUQ_EXTI1_Callback(void)  {

}

void NEUQ_EXTI2_Callback(void)  {

}

void NEUQ_EXTI3_Callback(void)  {

}

void NEUQ_EXTI4_Callback(void)  {

}

void NEUQ_EXTI5_Callback(void)  {

}

void NEUQ_EXTI6_Callback(void)  {

}

void NEUQ_EXTI7_Callback(void)  {

}

void NEUQ_EXTI8_Callback(void)  {

}

void NEUQ_EXTI9_Callback(void)  {

}

void NEUQ_EXTI10_Callback(void) {

}

void NEUQ_EXTI11_Callback(void) {

}

void NEUQ_EXTI12_Callback(void) {

}

void NEUQ_EXTI13_Callback(void) {

}

void NEUQ_EXTI14_Callback(void) {

}

void NEUQ_EXTI15_Callback(void) {

}
// **************************** 外部中断函数 ****************************