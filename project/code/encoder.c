#include "zf_common_headfile.h"

int wheel_1v,wheel_2v,wheel_3v,wheel_4v;

int16 encoder_data_dir[4] = {0};

void encoder_init()
{
  encoder_dir_init(ENCODER_DIR1, ENCODER_DIR_PULSE1, ENCODER_DIR_DIR1);       // 初始化编码器模块与引脚 带方向增量编码器模式
  encoder_dir_init(ENCODER_DIR2, ENCODER_DIR_PULSE2, ENCODER_DIR_DIR2);       // 初始化编码器模块与引脚 带方向增量编码器模式
  encoder_dir_init(ENCODER_DIR3, ENCODER_DIR_PULSE3, ENCODER_DIR_DIR3);       // 初始化编码器模块与引脚 带方向增量编码器模式
  encoder_dir_init(ENCODER_DIR4, ENCODER_DIR_PULSE4, ENCODER_DIR_DIR4);       // 初始化编码器模块与引脚 带方向增量编码器模式
}

void encoder_getcount()
{
   wheel_2v =  encoder_get_count(ENCODER_DIR2);  //rf 2 
   wheel_3v =  encoder_get_count(ENCODER_DIR1);  //rb 3 
   wheel_1v =  encoder_get_count(ENCODER_DIR3);  //lf 1
   wheel_4v =  encoder_get_count(ENCODER_DIR4);  //lb 4
   encoder_clear_count(ENCODER_DIR2);
   encoder_clear_count(ENCODER_DIR1);
   encoder_clear_count(ENCODER_DIR3);
   encoder_clear_count(ENCODER_DIR4);
   
   encoder_data_dir[0] = -wheel_1v;   
   encoder_data_dir[1] = wheel_2v;
   encoder_data_dir[2] = wheel_3v;
   encoder_data_dir[3] = -wheel_4v;   

}