#include "menu.h"
#include"motor.h"
#include <string.h>
#include <stdio.h>

extern MotorController motor;
extern MotorController motor_l;
extern MotorController motor_r;
/* 声明菜单项 */
extern MenuItem main_items[];
extern MenuItem speed_items[];
extern MenuItem pid_items[];
extern MenuItem pid_items_l[];
extern MenuItem pid_items_r[];
extern MenuItem pid_items_place[];
/* 全局变量 */
MenuSystem menu_system;
SystemState system_state = SYSTEM_IDLE;


/* 菜单动作函数 */
uint8_t StartAction(void) {
  system_state = SYSTEM_RUNNING;
  return 0; // 返回0表示不改变菜单状态
}

uint8_t BackAction(void) {
  if (menu_system.current->parent) {
    menu_system.current = menu_system.current->parent->level_first;
    menu_system.cursor_pos = 0;
    menu_system.edit_mode = 0;
    return 1; // 返回1表示需要重绘
  }
  return 0;
}

/* 菜单项定义 */
MenuItem item_speed = {
  "Set Speed", 1, &motor_l.target_speed, 0, 100, 1, NULL, NULL, NULL, NULL,NULL
};

MenuItem item_p = {
  "Set P_l", 1, &l_speed_pid.l_speed_kp, 0, 10.0, 0.01, NULL, NULL, NULL, NULL,NULL
};

MenuItem item_i = {
  "Set I_l", 1, &l_speed_pid.l_speed_ki, 0, 1.0, 0.01, NULL, NULL, NULL, NULL,NULL
};

MenuItem item_d = {
  "Set D_l", 1, &l_speed_pid.l_speed_kd, 0, 1.0, 0.01, NULL, NULL, NULL, NULL,NULL
};

MenuItem item_start = {
  "Start", 0, NULL, 0, 0, 0, NULL, NULL, NULL, (uint8_t (*)(void))StartAction, NULL
};

MenuItem item_back = {
  "Back", 0, NULL, 0, 0, 0, NULL, NULL, NULL, (uint8_t (*)(void))BackAction, NULL
};

/* PID菜单项 */
MenuItem pid_items_l[] = {
  { "P Gain",    1, &l_speed_pid.l_speed_kp, 0, 100.0, 0.01, NULL, NULL, NULL, NULL ,NULL},
  { "I Gain",    1, &l_speed_pid.l_speed_ki, 0, 100.0, 0.1, NULL, NULL, NULL, NULL ,NULL},
  { "D Gain",    1, &l_speed_pid.l_speed_kd, 0, 100.0, 0.1, NULL, NULL, NULL, NULL ,NULL},
  {"output",     1, &output_l,0,100.0,1,NULL,NULL,NULL,NULL,NULL},
  { "Back",      0, NULL, 0, 0, 0, NULL, NULL, NULL, (uint8_t (*)(void))BackAction, NULL }
};

MenuItem pid_items_r[] = {
  { "P Gain",    1, &r_speed_pid.r_speed_kp, 0, 100.0, 0.01, NULL, NULL, NULL, NULL ,NULL},
  { "I Gain",    1, &r_speed_pid.r_speed_ki, 0, 100.0, 0.1, NULL, NULL, NULL, NULL ,NULL},
  { "D Gain",    1, &r_speed_pid.r_speed_kd, 0, 100.0, 0.1, NULL, NULL, NULL, NULL ,NULL},
  {"output",     1, &output_r,0,100.0,1,NULL,NULL,NULL,NULL,NULL},
  { "Back",      0, NULL, 0, 0, 0, NULL, NULL, NULL, (uint8_t (*)(void))BackAction, NULL }
};


MenuItem pid_items_place[] = {
  { "P Gain",    1, &place_pid.place_kp, 0, 100.0, 0.01, NULL, NULL, NULL, NULL, NULL},
  { "I Gain",    1, &place_pid.place_ki, 0, 100.0, 0.1, NULL, NULL, NULL, NULL, NULL},
  { "D Gain",    1, &place_pid.place_kd, 0, 100.0, 0.01, NULL, NULL, NULL, NULL, NULL},
  {"output",     1, &place_pid.place_out,0,100.0,1,NULL,NULL,NULL,NULL, NULL},
  { "Back",      0, NULL, 0, 0, 0, NULL, NULL, NULL, (uint8_t (*)(void))BackAction, NULL }
};

