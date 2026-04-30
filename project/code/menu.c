/*
 * menu.c - TFT显示屏菜单控制程序
 * 功能：实现嵌入式系统的菜单页面切换、参数显示和设置
 * 作者：yiwen
 * 创建日期：2026.1.3
 * 最后修改：2026.1.3
 */

#include "zf_common_headfile.h"

// #include <stdint.h>

// 参数显示名称
char* param_names[] = {
    "kpa   ",               // PARAM_KPA
    "kpb   ",               // PARAM_KPB
    "ki    ",                // PARAM_KI
    "kd    ",                // PARAM_KD
    "spd_l",               // PARAM_SPEED_LOW
    "spd_h",              // PARAM_SPEED_HIGH
    "spd_r"               // PARAM_SPEED_RING
};

// -------------------------- 状态机菜单（table + func_index） --------------------------
typedef enum
{
    MENU_KEY_NONE = 0,
    MENU_KEY_DEC  = 1,  // BTN_DECREASE     //左向右1
    MENU_KEY_INC  = 2,  // BTN_INCREASE     //左向右3
    MENU_KEY_OK   = 3,  // BTN_SELECT       //左向右2
    MENU_KEY_BACK = 4,  // BTN_BACK
} menu_key_t;

typedef struct
{
    uint8 current;                  // 当前状态
    uint8 last;                     // 上一个（减）
    uint8 next;                     // 下一个（加）
    uint8 enter;                    // 确认（通常保持当前）
    uint8 back;                     // 返回（统一回到 READY）
    void (*current_operation)(menu_key_t key); // 页面处理（含显示+按键动作）
} Menu_table;

 uint8 func_index = PAGE_READY;     // 当前菜单状态（0~3）
 uint8 last_func_index = 0xFF;      // 检测页面变化

 ParamType current_param = PARAM_KPA; // 当前选择的参数
 uint8 model_choose_flag = 1;         // 模式选择标志（1~6）
 int32_t param_values[MAX_PARAMS] = {0}; // 参数值占位（你可改成真实变量映射）

 menu_key_t menu_get_key(void);
 void menu_draw_header(MenuPage page);
 void show_ready(menu_key_t key);
 void show_states(menu_key_t key);
 void show_params(menu_key_t key);
 void show_mode(menu_key_t key);

  Menu_table table[] =
{
    // current, last, next, enter, back, operation
    { PAGE_READY,  PAGE_MODE,   PAGE_STATES, PAGE_READY,  PAGE_READY,  show_ready  },
    { PAGE_STATES, PAGE_READY,  PAGE_PARAMS, PAGE_STATES, PAGE_READY,  show_states },
    { PAGE_PARAMS, PAGE_STATES, PAGE_MODE,   PAGE_PARAMS, PAGE_READY,  show_params },
    { PAGE_MODE,   PAGE_PARAMS, PAGE_READY,  PAGE_MODE,   PAGE_READY,  show_mode   },
};

/**
 * @brief 菜单初始化函数
 * @details 初始化菜单相关变量和显示
 * @return 无
 */
void menu_init(void)
{
    tft180_init();
    // 初始化按键引脚（上拉输入）
    gpio_init(BTN_SELECT,   GPI, 1, GPI_PULL_UP);
    gpio_init(BTN_INCREASE, GPI, 1, GPI_PULL_UP);
    gpio_init(BTN_DECREASE, GPI, 1, GPI_PULL_UP);
    gpio_init(BTN_BACK,     GPI, 1, GPI_PULL_UP);
    gpio_init(SWITCH1_PIN,  GPI, 0, GPI_FLOATING_IN);
    func_index = PAGE_READY;
    last_func_index = 0xFF; // 强制首次刷新
    current_param = PARAM_KPA;
    model_choose_flag = 1;

    // 初始化显示
    tft180_clear();
    table[func_index].current_operation(MENU_KEY_NONE);
    last_func_index = func_index;
}

/**
 * @brief 菜单更新函数
 * @details 检测页面变化和按钮输入，更新菜单显示和状态
 * @return 无
 */
