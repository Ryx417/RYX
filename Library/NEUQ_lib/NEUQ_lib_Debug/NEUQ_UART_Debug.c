#include "NEUQ_lib_include.h"
#include "stdio.h"

void NEUQ_Debug_init(void){
    NEUQ_Uart_init(UART_0,UART_BAUD_2000000);
}

int fputc(int ch, FILE *f) {
    NEUQ_Uart_write_byte(UART_0,(uint8_t)ch);
    return ch;
}

struct __FILE 
{ 
	int handle; 
}; 

FILE __stdout;       
//定义_sys_exit()以避免使用半主机模式    
void _sys_exit(int x) 
{ 
	x = x; 
} 

