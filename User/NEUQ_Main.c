#include "../Library/NEUQ_lib/NEUQ_lib_include.h"

void User_Main(void){
    // NEUQ_Uart_init(UART_0,UART_BAUD_115200);
    NEUQ_Debug_init();

    printf("sys init\n");

    NEUQ_MPU6050_init();
    NEUQ_LCD200_init();

    while(1){
        // printf("UART_0:Welcome TO NEUQ_SmartCar\n");
        // NEUQ_MPU6050_read_data();
        // HAL_Delay(100);
        // printf("%f,%f,%f\n",MPU6050_Data_get.Gyro_X,MPU6050_Data_get.Gyro_Y,MPU6050_Data_get.Gyro_Z);
    }
}