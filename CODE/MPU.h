#ifndef MPU_H
#define MPU_H

#include "stm32f4xx.h"
#include "NEUQ_lib_include.h"
#include "NEUQ_MPU6050.h"
#include <math.h>
#include "NEUQ_Hard_IIC.h"

// 数学常量定义
#ifndef M_PI
#define M_PI 3.14159265358979323846f
#endif

#define MPU6050_HARD_IIC_USE    (Hard_IIC_3)

#define RAD_TO_DEG (180.0f / M_PI)
#define DEG_TO_RAD (M_PI / 180.0f)

// 互补滤波参数
#define COMP_FILTER_ALPHA    0.98f    // 互补滤波系数
#define CALIBRATION_SAMPLES  500      // 校准样本数

// 物理量数据结构体
typedef struct {
    float accel_x;            // X轴加速度 (g)
    float accel_y;            // Y轴加速度 (g)
    float accel_z;            // Z轴加速度 (g)
    float gyro_x;             // X轴角速度 (°/s)
    float gyro_y;             // Y轴角速度 (°/s)
    float gyro_z;             // Z轴角速度 (°/s)
    float temperature;        // 温度 (°C)
} MPU6050_PhysicalData_t;

// 姿态角结构体
typedef struct {
    float roll;               // 横滚角 (度)
    float pitch;              // 俯仰角 (度)
    float yaw;                // 偏航角 (度)
} MPU6050_Attitude_t;

typedef struct {
    float angular_velocity;   // 角速度 (rad/s)
    float angular_acceleration; // 角加速度 (rad/s²)
} MPU6050_AngularData_t;

/* 函数声明 */
uint8_t MPU6050_Init(void);                                   // 初始化MPU6050
uint8_t MPU6050_ReadData(void);                               // 读取并处理MPU数据
void MPU6050_ConvertToPhysical(void);                         // 转换为物理量
uint8_t MPU6050_UpdateAttitude(float dt);  
uint8_t MPU6050_IsDataReady(void);  // 检查数据是否就绪                   // 更新姿态

MPU6050_AngularData_t MPU6050_GetPitchAngularData(void);      // 获取俯仰角角速度和角加速度
MPU6050_AngularData_t MPU6050_GetRollAngularData(void);       // 获取横滚角角速度和角加速度
MPU6050_AngularData_t MPU6050_GetYawAngularData(void);        // 获取偏航角角速度和角加速度

// 辅助函数
MPU6050_Attitude_t MPU6050_GetAttitude(void);                 // 获取当前姿态角
MPU6050_PhysicalData_t MPU6050_GetPhysicalData(void);         // 获取当前物理量数据
// 轴定义
#define AXIS_PITCH 0
#define AXIS_ROLL  1
#define AXIS_YAW   2


extern  MPU6050_AngularData_t angular_data;
#endif /* MPU_H */