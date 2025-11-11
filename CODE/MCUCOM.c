#include "../Library/NEUQ_lib/NEUQ_lib_include.h"

uint8_t  uart_buffer[256] = {0};      // 接收缓冲区,预先定义的接收缓冲区
uint16_t buffer_index = 0;     // 缓冲区索引,缓冲区当前写入位置的索引
float current_yaw = 0.0f;      // 当前偏航角值

// 数据处理任务
void process_uart_data(void) {
    // printf("buffer_index: %d\n", buffer_index); // 打印缓冲区索引
       for (int i = 0; i < buffer_index; i++) {
        //    printf("%02X\n ", uart_buffer[i]); // 打印缓冲区数据（16进制）
       }
    //    printf("\n");
    if (buffer_index >= PACKET_SIZE) {
        float yaw_angle;
        
        // 尝试解析数据包
        int processed = parse_uart_data(uart_buffer, buffer_index, &yaw_angle);
        if (processed > 0) {
            // 成功解析到有效数据包
            current_yaw = yaw_angle;
            // 移除已处理的数据
            memmove(uart_buffer, uart_buffer + processed, buffer_index - processed);
            buffer_index -= processed;
        } else {
            // 没有找到有效数据包，清空缓冲区
            buffer_index = 0;
        }
    }
}
//下位机主循环
// while (1) {
//     // 检查并处理接收到的数据
//     if (has_uart_data()) {
//         uint8_t byte = uart_receive_byte();
// //         // 将字节存入缓冲区
//         add_to_buffer(byte);
        
//         // 尝试解析数据包
//         float yaw;
//         if (try_parse_packet(&yaw)) {
//             // 更新显示或进行其他处理
//             update_display(yaw);
//             control_system(yaw);
//         }
//     }
// }