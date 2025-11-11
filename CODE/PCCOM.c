// 上位机代码 - 发送数据包
#include "protocol.h"
#include "NEUQ_lib_include.h"
#include <string.h>

// 创建并发送偏航角数据包
// void send_yaw_data(float yaw_angle, UART_HandleTypeDef *huart) {
//     uart_packet_t packet;
    
//     // 填充数据包字段
//     packet.start = START_BYTE;
//     packet.length = 4;          // float类型长度为4字节
//     packet.command = CMD_YAW_DATA;
//     packet.yaw_angle = yaw_angle;
//     packet.checksum = calculate_checksum(&packet);
//     packet.end = END_BYTE;
    
//     // 通过UART发送数据包
//     NEUQ_Uart_write_data(UART_0, (uint8_t*)&packet, PACKET_SIZE);
// }

// void send_yaw_data(float yaw_angle, UART_HandleTypeDef *huart) {
//     char tx_buffer[32];
//     // 格式化为 "yaw:30.50" 或直接 "30.50\n"（CSV格式，换行结尾）
//     int len = sprintf(tx_buffer, "%.2f\n", yaw_angle);  // 保留2位小数，换行符结束
//     // 发送文本数据（注意：huart参数需传入串口句柄指针，如 &huart0）
//     NEUQ_Uart_write_data(UART_0, (uint8_t*)tx_buffer, PACKET_SIZE);  // 根据你的库函数调整
// }



// 定时发送任务
void task_send_yaw_data(void) {
//    float current_yaw = get_current_yaw_angle();  // 获取当前偏航角
    // 每隔100ms发送一次数据
    // send_yaw_data(current_yaw);
    NEUQ_Delay_ms(100);
}

// send_data(float data_yaw){

//     // 封装数据包
//     uart_packet_t packet;
//     packet.start = START_BYTE;
//     packet.length = 4;
//     packet.command = CMD_YAW_DATA;
//     packet.yaw_angle = yaw;
//     packet.checksum = calculate_checksum(&packet);
//     packet.end = END_BYTE;

//     NEUQ_Uart_write_data(UART_0,(uint8_t*)&packet,PACKET_SIZE)
// }
// // 上位机主循环
// while (1) {
//     // 读取传感器数据
//     // float yaw = read_yaw_sensor();
//     // 等待下次发送
//     delay(100);
// }