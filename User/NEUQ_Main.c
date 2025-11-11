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
* 文件名称          NEUQ_Main
* 组织名称          东北大学秦皇岛分校 智能车实验室
* 版本信息          查看 libraries/doc 文件夹内 version 文件 版本说明
* 开发环境          MDK-ARM v5.38
* 适用平台          STM32F407VE
*
* 修改记录
* 日期              作者                备注
* 2025-09-05        张瑞        first version
********************************************************************************************************************/
#include "../Library/NEUQ_lib/NEUQ_lib_include.h"
#include "stm32f4xx_hal.h"

uint32_t system_tick = 0;
extern MotorController motor;
extern PIDController pid;

// **************************** 代码区域 ****************************
void User_Main(void){
    NEUQ_Debug_init();// 初始化默认调试串口
    NEUQ_Delay_init();//延迟初始化函数
    // // 此处编写用户代码 例如外设初始化代码等
    /* 外设初始化 */
    NEUQ_GPIO_init(PA8,GPIO_Mode_Output_PushPull,GPIO_Low);// 初始化PA8为推挽输出
    // /* 初始化菜单系统 */
    NEUQ_LCD200_init();
    NEUQ_GPIO_init(PA5, GPIO_Mode_Output_PushPull, GPIO_High);//左！！
    NEUQ_GPIO_init(PC7, GPIO_Mode_Output_PushPull, GPIO_High);//右！！
    NEUQ_PWM_init(TIM2_CH3_PA2,4000,0);// 左！！初始化TIM2_CH3_PA2为4kHz，
    NEUQ_PWM_init(TIM8_CH1_PC6,4000,0);// 右！！初始化TIM3_CH1_PA6为4kHz，
    NEUQ_Encoder_init(Encoder_TIM3, Encoder_TIM3_PhaseA_PA6, Encoder_TIM3_PhaseB_PA7);// 右！！
    NEUQ_Encoder_init(Encoder_TIM4, Encoder_TIM4_PhaseA_PB6, Encoder_TIM4_PhaseB_PB7);// 左！！
    // PID_Init(&pid);
    // Incremental_PID_Init(&pid1);
    Cascade_PID_place_init();
    Cascade_PID_L_init();
    Cascade_PID_r_init();
    KEY_Init(); // 初始化按键
    Menu_Init();
    NEUQ_PIT_init_ms(PIT_CH1,5); // 初始化PIT1，周期5ms
    NEUQ_PIT_init_ms(PIT_CH2,10); // 初始化PIT2，周期10ms
    mpu_solve_zero(); // 陀螺仪零偏标定
    MPU6050_Init();
    // NEUQ_Uart_init(UART_3,UART_BAUD_2000000);
    // NEUQ_Uart_Enable_RX_Interrupt(UART_3,5);
    // 此处编写用户代码 例如外设初始化代码等
    while(1){
        // // 此处编写需要循环执行的代码
        uint32_t now = HAL_GetTick();
        // NEUQ_GPIO_toggle(PA8);
        // NEUQ_Delay_ms(500);
        /* 每10ms处理菜单和按键 */
        if (now - system_tick >= 10) {
            system_tick = now;
            /* 处理菜单和按键 */
            Menu_Process();
            system_tick = now;
        }
        /* 如果系统处于运行状态，执行电机控制 */
        // send_yaw_data(15.00,UART_0);
        if (system_state == SYSTEM_RUNNING) {
            static uint8_t i = 0;
            if (i == 0)
            {
               Motor_SetSpeed(0);
               i = 1;
            }
        int tarspd = judge_target_speed();
        printf("%.2f,%d,%d,%f,%f,%d,%f,%f\n",current_yaw,-count_l,-count_r,output_l,-output_r,tarspd,r_speed_pid.r_speed_error,motor_r.current_speed);
        // printf("%d\n",buffer_index);
    }
    }
}



/*1.将方向环加入到PIT中
3.get_current_yaw_angle写好
4.gyro_z写好
把PID的三个参数打出来，看看方向速度调的是不是一个，是一个的话要改指针
IMU添加
接收上位机数据放到中断中
*/