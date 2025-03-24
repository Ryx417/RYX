#ifndef _NEUQ_UART_H_
#define _NEUQ_UART_H_

typedef enum{
    UART_0,         /*TX:PA9 RX:PA10*/
    UART_1,         /*TX:PA2 RX:PA3*/
    UART_2,         /*TX:PB10 RX:PB11*/
    UART_3,         /*TX:PC10 RX:PC11*/
}UART_DEV_ENUM;



typedef enum{
    UART_BAUD_9600,
    UART_BAUD_115200,
    UART_BAUD_230400,
    UART_BAUD_460800,
    UART_BAUD_1000000,
    UART_BAUD_2000000,
}UART_BAUD_ENUM;

void NEUQ_Uart_init(UART_DEV_ENUM DEV_select,UART_BAUD_ENUM BAUD_select);
void NEUQ_Uart_write_byte(UART_DEV_ENUM DEV_select,uint8_t byte);
void NEUQ_Uart_write_string(UART_DEV_ENUM DEV_select,uint8_t *str);
void NEUQ_Uart_write_data(UART_DEV_ENUM DEV_select,uint8_t *pdata,uint32_t len);

#endif 