//void menu_update(void)
//{
//    menu_key_t key = menu_get_key();
//
//    // 页面内优先动作：MODE/PARAMS 的 +/- 用于改值，而不是翻页
//    if (func_index == PAGE_MODE) {
//        if (key == MENU_KEY_INC) {
//            model_choose_flag = (model_choose_flag % 6) + 1;
//            key = MENU_KEY_NONE;
//            tft180_clear();
//            table[func_index].current_operation(MENU_KEY_NONE);
//        }
//        else if (key == MENU_KEY_DEC) {
//            model_choose_flag = (model_choose_flag == 1) ? 6 : (model_choose_flag - 1);
//            key = MENU_KEY_NONE;
//            tft180_clear();
//            table[func_index].current_operation(MENU_KEY_NONE);
//        }
//    }
//    else if (func_index == PAGE_PARAMS) {
//        if (key == MENU_KEY_INC) {
//            param_values[current_param] += 1;
//            key = MENU_KEY_NONE;
//            tft180_clear();
//            table[func_index].current_operation(MENU_KEY_NONE);
//        }
//        else if (key == MENU_KEY_DEC) {
//            param_values[current_param] -= 1;
//            key = MENU_KEY_NONE;
//            tft180_clear();
//            table[func_index].current_operation(MENU_KEY_NONE);
//        }
//    }
//
//    // table驱动的页面切换（剩余情况）
//    if (key == MENU_KEY_DEC) {
//        func_index = table[func_index].last;
//    }
//    else if (key == MENU_KEY_INC) {
//        func_index = table[func_index].next;
//    }
//    else if (key == MENU_KEY_BACK) {
//        func_index = table[func_index].back;
//    }
//    else if (key == MENU_KEY_OK) {
//        func_index = table[func_index].enter;
//    }
//
//    // 页面变化时全量重绘；否则仅把“确认键”交给页面做动作/刷新
//    if (last_func_index != func_index) {
//        tft180_clear();
//        table[func_index].current_operation(MENU_KEY_NONE);
//        last_func_index = func_index;
//    }
//    else if (key == MENU_KEY_OK) {
//        // OK键在页面内做事情（切参数/发送模式等），然后刷新本页
//        tft180_clear();
//        table[func_index].current_operation(key);
//    }
//}

void menu_update(void)
{
    menu_key_t key = menu_get_key();

    // 如果没有按键，直接返回
    if(key == MENU_KEY_NONE) {
        return;
    }

    // 记录旧的索引，用于检测页面变化
    uint8_t old_index = func_index;

    // 根据当前页面和按键决定动作
    switch(func_index) {
        case PAGE_READY:
            if(key == MENU_KEY_OK) {
                special_function();
            } else if(key == MENU_KEY_INC) {
                func_index = PAGE_STATES;
            } else if(key == MENU_KEY_DEC) {
                func_index = PAGE_MODE;
            } else if(key == MENU_KEY_BACK) {
                // 已经是首页，back无效果或循环
            }
            break;

        case PAGE_STATES:
            if(key == MENU_KEY_INC) {
                func_index = PAGE_PARAMS;
            } else if(key == MENU_KEY_DEC) {
                func_index = PAGE_READY;
            } else if(key == MENU_KEY_BACK) {
                func_index = PAGE_READY;
            }
            break;

        case PAGE_PARAMS:
            if(key == MENU_KEY_INC&&gpio_get_level(SWITCH1_PIN)==0) {
                // 参数值增加
                param_values[current_param] += 1;
            } else if(key == MENU_KEY_DEC&&gpio_get_level(SWITCH1_PIN)==0) {
                // 参数值减少
                param_values[current_param] -= 1;
            } else if(key == MENU_KEY_OK) {
                // 切换到下一个参数
                current_param = (ParamType)((current_param + 1) % MAX_PARAMS);
            } else if(key == MENU_KEY_INC&&gpio_get_level(SWITCH1_PIN)==1) {
                func_index = PAGE_MODE;
            } else if(key == MENU_KEY_DEC&&gpio_get_level(SWITCH1_PIN)==1) {
                func_index = PAGE_STATES;
            } else if(key == MENU_KEY_BACK) {
                func_index = PAGE_READY;
            }
            break;

        case PAGE_MODE:
            if(key == MENU_KEY_INC&&gpio_get_level(SWITCH1_PIN)==0) {
                model_choose_flag = (model_choose_flag % 6) + 1;
            } else if(key == MENU_KEY_DEC&&gpio_get_level(SWITCH1_PIN)==0) {
                model_choose_flag = (model_choose_flag == 1) ? 6 : (model_choose_flag - 1);
            } else if(key == MENU_KEY_OK) {
                model_send_pram();
            } else if(key == MENU_KEY_INC) {
                func_index = PAGE_READY;
            } else if(key == MENU_KEY_DEC) {
                func_index = PAGE_PARAMS;
            } else if(key == MENU_KEY_BACK) {
                func_index = PAGE_READY;
            }
            break;
    }

    // 如果页面变化，清除屏幕并显示新页面
    if(old_index != func_index) {
        tft180_clear();
        last_func_index = 0xFF;  // 强制刷新
    }

    // 刷新显示（无论是否有变化）
    table[func_index].current_operation(MENU_KEY_NONE);
    last_func_index = func_index;
}

 void menu_draw_header(MenuPage page)
{
    tft180_show_string(0, 0, "pages:");
    tft180_show_uint(48, 0, page, 2);
    tft180_show_string(80, 0, "-/+ ok");
}

 void show_ready(menu_key_t key)
{
    (void)key;
    menu_draw_header(PAGE_READY);
    tft180_show_string(0, 16, "ready!");
    tft180_show_string(0, 32, "ok: special");
    // 仅在OK时触发特殊功能（避免每次刷新都执行）
    if (key == MENU_KEY_OK) {
        special_function();
    }
}

 void show_states(menu_key_t key)
{
    (void)key;
    menu_draw_header(PAGE_STATES);
    tft180_show_string(70, 0, "states");
    tft180_show_string(0, 16, "round_flag");
    tft180_show_string(0, 32, "steer");
    tft180_show_string(0, 48, "speed");
    tft180_show_string(0, 64, "kp_a");
    tft180_show_string(0, 80, "kp_b");
    tft180_show_string(0, 96, "ki");
    tft180_show_string(60, 96, "kd");
//    tft180_show_string(0, 112, "low_speed");
//    tft180_show_string(0, 128, "hig_speed");
//    tft180_show_string(0, 144, "rin_speed");
}

 void show_params(menu_key_t key)
{
    menu_draw_header(PAGE_PARAMS);
    tft180_show_string(0, 16, "now is :");
    tft180_show_string(64, 16, param_names[current_param]);
    tft180_show_string(0, 32, "val:");
    tft180_show_int(40, 32, param_values[current_param], 6);
    tft180_show_string(0, 48, "+/-: change ");
    tft180_show_string(0, 64, "ok: next");

    if (key == MENU_KEY_OK) {
        current_param = (ParamType)((current_param + 1) % MAX_PARAMS);
    }
}

 void show_mode(menu_key_t key)
{
    menu_draw_header(PAGE_MODE);
    tft180_show_string(0, 16, "model:");
    tft180_show_uint(64, 16, model_choose_flag, 2);
    tft180_show_string(0, 32, "ok: send");
    tft180_show_string(0, 48, "+/-:switch model");
    tft180_show_float(0, 80,test_i,2,2);
    tft180_show_float(40,80,test_p,2,2);
    tft180_show_float(80,80,test_d,2,2);
    if (key == MENU_KEY_OK) {
        model_send_pram();
    }
}

 menu_key_t menu_get_key(void)
{
    if (!gpio_get_level(BTN_DECREASE)) {
        wait_button_release(BTN_DECREASE);
        return MENU_KEY_DEC;
    }
    if (!gpio_get_level(BTN_INCREASE)) {
        wait_button_release(BTN_INCREASE);
        return MENU_KEY_INC;
    }
    if (!gpio_get_level(BTN_SELECT)) {
        wait_button_release(BTN_SELECT);
        return MENU_KEY_OK;
    }
    if (!gpio_get_level(BTN_BACK)) {
        wait_button_release(BTN_BACK);
        return MENU_KEY_BACK;
    }
    return MENU_KEY_NONE;
}

