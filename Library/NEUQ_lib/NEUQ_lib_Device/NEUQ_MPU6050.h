#ifndef _NEUQ_MPU6050_H_
#define _NEUQ_MPU6050_H_

#include "stm32f4xx_hal.h"

#define MPU6050_IIC_METHOD_HARD_IIC     (1)
#define MPU6050_IIC_METHOD_SOFT_IIC     (2)
#define MPU6050_IIC_METHOD      (MPU6050_IIC_METHOD_HARD_IIC)

#if MPU6050_IIC_METHOD==MPU6050_IIC_METHOD_HARD_IIC

#define MPU6050_HARD_IIC_USE    (Hard_IIC_3)
#define MPU6050_HARD_IIC_SPEED_USE    (400*1000)

#endif

#define MPU6050_ADDR         (0x68 << 1)

// MPU6050 Register Addresses
#define MPU6050_SELF_TEST_X    0x0D
#define MPU6050_SELF_TEST_Y    0x0E
#define MPU6050_SELF_TEST_Z    0x0F
#define MPU6050_SELF_TEST_A    0x10
#define MPU6050_SMPLRT_DIV     0x19
#define MPU6050_CONFIG         0x1A
#define MPU6050_GYRO_CONFIG    0x1B
#define MPU6050_ACCEL_CONFIG   0x1C
#define MPU6050_FIFO_EN        0x23
#define MPU6050_INT_ENABLE     0x38
#define MPU6050_ACCEL_XOUT_H   0x3B
#define MPU6050_ACCEL_XOUT_L   0x3C
#define MPU6050_ACCEL_YOUT_H   0x3D
#define MPU6050_ACCEL_YOUT_L   0x3E
#define MPU6050_ACCEL_ZOUT_H   0x3F
#define MPU6050_ACCEL_ZOUT_L   0x40
#define MPU6050_TEMP_OUT_H     0x41
#define MPU6050_TEMP_OUT_L     0x42
#define MPU6050_GYRO_XOUT_H    0x43
#define MPU6050_GYRO_XOUT_L    0x44
#define MPU6050_GYRO_YOUT_H    0x45
#define MPU6050_GYRO_YOUT_L    0x46
#define MPU6050_GYRO_ZOUT_H    0x47
#define MPU6050_GYRO_ZOUT_L    0x48
#define MPU6050_PWR_MGMT_1     0x6B
#define MPU6050_WHO_AM_I       0x75

// Config values (examples)
#define MPU6050_WAKEUP            0x00
#define MPU6050_DEFAULT_SMPLRT    0x00  // 1kHz / (1+7) = 125Hz
#define MPU6050_DEFAULT_CONFIG    0x03  // DLPF 44Hz
#define MPU6050_ACCEL_FS_2G       0x00
#define MPU6050_ACCEL_FS_4G       0x08
#define MPU6050_ACCEL_FS_8G       0x10
#define MPU6050_ACCEL_FS_16G      0x18
#define MPU6050_GYRO_FS_250       0x00
#define MPU6050_GYRO_FS_500       0x08
#define MPU6050_GYRO_FS_1000      0x10
#define MPU6050_GYRO_FS_2000      0x18
#define MPU6050_FIFO_ENABLE       0x00
#define MPU6050_INT_ENABLE_NONE   0x00


// 用户可选配置（初始化前设置）
#define MPU6050_ACCEL_SCALE     (MPU6050_ACCEL_FS_8G)   // 支持 2/4/8/16 (g)
#define MPU6050_GYRO_SCALE      (MPU6050_GYRO_FS_2000) // 支持 250/500/1000/2000 (°/s)


typedef struct {
    float Accel_X;
    float Accel_Y;
    float Accel_Z;
    float Gyro_X;
    float Gyro_Y;
    float Gyro_Z;
    float Temperature;
} MPU6050_Data;
extern MPU6050_Data MPU6050_Data_get;

uint8_t NEUQ_MPU6050_init(void);
void NEUQ_MPU6050_read_data(void);

#endif 