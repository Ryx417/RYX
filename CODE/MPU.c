#include "MPU.h"

// 静态全局变量
static MPU6050_PhysicalData_t MPU6050_PhysicalData = {0};
static MPU6050_Attitude_t MPU6050_Attitude = {0};
static uint8_t MPU6050_DataReady = 0;

// 全局变量
static float roll = 0.0f, pitch = 0.0f, yaw = 0.0f;

// 用于存储历史数据计算角加速度
static float prev_gyro_x = 0.0f, prev_gyro_y = 0.0f, prev_gyro_z = 0.0f;
static float angular_accel_x = 0.0f, angular_accel_y = 0.0f, angular_accel_z = 0.0f;
// static uint32_t prev_time_ms = 0; 
static uint8_t first_update = 1;


uint8_t MPU6050_Init(void)
{   
    printf("MPU6050_Init: Starting...\n");
    
    // 重置姿态角为0度
    roll = pitch = yaw = 0.0f;

    // 初始化历史数据
    first_update = 1;
    prev_gyro_x = prev_gyro_y = prev_gyro_z = 0.0f;
    angular_accel_x = angular_accel_y = angular_accel_z = 0.0f;

    // 先初始化I2C硬件
    printf("MPU6050_Init: Initializing I2C...\n");
    NEUQ_Hard_IIC_init(MPU6050_HARD_IIC_USE, 400000);
    
    // 然后初始化MPU6050
    printf("MPU6050_Init: Initializing MPU6050 device...\n");
    if(!NEUQ_MPU6050_init())
    {
        printf("MPU6050_Init: Device initialization failed!\n");
        return 0;
    }
        // 读取初始数据并显示
    NEUQ_MPU6050_read_data();
    float ax = MPU6050_acc_transition(mpu6050_acc_x);
    float ay = MPU6050_acc_transition(mpu6050_acc_y);
    float az = MPU6050_acc_transition(mpu6050_acc_z);
    printf("Initial Acc: ax=%.3f g, ay=%.3f g, az=%.3f g\n", ax, ay, az);
    
    float gx = MPU6050_gyro_transition(mpu6050_gyro_x);
    float gy = MPU6050_gyro_transition(mpu6050_gyro_y);
    float gz = MPU6050_gyro_transition(mpu6050_gyro_z);
    printf("Initial Gyro: gx=%.3f rad/s, gy=%.3f rad/s, gz=%.3f rad/s\n", gx, gy, gz);
    printf("MPU6050_Init: Success!\n");
    return 1;
}

// 读取并处理MPU数据
uint8_t MPU6050_ReadData(void)
{   
    MPU6050_ConvertToPhysical();
    MPU6050_DataReady = 1;
    
    return 1;
}

// 转换为物理量 - 直接使用转换函数
void MPU6050_ConvertToPhysical(void)
{   
    // 直接使用MPU6050库的转换函数
    MPU6050_PhysicalData.accel_x = MPU6050_acc_transition(mpu6050_acc_x);
    MPU6050_PhysicalData.accel_y = MPU6050_acc_transition(mpu6050_acc_y);
    MPU6050_PhysicalData.accel_z = MPU6050_acc_transition(mpu6050_acc_z);
    
    // 陀螺仪数据转换为弧度/秒
    MPU6050_PhysicalData.gyro_x = MPU6050_gyro_transition(mpu6050_gyro_x) * DEG_TO_RAD;
    MPU6050_PhysicalData.gyro_y = MPU6050_gyro_transition(mpu6050_gyro_y) * DEG_TO_RAD;
    MPU6050_PhysicalData.gyro_z = MPU6050_gyro_transition(mpu6050_gyro_z) * DEG_TO_RAD;
    
    MPU6050_PhysicalData.temperature = MPU6050_Data_get.Temperature;
}

