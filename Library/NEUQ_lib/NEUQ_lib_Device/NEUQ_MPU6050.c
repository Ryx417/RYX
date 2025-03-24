#include "NEUQ_lib_include.h"

MPU6050_Data MPU6050_Data_get={0};

uint8_t NEUQ_MPU6050_init(void){
#if MPU6050_IIC_METHOD==MPU6050_IIC_METHOD_HARD_IIC
    NEUQ_Hard_IIC_init(MPU6050_HARD_IIC_USE,MPU6050_HARD_IIC_SPEED_USE);//启动iic通信
    HAL_Delay(100);
    NEUQ_Hard_IIC_write_8bit_reg(MPU6050_HARD_IIC_USE,MPU6050_ADDR,MPU6050_PWR_MGMT_1,0x00);//唤醒传感器

    uint8_t data=0;
    if(NEUQ_Hard_IIC_read_8bit_reg(MPU6050_HARD_IIC_USE,MPU6050_ADDR,MPU6050_WHO_AM_I,&data,1)!=1){//检查传感器是否在线
        return 0;
    }

    NEUQ_Hard_IIC_write_8bit_reg(MPU6050_HARD_IIC_USE,MPU6050_ADDR,MPU6050_SMPLRT_DIV, MPU6050_DEFAULT_SMPLRT);
    NEUQ_Hard_IIC_write_8bit_reg(MPU6050_HARD_IIC_USE,MPU6050_ADDR,MPU6050_CONFIG, MPU6050_DEFAULT_CONFIG);
    NEUQ_Hard_IIC_write_8bit_reg(MPU6050_HARD_IIC_USE,MPU6050_ADDR,MPU6050_ACCEL_CONFIG, MPU6050_ACCEL_SCALE);
    NEUQ_Hard_IIC_write_8bit_reg(MPU6050_HARD_IIC_USE,MPU6050_ADDR,MPU6050_GYRO_CONFIG, MPU6050_GYRO_SCALE);
    NEUQ_Hard_IIC_write_8bit_reg(MPU6050_HARD_IIC_USE,MPU6050_ADDR,MPU6050_FIFO_EN, MPU6050_FIFO_ENABLE);
    NEUQ_Hard_IIC_write_8bit_reg(MPU6050_HARD_IIC_USE,MPU6050_ADDR,MPU6050_INT_ENABLE, MPU6050_INT_ENABLE_NONE);
#endif
}

void NEUQ_MPU6050_read_data(void){
    uint8_t raw[14];
#if MPU6050_IIC_METHOD==MPU6050_IIC_METHOD_HARD_IIC
    NEUQ_Hard_IIC_read_8bit_reg(MPU6050_HARD_IIC_USE, MPU6050_ADDR, MPU6050_ACCEL_XOUT_H, raw, 14);
#endif

    int16_t ax = (int16_t)(raw[0] << 8 | raw[1]);
    int16_t ay = (int16_t)(raw[2] << 8 | raw[3]);
    int16_t az = (int16_t)(raw[4] << 8 | raw[5]);
    int16_t temp = (int16_t)(raw[6] << 8 | raw[7]);
    int16_t gx = (int16_t)(raw[8] << 8 | raw[9]);
    int16_t gy = (int16_t)(raw[10] << 8 | raw[11]);
    int16_t gz = (int16_t)(raw[12] << 8 | raw[13]);

    float accel_sensitivity;
    switch (MPU6050_ACCEL_SCALE) {
        case MPU6050_ACCEL_FS_2G:  accel_sensitivity = 16384.0f; break;
        case MPU6050_ACCEL_FS_4G:  accel_sensitivity = 8192.0f; break;
        case MPU6050_ACCEL_FS_8G:  accel_sensitivity = 4096.0f; break;
        case MPU6050_ACCEL_FS_16G: accel_sensitivity = 2048.0f; break;
        default: accel_sensitivity = 4096.0f; break; // 默认 ±8g
    }

    float gyro_sensitivity;
    switch (MPU6050_GYRO_SCALE) {
        case MPU6050_GYRO_FS_250:  gyro_sensitivity = 131.0f; break;
        case MPU6050_GYRO_FS_500:  gyro_sensitivity = 65.5f; break;
        case MPU6050_GYRO_FS_1000: gyro_sensitivity = 32.8f; break;
        case MPU6050_GYRO_FS_2000: gyro_sensitivity = 16.4f; break;
        default:   gyro_sensitivity = 65.5f; break; // 默认 ±500°/s
    }

    // 输出单位：g / rad/s / °C
    MPU6050_Data_get.Accel_X = ax / accel_sensitivity;
    MPU6050_Data_get.Accel_Y = ay / accel_sensitivity;
    MPU6050_Data_get.Accel_Z = az / accel_sensitivity;

    float deg_to_rad = 3.1415926f / 180.0f;
    MPU6050_Data_get.Gyro_X = gx / gyro_sensitivity * deg_to_rad;
    MPU6050_Data_get.Gyro_Y = gy / gyro_sensitivity * deg_to_rad;
    MPU6050_Data_get.Gyro_Z = gz / gyro_sensitivity * deg_to_rad;

    MPU6050_Data_get.Temperature = temp / 340.0f + 36.53f;
}