/**
 * @brief 等待按钮释放
 * @details 等待指定按钮释放，防止按键抖动
 * @param button 要等待释放的按钮
 * @return 按钮释放状态
 */
uint8 wait_button_release(gpio_pin_enum  button)
{
    while (!gpio_get_level(button));  // 等待按钮释放
    return 1;  // 释放成功
}

/**
 * @brief 特殊功能函数
 * @details 实现准备页面的特殊功能
 * @return 无
 */
void special_function(void)
{
    uint8 x=3;
    tft180_show_int(0,0,x,3);
    // 这里可以添加特殊功能的实现代码
    // 例如：系统初始化、自检等
}

/**
 * @brief 发送模式参数函数
 * @details 发送当前选择的模式参数
 * @return 无
 */
void model_send_pram(void)              //调改速度环参数
{
    // 这里可以添加发送模式参数的实现代码
    // 例如：通过串口发送模式参数给其他模块
  if(model_choose_flag == 1)
  {
    test_i = test_i + 0.05;
    PID_I_Init(&pid_RB1, test_p, test_i, test_d, 1000, 8000);
  }
  if(model_choose_flag == 2)
  {
    test_p += 0.05;
    PID_I_Init(&pid_RB1, test_p, test_i, test_d, 1000, 8000);
  }
  if(model_choose_flag == 3)
  {
    test_d += 0.05;
    PID_I_Init(&pid_RB1, test_p, test_i, test_d, 1000, 8000);
  }
  if(model_choose_flag == 4)
  {
    test_i = test_i - 0.05;
    PID_I_Init(&pid_RB1, test_p, test_i, test_d, 1000, 8000);
  }
  if(model_choose_flag == 5)
  {
    test_p -= 0.05;
    PID_I_Init(&pid_RB1, test_p, test_i, test_d, 1000, 8000);
  }
  if(model_choose_flag == 6)
  {
    test_d -= 0.05;
    PID_I_Init(&pid_RB1, test_p, test_i, test_d, 1000, 8000);
  }
}

/**
 * @brief 菜单主函数
 * @details 菜单程序的入口点，初始化并循环更新菜单
 * @return 无
 */
void menu(void)
{

}


