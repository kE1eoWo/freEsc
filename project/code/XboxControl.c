#include "zf_common_headfile.h"

// =========================
// 配置定义
// =========================
#define XBOX_FRAME_HEAD0     0xAA
#define XBOX_FRAME_HEAD1     0x55
#define XBOX_PAYLOAD_LENGTH  10  // en(1) + sp(1) + vx(2) + vy(2) + vw(2) + btn(2)


// =========================
// 全局变量
// =========================
static Xbox_Ctrl_t xbox_ctrl;
static Xbox_parser_t xbox_parser;
static uint8 xbox_new_flag = 0;

// =========================
// 工具函数
// =========================
static int16 read_i16(const uint8 *p) {
    return (int16)((uint16)p[0] | ((uint16)p[1] << 8));
}

static uint8 calculate_checksum(uint8 *data, uint8 len) {
    uint8 sum = 0;
    for(uint8 i = 0; i < len; i++) {
        sum += data[i];
    }
    return sum;
}

// =========================
// 解析函数
// =========================
static void xbox_parse_byte(uint8 byte) {
    switch (xbox_parser.state) {
        case 0:  // 等待帧头0
            if(byte == XBOX_FRAME_HEAD0) {
                xbox_parser.state = 1;
            }
            break;
            
        case 1:  // 等待帧头1
            if(byte == XBOX_FRAME_HEAD1) {
                xbox_parser.state = 2;
                xbox_parser.idx = 0;
            } else {
                xbox_parser.state = 0;
            }
            break;
            
        case 2:  // 接收payload
            if(xbox_parser.idx < XBOX_PAYLOAD_LENGTH) 
            {
                xbox_parser.payload[xbox_parser.idx++] = byte;
            }
            if(xbox_parser.idx >= XBOX_PAYLOAD_LENGTH) 
            {
                xbox_parser.state = 3;
            }
            break;
            
        case 3:  // 接收校验和
        {
            xbox_parser.checksum = byte;
            
            // 计算校验和
            uint8 calc_checksum = calculate_checksum(xbox_parser.payload, XBOX_PAYLOAD_LENGTH);
            
            // 校验通过
            if(calc_checksum == xbox_parser.checksum) {
                // 解析数据
                xbox_ctrl.en = xbox_parser.payload[0];
                xbox_ctrl.speed = xbox_parser.payload[1];
                xbox_ctrl.vx = read_i16(&xbox_parser.payload[2]);
                xbox_ctrl.vy = read_i16(&xbox_parser.payload[4]);
                xbox_ctrl.vw = read_i16(&xbox_parser.payload[6]);
                xbox_ctrl.buttons = (uint16)((uint16)xbox_parser.payload[8] | ((uint16)xbox_parser.payload[9] << 8));
                
                xbox_new_flag = 1;
            }
            
            // 重置状态机
            xbox_parser.state = 0;
            xbox_parser.idx = 0;
            break;
        }
            
        default:
            xbox_parser.state = 0;
            xbox_parser.idx = 0;
            break;
    }
}

//vofa+ 调试函数
void send_euler(int32_t a, int32_t b, int32_t c, int32_t d, int32_t e, int32_t f, int32_t g, int32_t h, int32_t i)
{
    char msg[64];
    int len = snprintf(msg, sizeof(msg),
                       "%d, %d, %d, %d, %d, %d, %d, %d, %d\n", a, b, c, d, e, f, g, h, i);
    if (len > 0 && len < (int)sizeof(msg)) 
    {
        wireless_uart_send_buffer((uint8 *)msg, (uint32)len);
    }
}



// =========================
// 公共接口函数
// =========================
void xbox_control_init(void) {
    memset(&xbox_ctrl, 0, sizeof(xbox_ctrl));
    memset(&xbox_parser, 0, sizeof(xbox_parser));
    xbox_parser.state = 0;
    xbox_new_flag = 0;
}

void xbox_control_poll(void) {
    uint8 buf[32];
    uint32 n = wireless_uart_read_buffer(buf, sizeof(buf));
    for(uint32 i = 0; i < n; i++) {
        xbox_parse_byte(buf[i]);
    }
//    tft180_show_int(0,0, n,6);
}

uint8 xbox_control_get(Xbox_Ctrl_t *out) {
    if(out == NULL) {
        return 0;
    }
    
    if(xbox_new_flag) {
        memcpy(out, &xbox_ctrl, sizeof(Xbox_Ctrl_t));
        xbox_new_flag = 0;
        return 1;
    }
    
    return 0;
}

void x_box_control()
{
    // 1. 必须调用 poll 函数接收数据
    xbox_control_poll();
    
    // 2. 获取控制数据
    Xbox_Ctrl_t ctrl;
    
    if(xbox_control_get(&ctrl))
    {

        if(ctrl.en)
        {
            // 遥控模式开启
            wheel_speedcon(0.2*ctrl.vx, 0.2*ctrl.vy, 0.05*ctrl.vw);
            
            // 串口输出控制信息（可选）
//                static uint32_t last_print = 0;
//                if(timer_get(TC_TIME2_CH0) - last_print > 200) {  // 每200ms打印一次
//
//                    last_print = timer_get(TC_TIME2_CH0);
//                }
//            }
//            else
//            {
//                // 遥控模式关闭，停止小车
//                wheel_control(0, 0, 0);
//                motor_set(0, 0, 0, 0);
//            }
        }
    
    // 5. 控制循环频率（重要！）

    }
}