// 互补滤波融合
uint8_t MPU6050_UpdateAttitude(float dt)
{
    if(dt <= 0.0f) {
        return 0;
    }

    if(!MPU6050_ReadData()) {
        return 0;
    }

    // // 保存历史角速度用于计算角加速度
    // if(!first_update)
    // {
    //     prev_gyro_x = MPU6050_PhysicalData.gyro_x;
    //     prev_gyro_y = MPU6050_PhysicalData.gyro_y;
    //     prev_gyro_z = MPU6050_PhysicalData.gyro_z;
    //     prev_time_ms = NEUQ_Get_Timer_Value_ms();
    //     first_update = 0;
    //      printf("First update: initialized history data\n");
    //     return 1;  // 第一次只初始化，不计算角加速度
    // }
    // else
    // {
    //     prev_gyro_x = MPU6050_PhysicalData.gyro_x;
    //     prev_gyro_y = MPU6050_PhysicalData.gyro_y;
    //     prev_gyro_z = MPU6050_PhysicalData.gyro_z;
    //     prev_time_ms = NEUQ_Get_Timer_Value_ms();
    // }

        // 获取当前角速度
    float current_gyro_x = MPU6050_PhysicalData.gyro_x;
    float current_gyro_y = MPU6050_PhysicalData.gyro_y;
    float current_gyro_z = MPU6050_PhysicalData.gyro_z;
    
    // 计算角加速度（如果不是第一次更新）
    if(!first_update && dt > 0.001f && dt < 0.1f)
    {
        angular_accel_x = (current_gyro_x - prev_gyro_x) / dt;
        angular_accel_y = (current_gyro_y - prev_gyro_y) / dt;
        angular_accel_z = (current_gyro_z - prev_gyro_z) / dt;
    }
    else if(first_update)
    {
        // 第一次更新，只初始化历史数据
        printf("First update: initialized history data\n");
        first_update = 0;
    }
    
    // 更新历史数据
    prev_gyro_x = current_gyro_x;
    prev_gyro_y = current_gyro_y;
    prev_gyro_z = current_gyro_z;

    // 检查加速度计数据有效性
    float acc_magnitude = sqrtf(MPU6050_PhysicalData.accel_x * MPU6050_PhysicalData.accel_x + 
                               MPU6050_PhysicalData.accel_y * MPU6050_PhysicalData.accel_y + 
                               MPU6050_PhysicalData.accel_z * MPU6050_PhysicalData.accel_z);
    
    // 从加速度计计算角度（弧度）
    float acc_roll = atan2f(MPU6050_PhysicalData.accel_y, MPU6050_PhysicalData.accel_z);
    float acc_pitch = atan2f(-MPU6050_PhysicalData.accel_x, 
                            sqrtf(MPU6050_PhysicalData.accel_y * MPU6050_PhysicalData.accel_y + 
                                 MPU6050_PhysicalData.accel_z * MPU6050_PhysicalData.accel_z));
    
    // 从陀螺仪角速度积分得到角度变化（弧度）
    float gyro_roll = roll + MPU6050_PhysicalData.gyro_x * dt;
    float gyro_pitch = pitch + MPU6050_PhysicalData.gyro_y * dt;
    
    // 动态调整互补滤波系数
    float current_alpha = COMP_FILTER_ALPHA;
    if(acc_magnitude > 0.8f && acc_magnitude < 1.2f)
    {
        current_alpha = 0.98f;  // 静止状态更信任加速度计
    }
    else if(acc_magnitude > 0.7f && acc_magnitude < 1.3f)
    {
        current_alpha = 0.95f;  // 轻微运动平衡融合
    }
    else
    {
        current_alpha = 0.99f;  // 剧烈运动主要依赖陀螺仪
    }
    
    // 互补滤波融合（使用弧度）
    roll = current_alpha * gyro_roll + (1.0f - current_alpha) * acc_roll;
    pitch = current_alpha * gyro_pitch + (1.0f - current_alpha) * acc_pitch;
    yaw += MPU6050_PhysicalData.gyro_z * dt;
    
    // 角度归一化（弧度制，±π）
    if(roll > M_PI) roll -= 2.0f * M_PI;
    else if(roll < -M_PI) roll += 2.0f * M_PI;
    
    if(pitch > M_PI) pitch -= 2.0f * M_PI;
    else if(pitch < -M_PI) pitch += 2.0f * M_PI;
    
    if(yaw > M_PI) yaw -= 2.0f * M_PI;
    else if(yaw < -M_PI) yaw += 2.0f * M_PI;

    // 更新当前姿态数据（转换为度输出）
    MPU6050_Attitude.roll = roll * RAD_TO_DEG;
    MPU6050_Attitude.pitch = pitch * RAD_TO_DEG;
    MPU6050_Attitude.yaw = yaw * RAD_TO_DEG;

    return 1;
}
MPU6050_AngularData_t angular_data = {0};
// 通用函数获取指定轴的角数据
MPU6050_AngularData_t MPU6050_GetAngularData(uint8_t axis)
{   
    // MPU6050_AngularData_t angular_data = {0};
    
    switch(axis)
    {
        case AXIS_PITCH:
            angular_data.angular_velocity = MPU6050_PhysicalData.gyro_y;
            angular_data.angular_acceleration = angular_accel_y;
            break;
        case AXIS_ROLL:
            angular_data.angular_velocity = MPU6050_PhysicalData.gyro_x;
            angular_data.angular_acceleration = angular_accel_x;
            break;
        case AXIS_YAW:
            angular_data.angular_velocity = MPU6050_PhysicalData.gyro_z;
            angular_data.angular_acceleration = angular_accel_z;
            break;
        default:
            break;
    }
    
    return angular_data;
}

uint8_t MPU6050_IsDataReady(void)
{
    return MPU6050_DataReady;
}

MPU6050_AngularData_t MPU6050_GetPitchAngularData(void)
{
    return MPU6050_GetAngularData(AXIS_PITCH);
}

MPU6050_AngularData_t MPU6050_GetRollAngularData(void)
{
    return MPU6050_GetAngularData(AXIS_ROLL);
}

MPU6050_AngularData_t MPU6050_GetYawAngularData(void)
{
    return MPU6050_GetAngularData(AXIS_YAW);
}

MPU6050_Attitude_t MPU6050_GetAttitude(void)
{
    return MPU6050_Attitude;
}

MPU6050_PhysicalData_t MPU6050_GetPhysicalData(void)
{
    return MPU6050_PhysicalData;
}
// MPU6050_AngularData_t pitch_data = MPU6050_GetPitchAngularData();
// MPU6050_AngularData_t roll_data = MPU6050_GetRollAngularData();
// MPU6050_AngularData_t yaw_data = MPU6050_GetYawAngularData();

// // 获取具体数据
// float gyro_x = roll_data.angular_velocity;        // 横滚角角速度 (rad/s)
// float angular_accel_x = roll_data.angular_acceleration; // 横滚角角加速度 (rad/s²)

// float gyro_y = pitch_data.angular_velocity;       // 俯仰角角速度 (rad/s)
// float angular_accel_y = pitch_data.angular_acceleration; // 俯仰角角加速度 (rad/s²)

// float gyro_z = yaw_data.angular_velocity;         // 偏航角角速度 (rad/s)
// float angular_accel_z = yaw_data.angular_acceleration; // 偏航角角加速度 (rad/s²)
// MPU6050_PhysicalData_t physical = MPU6050_GetPhysicalData();
// MPU6050_AngularData_t yaw_data = MPU6050_GetYawAngularData();