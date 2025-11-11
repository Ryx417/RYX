#include "protocol.h"
#include <string.h>
#include <stddef.h>

// 计算校验和
uint8_t calculate_checksum(const uart_packet_t* packet) {
    uint8_t checksum = 0;
    const uint8_t* data = (const uint8_t*)packet;
    
    // 计算除checksum和end之外的所有字节
    for(int i = 0; i < offsetof(uart_packet_t, checksum); i++) {
        checksum += data[i];
    }
    
    // 添加float数据的4个字节,避免内存对齐问题
    const uint8_t* yaw_data = (const uint8_t*)&packet->yaw_angle;
    for (int i = 0; i < 4; i++) {
        checksum += yaw_data[i];
    }
    
    return checksum & 0xFF;
}

// 验证数据包
int validate_packet(const uart_packet_t* packet) {
    if (packet->start != START_BYTE) return 0;
    if (packet->end != END_BYTE) return 0;
    if (packet->length != 4) return 0; // float类型数据长度为4字节
    if (packet->command != CMD_YAW_DATA) return 0;
    if (packet->checksum != calculate_checksum(packet)) return 0;
    return 1;
}

// 解析UART数据
int parse_uart_data(uint8_t* buffer, uint16_t size, float* yaw_angle) {
    if (size < PACKET_SIZE) return 0;
    
    for (int i = 0; i <= size - PACKET_SIZE; i++) {   //循环查找数据包的起始字节
        if (buffer[i] == START_BYTE) {
            uart_packet_t packet;
            memcpy(&packet, &buffer[i], PACKET_SIZE);//将缓冲区中的字节解析为数据包结构
            
            if (validate_packet(&packet)) {
                *yaw_angle = packet.yaw_angle;
                return PACKET_SIZE; // 返回处理的数据长度，成功处理的字节数
            }
        }
    }
    return 0;
}
