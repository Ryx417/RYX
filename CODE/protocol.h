#ifndef PROTOCOL_H
#define PROTOCOL_H

#include <stdint.h>
#include "NEUQ_lib_include.h"

// 协议定义
#define START_BYTE 0xAA
#define END_BYTE 0x55
#define CMD_YAW_DATA 0x01
#define PACKET_SIZE 9

#pragma pack(push, 1) //编译器指令，用于控制结构体的内存对齐方式
typedef struct {
    uint8_t start; //起始标志
    uint8_t length; //数据字段长度,指示数据包中「有效数据部分」的字节长度
    uint8_t command; //命令字
    uint8_t checksum; //校验和（检测数据传输错误）
    float yaw_angle; //偏航角
    uint8_t end; //结束标志
} uart_packet_t;
#pragma pack(pop)

// 函数声明
uint8_t calculate_checksum(const uart_packet_t* packet);// 计算校验和
int validate_packet(const uart_packet_t* packet);// 验证数据包
int parse_uart_data(uint8_t* buffer, uint16_t size, float* yaw_angle);// 解析UART数据


#endif