/* 速度设置菜单项 */
MenuItem speed_items[] = {
  { "Target Speed", 1, &motor_l.target_speed, -100, 100, 1, NULL, NULL, NULL, NULL, NULL },
  { "Back", 0, NULL, 0, 0, 0, NULL, NULL, NULL, (uint8_t (*)(void))BackAction, NULL }
};

/* 主菜单项 */
MenuItem main_items[] = {
  { "Set Speed",  0, NULL, 0, 0, 0, NULL, speed_items, NULL, NULL, NULL },
  { "PID Params (L)", 0, NULL, 0, 0, 0, NULL, pid_items_l,   NULL, NULL, NULL },
  { "PID Params (R)", 0, NULL, 0, 0, 0, NULL, pid_items_r,   NULL, NULL, NULL},
  { "PID Params (Place)", 0, NULL, 0, 0, 0, NULL, pid_items_place,   NULL, NULL, NULL },
  { "Start",      0, NULL, 0, 0, 0, NULL, NULL,        NULL, (uint8_t (*)(void))StartAction, NULL }
};
   // 设置主菜单关系
/* 初始化菜单关系 */
void Menu_InitRelations(void) {
  // 设置主菜单关系
  for (int i = 0; i < sizeof(main_items)/sizeof(MenuItem); i++) {   //计算菜单个数
    main_items[i].parent = NULL;
    main_items[i].level_first = &main_items[0];
    if (i < sizeof(main_items)/sizeof(MenuItem) - 1) {
      main_items[i].next = &main_items[i+1];
    } else {
      main_items[i].next = NULL;
    }
  }
  
  // 设置PID速度菜单关系
  for (int i = 0; i < sizeof(pid_items_l)/sizeof(MenuItem); i++) {
    pid_items_l[i].parent = &main_items[1];
    pid_items_l[i].level_first = &pid_items_l[0]; 
    if (i < sizeof(pid_items_l)/sizeof(MenuItem) - 1) {
      pid_items_l[i].next = &pid_items_l[i+1];
    } else {
      pid_items_l[i].next = NULL;
    }
  }

    for (int i = 0; i < sizeof(pid_items_r)/sizeof(MenuItem); i++) {
    pid_items_r[i].parent = &main_items[2];
    pid_items_r[i].level_first = &pid_items_r[0]; 
    if (i < sizeof(pid_items_r)/sizeof(MenuItem) - 1) {
      pid_items_r[i].next = &pid_items_r[i+1];
    } else {
      pid_items_r[i].next = NULL;
    }
  }
  
  // 设置PID位置菜单关系
  for (int i = 0; i < sizeof(pid_items_place)/sizeof(MenuItem); i++) {
    pid_items_place[i].parent = &main_items[3];
    pid_items_place[i].level_first = &pid_items_place[0];
    if (i < sizeof(pid_items_place)/sizeof(MenuItem) - 1) {
      pid_items_place[i].next = &pid_items_place[i+1];
    } else {
      pid_items_place[i].next = NULL;
    }
  }

  // 设置速度菜单关系
  for (int i = 0; i < sizeof(speed_items)/sizeof(MenuItem); i++) {
    speed_items[i].parent = &main_items[0];
    speed_items[i].level_first = &speed_items[0];
    if (i < sizeof(speed_items)/sizeof(MenuItem) - 1) {
      speed_items[i].next = &speed_items[i+1];
    } else {
      speed_items[i].next = NULL;
    }
  }
}

/* 菜单初始化 */
void Menu_Init(void) {
  Menu_InitRelations();
  menu_system.current = main_items;
  menu_system.cursor_pos = 0;
  menu_system.edit_mode = 0;
  menu_system.blink_timer = 0;
  menu_system.blink_state = 0;
  
  NEUQ_LCD200_Clear();
  Menu_Draw();
}

