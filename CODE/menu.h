#ifndef __MENU_H
#define __MENU_H

#include "stm32f4xx_hal.h"
#include "../Library/NEUQ_lib/NEUQ_lib_include.h"
#include"key.h"
/* 菜单项结构 */
typedef struct MenuItem {
  const char* name;           // 菜单显示名称
  uint8_t is_value;           // 是否为数值项
  float* value_ptr;           // 指向数值的指针
  float min_val;              // 最小值
  float max_val;              // 最大值
  float step;                 // 步进值
  struct MenuItem* parent;    // 父菜单指针
  struct MenuItem* child;     // 子菜单指针
  struct MenuItem* next;      // 同级菜单指针
  uint8_t (*action)(void);    // 菜单动作函数
  struct MenuItem *level_first; // 指向当前层级的第一个菜单项
} MenuItem;

typedef enum {
    KEY_NONE = 0,
    KEY_UP,
    KEY_DOWN,
    KEY_ENTER,
    KEY_BACK
} KeyState;

/* 按键结构体 */
typedef struct {
    GPIO_TypeDef* port;
    uint16_t pin;
    KeyState state;
    KeyState prev_state;
    uint32_t press_time;
    uint32_t last_change_time;
} Key;

/* 菜单系统状态 */
typedef struct {
  MenuItem* current;          // 当前菜单项
  uint8_t cursor_pos;         // 光标位置
  uint8_t edit_mode;          // 编辑模式
  uint32_t blink_timer;       // 闪烁计时器
  uint8_t blink_state;        // 闪烁状态
} MenuSystem;

/* 系统状态 */
typedef enum {
  SYSTEM_IDLE,
  SYSTEM_RUNNING
} SystemState;


/* 函数声明 */
void Menu_Init(void);
void Menu_Process(void);
void Menu_Draw(void);
void Menu_ProcessKey(KeyState key);
void Menu_InitRelations(void);

#define KEY_NUM  4

KeyState KEY_Scan(void);
/* 外部变量 */
extern SystemState system_state;
extern MenuSystem menu_system;
extern float output;


#endif