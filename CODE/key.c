#include "key.h"

/* key.c函数相关代码因为相关调试问题暂时放在menu.c文件中*/

/* 按键初始化 */
void KEY_Init(void) {
  NEUQ_GPIO_init(PE7, GPIO_Mode_Input_PullUp, GPIO_Low);
  NEUQ_GPIO_init(PE8, GPIO_Mode_Input_PullUp, GPIO_Low);
  NEUQ_GPIO_init(PE9, GPIO_Mode_Input_PullUp, GPIO_Low);
  NEUQ_GPIO_init(PE10, GPIO_Mode_Input_PullUp, GPIO_Low);
}

