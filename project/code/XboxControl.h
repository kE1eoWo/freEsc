#ifndef __XBOX_CONTROL_H
#define __XBOX_CONTROL_H

#include "zf_common_headfile.h"

// 数据结构
typedef struct {
    uint8 en;          // 使能标志
    uint8 speed;       // 速度百分比 (0-100)
    int16 vx;          // X轴速度
    int16 vy;          // Y轴速度
    int16 vw;          // 旋转速度
    uint16 buttons;    // 按钮状态
} Xbox_Ctrl_t;

// 解析器结构
typedef struct {
    uint8 state;
    uint8 payload[10];
    uint8 idx;
    uint8 checksum;
} Xbox_parser_t;
typedef struct
{
    int16 vx;
    int16 vy;
    int16 w;
} Param_t;

void send_euler(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h, int32_t i);
void xbox_control_init(void);
void xbox_control_poll(void);
uint8 xbox_control_get(Xbox_Ctrl_t *out);
void xbox_data_deal(Xbox_Ctrl_t *ctrl, Param_t *param);
void x_box_control();
#endif