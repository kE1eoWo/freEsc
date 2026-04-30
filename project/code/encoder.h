#ifndef CODE_encorder_H_
#define CODE_encorder_H_


#define ENCODER_DIR1                     (TC_CH58_ENCODER)                      // 带方向编码器对应使用的编码器接口       
#define ENCODER_DIR_PULSE1               (TC_CH58_ENCODER_CH1_P17_3)            // PULSE 对应的引脚                      
#define ENCODER_DIR_DIR1                 (TC_CH58_ENCODER_CH2_P17_4)            // DIR 对应的引脚                        
                                                                                
#define ENCODER_DIR2                     (TC_CH27_ENCODER)                      // 带方向编码器对应使用的编码器接口   
#define ENCODER_DIR_PULSE2               (TC_CH27_ENCODER_CH1_P19_2)            // PULSE 对应的引脚                  
#define ENCODER_DIR_DIR2                 (TC_CH27_ENCODER_CH2_P19_3)            // DIR 对应的引脚                    
                                                                                
#define ENCODER_DIR3                     (TC_CH07_ENCODER)                      // 带方向编码器对应使用的编码器接口  
#define ENCODER_DIR_PULSE3               (TC_CH07_ENCODER_CH1_P07_6)            // PULSE 对应的引脚                 
#define ENCODER_DIR_DIR3                 (TC_CH07_ENCODER_CH2_P07_7)            // DIR 对应的引脚                   
                                                                                
#define ENCODER_DIR4                     (TC_CH20_ENCODER)                      // 带方向编码器对应使用的编码器接口
#define ENCODER_DIR_PULSE4               (TC_CH20_ENCODER_CH1_P08_1)            // PULSE 对应的引脚
#define ENCODER_DIR_DIR4                 (TC_CH20_ENCODER_CH2_P08_2)            // DIR 对应的引脚

void encoder_init();
void encoder_getcount();
extern int wheel_1v,wheel_2v,wheel_3v,wheel_4v;
extern int16 encoder_data_dir[4];


#endif
