// #include <stdint.h>
// #include <buffer.h>

// // 全局缓冲区实例
// ring_buffer_t rx_buffer = {0};

// // 初始化缓冲区
// void buffer_init(ring_buffer_t *buf) {
//     buf->head = 0;
//     buf->tail = 0;
//     buf->is_full = false;
// }

// // 检查缓冲区是否为空
// bool buffer_is_empty(const ring_buffer_t *buf) {
//     return (!buf->is_full && (buf->head == buf->tail));
// }

// // 检查缓冲区是否已满
// bool buffer_is_full(const ring_buffer_t *buf) {
//     return buf->is_full;
// }

// // 向缓冲区写入一个字节
// bool buffer_put(ring_buffer_t *buf, uint8_t data) {
//     if (buffer_is_full(buf)) {
//         return false; // 缓冲区已满，写入失败
//     }
    
//     buf->buffer[buf->head] = data;
//     buf->head = (buf->head + 1) % BUFFER_SIZE;
    
//     // 如果head追上了tail，说明缓冲区已满
//     buf->is_full = (buf->head == buf->tail);
    
//     return true;
// }

// // 从缓冲区读取一个字节
// bool buffer_get(ring_buffer_t *buf, uint8_t *data) {
//     if (buffer_is_empty(buf)) {
//         return false; // 缓冲区为空，读取失败
//     }
    
//     *data = buf->buffer[buf->tail];
//     buf->tail = (buf->tail + 1) % BUFFER_SIZE;
//     buf->is_full = false; // 读取后缓冲区肯定不满
    
//     return true;
// }

// // 获取缓冲区中可用数据量
// uint16_t buffer_available(const ring_buffer_t *buf) {
//     if (buf->is_full) {
//         return BUFFER_SIZE;
//     }
    
//     if (buf->head >= buf->tail) {
//         return buf->head - buf->tail;
//     } else {
//         return BUFFER_SIZE - buf->tail + buf->head;
//     }
// }