//#ifndef _Bluetooth_H_
//#define _Bluetooth_H_
//
//#include "zf_common_headfile.h"
//
//#define XBOX_FRAME_HEAD0        (0xAA)
//#define XBOX_FRAME_HEAD1        (0x55)
//#define XBOX_MSG_TYPE_CONTROL   (0x01)
//#define XBOX_PAYLOAD_LENGTH     (10)
//
////typedef struct
////{
////    uint8 en;
////    uint8 speed;
////    int16 vx;
////    int16 vy;
////    int16 vw;
////    uint16 buttons;
////} Xbox_Ctrl_t;
////
////typedef struct
////{
////    uint8 state;
////    uint8 type;
////    uint8 len;
////    uint8 idx;
////    uint8 payload[XBOX_PAYLOAD_LENGTH];
////    uint8 crc_lo;
////} Xbox_parser_t;
//
//typedef struct
//{
//    int16 vx;
//    int16 vy;
//    int16 w;
//} Param_t;
//
//extern Xbox_Ctrl_t xbox_ctrl;
//extern Xbox_parser_t xbox_parser;
//
//void xbox_control_init(void);
//void xbox_control_poll(void);
//uint8 xbox_control_get(Xbox_Ctrl_t *out);
//void xbox_data_deal(Xbox_Ctrl_t *ctrl, Param_t *param);
//
//#endif
