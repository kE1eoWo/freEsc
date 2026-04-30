//#include "Bluetooth.h"
//#include "zf_device_wireless_uart.h"
//
//#define XBOX_RX_CHUNK   (32)
//
//Xbox_Ctrl_t xbox_ctrl;
//Xbox_parser_t xbox_parser;
//static uint8 xbox_new_flag = 0;
//
//static uint16 crc16_ccitt(const uint8 *data, uint32 len){
//    uint16 crc = 0xFFFF;
//    for (uint32 i = 0; i < len; i++){
//        crc ^= (uint16)((uint16)data[i] << 8);
//        for (uint8 b = 0; b < 8; b++){
//            if (crc & 0x8000) {
//                crc = (uint16)((crc << 1) ^ 0x1021);
//            }
//            else {
//                crc = (uint16)(crc << 1);
//            }
//        }
//    }
//    return crc;
//}
//
//static int16 read_i16(const uint8 *p){
//    return (int16)((uint16)p[0] | ((uint16)p[1] << 8));
//}
//
//static void xbox_parse_byte(uint8 byte){
//    switch (xbox_parser.state){
//        case 0:
//            xbox_parser.state = (byte == XBOX_FRAME_HEAD0) ? 1 : 0;
//            break;
//        case 1:
//            xbox_parser.state = (byte == XBOX_FRAME_HEAD1) ? 2 : 0;
//            break;
//        case 2:
//            xbox_parser.type = byte;
//            xbox_parser.state = 3;
//            break;
//        case 3:
//            xbox_parser.len = byte;
//            if (xbox_parser.len != XBOX_PAYLOAD_LENGTH){
//                xbox_parser.state = 0;
//            }
//            else{
//                xbox_parser.idx = 0;
//                xbox_parser.state = 4;
//            }
//            break;
//        case 4:
//            xbox_parser.payload[xbox_parser.idx++] = byte;
//            if (xbox_parser.idx >= xbox_parser.len){
//                xbox_parser.state = 5;
//            }
//            break;
//        case 5:
//            xbox_parser.crc_lo = byte;
//            xbox_parser.state = 6;
//            break;
//        case 6:{
//            uint16 recv_crc = (uint16)(xbox_parser.crc_lo | ((uint16)byte << 8));
//            uint8 crc_buf[2 + XBOX_PAYLOAD_LENGTH];
//            crc_buf[0] = xbox_parser.type;
//            crc_buf[1] = xbox_parser.len;
//            memcpy(&crc_buf[2], xbox_parser.payload, XBOX_PAYLOAD_LENGTH);
//            if (recv_crc == crc16_ccitt(crc_buf, sizeof(crc_buf)) && xbox_parser.type == XBOX_MSG_TYPE_CONTROL){
//                xbox_ctrl.en = xbox_parser.payload[0];
//                xbox_ctrl.speed = xbox_parser.payload[1];
//                xbox_ctrl.vx = read_i16(&xbox_parser.payload[2]);
//                xbox_ctrl.vy = read_i16(&xbox_parser.payload[4]);
//                xbox_ctrl.vw = read_i16(&xbox_parser.payload[6]);
//                xbox_ctrl.buttons = (uint16)((uint16)xbox_parser.payload[8] | ((uint16)xbox_parser.payload[9] << 8));
//                xbox_new_flag = 1;
//            }
//            xbox_parser.state = 0;
//            break;
//        }
//        default:
//            xbox_parser.state = 0;
//            break;
//    }
//}
//
//void xbox_control_init(void){
//    memset(&xbox_ctrl, 0, sizeof(xbox_ctrl));
//    memset(&xbox_parser, 0, sizeof(xbox_parser));
//    xbox_parser.state = 0;
//    xbox_new_flag = 0;
//}
//
//void xbox_control_poll(void){
//    uint8 buf[XBOX_RX_CHUNK];
//    uint32 n = wireless_uart_read_buffer(buf, sizeof(buf));
//    for (uint32 i = 0; i < n; i++){
//        xbox_parse_byte(buf[i]);
//    }
//}
//
//uint8 xbox_control_get(Xbox_Ctrl_t *out){
//    if (out == NULL){
//        return 0;
//    }
//
//    if (xbox_new_flag){
//        *out = xbox_ctrl;
//        xbox_new_flag = 0;
//        return 1;
//    }
//    return 0;
//}
//
//void xbox_data_deal(Xbox_Ctrl_t *ctrl, Param_t *param){
//    if(xbox_control_get(ctrl)){
//        if(ctrl->en){
//            param->vx = ctrl->vx * ctrl->speed;
//            param->vy = ctrl->vy * ctrl->speed;
//            param->w = ctrl->vw * ctrl->speed / 4;
//        }else{
//            param->vx = 0;
//            param->vy = 0;
//            param->w = 0;
//        }
//    }
//}
