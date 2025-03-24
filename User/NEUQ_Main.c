#include "../Library/NEUQ_lib/NEUQ_lib_include.h"

void User_Main(void){
    // NEUQ_Uart_init(UART_0,UART_BAUD_115200);
    NEUQ_Debug_init();

    printf("sys init\n");

    NEUQ_MPU6050_init();

    while(1){
        // printf("UART_0:Welcome TO NEUQ_SmartCar\n");

    }
}