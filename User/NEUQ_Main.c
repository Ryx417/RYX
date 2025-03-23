#include "../Library/NEUQ_lib/NEUQ_lib_include.h"

void User_Main(void){
    // NEUQ_Uart_init(UART_0,UART_BAUD_115200);
    NEUQ_Debug_init();

    while(1){
        // NEUQ_Uart_write_string(UART_0,"Welcome TO NEUQ_SmartCar\n");
        printf("Welcome TO NEUQ_SmartCar\n");
    }
}