/* 绘制菜单 */
void Menu_Draw(void) {
  NEUQ_LCD200_Clear();
  
  // 绘制标题
  if (menu_system.current->parent) {
    NEUQ_LCD200_DisplayString(0, 0, (char*)menu_system.current->parent->name);
  } else {
    NEUQ_LCD200_DisplayString(0, 0, "Motor Control");
  }
  
  // 绘制菜单项
  MenuItem* item = menu_system.current;
  uint8_t line = 1;
  
  while (item && line < 6) { // 最多显示5项
    char buf[32];
    
    if (item->is_value) {
      sprintf(buf, "%s: %.2f", item->name, *(item->value_ptr));
    } else {
      strcpy(buf, item->name);
    }
    
    if (line-1 == menu_system.cursor_pos) {
      // 高亮显示光标位置（闪烁效果）
      if (!menu_system.edit_mode || menu_system.blink_state) {
        NEUQ_LCD200_DisplayString(10, line * 25, ">");
        NEUQ_LCD200_DisplayString(20, line * 25, buf);
      }
    } else {
      NEUQ_LCD200_DisplayString(20, line * 25, buf);
    }
    /*edit_mode = 0：无论 blink_state 是什么值，条件都为真总是显示选中行的内容（包括">"光标和菜单文本）
      edit_mode = 1）：只有当 blink_state = 1（显示状态）时，条件才为真，显示内容
      当 blink_state = 0（隐藏状态）时，条件为假，不显示内容*/
    line++;
    item = item->next;
  }
}
/*绘制小菜单 */
void Menu_Draw_Small(void) {
  if(menu_system.edit_mode) {
  MenuItem* selected = menu_system.current;
  uint8_t line = 1;
  for (int i = 0; i < menu_system.cursor_pos; i++) {
    if (selected->next) selected = selected->next;
    line++;
  }
  char buf[32];
  if (selected->is_value) {
    sprintf(buf, "%s: %.2f", selected->name, *(selected->value_ptr));
  } else {
    strcpy(buf, selected->name);
  }
  NEUQ_LCD200_ClearRect(10, line * 25, 100, (line - 1) * 25 - 1);
  if (!menu_system.edit_mode || menu_system.blink_state) {
        NEUQ_LCD200_DisplayString(10, line * 25, ">");
        NEUQ_LCD200_DisplayString(20, line * 25, buf);
      }
     else {
      NEUQ_LCD200_DisplayString(20, line * 25, buf);
    }
    line++;
    selected = selected->next;
  }
}

/* 处理按键事件 */
void Menu_ProcessKey( KeyState key) {
  static uint32_t key_press_time = 0;
  static uint8_t key_pressed = 0;
  uint32_t now = HAL_GetTick();
  
// 检查是否有按键按下
  if (key == KEY_NONE) {       // 没有检测到按键
    key_pressed = 0;         // 重置按键按下标志
    return;                  // 直接退出，不执行后续操作
  } else {
    key_pressed = 1;         // 设置按键按下标志
    key_press_time = now;    // 记录按键按下的时间戳
  }
  // 如果是首次检测到按键
  if (key_pressed) {          // 检查按键按下标志是否为0（未被按下）
    key_press_time = now;    // 记录按键按下的时间戳
  }
  // 长按加速处理
  uint8_t accelerated = (now - key_press_time > 500) && ((now - key_press_time) % 50 == 0);
  
  if (menu_system.edit_mode) {
    // 编辑模式处理
    MenuItem* selected = menu_system.current;
    for (int i = 0; i < menu_system.cursor_pos; i++) {
      if (selected->next) selected = selected->next;
    }
    if(selected->is_value) {
    float* value = selected->value_ptr;
    float step = accelerated ? selected->step * 10 : selected->step;

    switch (key) {
    case KEY_UP:
      *value += step;
      if (*value > menu_system.current->max_val)
        *value = menu_system.current->max_val;
      // Menu_Draw_Small();
      Menu_Draw();
      break;

    case KEY_DOWN:
      *value -= step;
      if (*value < menu_system.current->min_val)
        *value = menu_system.current->min_val;
      // Menu_Draw_Small();
      Menu_Draw();
      break;

    case KEY_ENTER:
      menu_system.edit_mode = 0;
      Menu_Draw();
      break;

    case KEY_BACK:
      menu_system.edit_mode = 0;
      menu_system.blink_state = 0;
      Menu_Draw();
      break;}
    }
  } else {
    // 导航模式处理
    switch (key) {
    case KEY_UP:
      if (menu_system.cursor_pos > 0) {
        menu_system.cursor_pos--;
        Menu_Draw();
      }
      break;
      
    case KEY_DOWN: {
      uint8_t count = 0;
      MenuItem* item = menu_system.current;
      while (item) {
        count++;
        item = item->next;
      }
      if (menu_system.cursor_pos < count - 1) {
        menu_system.cursor_pos++;
        Menu_Draw();
      }
      break;
    }
      
    case KEY_ENTER: {
      // 查找当前光标位置的菜单项,下一项
      MenuItem* selected = menu_system.current;
      for (int i = 0; i < menu_system.cursor_pos; i++) {
        if (selected->next) selected = selected->next;
      }
      
      if (selected->child) {
        // 进入子菜单
        menu_system.current = selected->child;
        menu_system.cursor_pos = 0;
        Menu_Draw();
      } else if (selected->is_value) {
        // 进入编辑模式
        menu_system.edit_mode = 1;
        menu_system.blink_state = 1;
        menu_system.blink_timer = HAL_GetTick();
        Menu_Draw();
      } else if (selected->action) {
        // 执行动作
        if (selected->action()) {
          Menu_Draw();
        }
      }
      break;
    }
      
    case KEY_BACK:
      if (menu_system.current->parent) {
        menu_system.current = menu_system.current->parent;
        menu_system.cursor_pos = 0;
        Menu_Draw();
      }
      break;
    }
  }
}

