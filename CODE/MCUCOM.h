#ifndef _MCUCOM_H_
#define _MCUCOM_H_

extern uint8_t uart_buffer[256];      // 接收缓冲区,预先定义的接收缓冲区数组
extern uint16_t buffer_index;         // 缓冲区索引,缓冲区当前写入位置的索引
extern float current_yaw;            // 当前偏航角值
void process_uart_data(void);

extern uint16_t buffer_index;
#endif