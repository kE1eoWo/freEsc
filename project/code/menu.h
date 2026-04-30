/*
 * menu.h
 *
 *  Created on: 2026年1月27日
 *      Author: 30382
 */

#ifndef CODE_MENU_H_
#define CODE_MENU_H_


#include "zf_common_headfile.h"

// 数据类型定义（基于16位嵌入式系统）
//typedef unsigned short uint16;  // 无符号16位整数类型
//typedef unsigned char uint8;    // 无符号8位整数类型

// GPIO引脚定义 (P20端口的按钮引脚)
#define BTN_SELECT    P20_0      // 按钮1：选择/确认
#define BTN_INCREASE  P20_1      // 按钮4：增大参数/模式
#define BTN_DECREASE  P20_3      // 按钮3：减小参数/模式
#define BTN_BACK      P20_2      // 按钮2：返回上级菜单
#define SWITCH1_PIN   P23_0             

typedef enum {
    PAGE_READY = 0,      // 准备页面
    PAGE_STATES = 1,     // 状态显示页面
    PAGE_PARAMS = 2,     // 参数设置页面
    PAGE_MODE = 3,       // 模式选择页面
    MAX_PAGES            // 页面总数
} MenuPage;

// 参数类型枚举
typedef enum {
    PARAM_KPA = 0,       // PID参数：比例系数A
    PARAM_KPB = 1,       // PID参数：比例系数B
    PARAM_KI = 2,        // PID参数：积分系数
    PARAM_KD = 3,        // PID参数：微分系数
    PARAM_SPEED_LOW = 4, // 低速目标速度
    PARAM_SPEED_HIGH = 5,// 高速目标速度
    PARAM_SPEED_RING = 6,// 环形赛道目标速度
    MAX_PARAMS           // 参数总数
} ParamType;
extern int32_t param_values[MAX_PARAMS];

// 函数声明
void menu_init(void);
void menu_update(void);

// 以下接口在本文件内实现（如需在其他模块调用，可在此处保留声明）
uint8 wait_button_release(gpio_pin_enum  button);
void special_function(void);
void model_send_pram(void);



#endif /* CODE_MENU_H_ */