/* 菜单处理主函数 */
void Menu_Process(void) {
  // 获取按键状态
   KeyState key = KEY_Scan();
  
  // 处理按键
  if (key != KEY_NONE) {
    Menu_ProcessKey(key);
  }
  
  // 修改闪烁处理部分 -
if (menu_system.edit_mode) {
  uint32_t now = HAL_GetTick();
  if (now - menu_system.blink_timer >= 300) {
    menu_system.blink_timer = now;
    menu_system.blink_state = !menu_system.blink_state;
    Menu_Draw();
  }
}
}

/*以下为根据需要将key.c文件移植到此处，已做多文件处理，不是屎山!!!!!!! */

/* 按键硬件定义 - 根据实际连接修改 */
 Key keys[KEY_NUM] = {
    {GPIOE, GPIO_PIN_10, KEY_NONE, KEY_NONE, 0, 0}, // KEY_UP
    {GPIOE, GPIO_PIN_8, KEY_NONE, KEY_NONE, 0, 0}, // KEY_DOWN
    {GPIOE, GPIO_PIN_7, KEY_NONE, KEY_NONE, 0, 0}, // KEY_ENTER
    {GPIOE, GPIO_PIN_9, KEY_NONE, KEY_NONE, 0, 0}  // KEY_BACK
};

/* 扫描按键状态 */
KeyState KEY_Scan(void) {
  uint32_t now = HAL_GetTick();
  
  for (int i = 0; i < KEY_NUM; i++) {
    keys[i].prev_state = keys[i].state;//保存旧状态（用于状态变化判断）
    
    // 读取GPIO状态
    uint8_t pin_state = HAL_GPIO_ReadPin(keys[i].port, keys[i].pin);
    
    // 按键按下（低电平有效）
    if (pin_state == GPIO_PIN_RESET) {
      // 首次按下
      if(keys[i].prev_state == KEY_NONE){
        if (now - keys[i].last_change_time > 20) { // 20ms消抖
          keys[i].state = (KeyState)(i + 1);
          keys[i].press_time = now;
          keys[i].last_change_time = now;
          return keys[i].state;
        }
      }// 长按检测
      else if (now - keys[i].press_time > 500 && 
               now - keys[i].last_change_time > 50) { // 500ms后视为长按
        keys[i].last_change_time = now;
        return keys[i].state;
      }
    } 
    // 按键释放
    else {
      if (keys[i].prev_state != KEY_NONE) {
        if (now - keys[i].last_change_time > 20) { // 20ms消抖
          keys[i].state = KEY_NONE;
          keys[i].last_change_time = now;
        }
      }
    }
  }
  return KEY_NONE;
}