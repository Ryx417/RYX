#include "../Library/NEUQ_lib/NEUQ_lib_include.h"

void User_Main(void){
    // NEUQ_Uart_init(UART_0,UART_BAUD_115200);
    NEUQ_Debug_init();
    NEUQ_Delay_init();

    printf("sys init\n");

    // NEUQ_OV5640_init();

    // NEUQ_MPU6050_init();
    NEUQ_LCD200_init();


    NEUQ_LCD200_DisplayPicture(40,0,240,240,(uint16_t*)NEU_logo);

    NEUQ_GPIO_init(PC2,GPIO_Mode_Output_PushPull,GPIO_High);
    NEUQ_GPIO_init(PC8,GPIO_Mode_Output_PushPull,GPIO_High);

    NEUQ_PIT_init_ms(PIT_CH1,1);
    NEUQ_PIT_init_us(PIT_CH2,10);
    // NEUQ_GPIO_init(PB9,GPIO_Mode_Output_PushPull,GPIO_High);

    while(1){
        // printf("UART_0:Welcome TO NEUQ_SmartCar\n");
        // NEUQ_MPU6050_read_data();
        // HAL_Delay(1);
        // printf("%f,%f,%f\n",MPU6050_Data_get.Gyro_X,MPU6050_Data_get.Gyro_Y,MPU6050_Data_get.Gyro_Z);
        // NEUQ_GPIO_toggle(PB9);
    }
}