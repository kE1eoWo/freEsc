/*********************************************************************************************************************
* CYT4BB Opensourec Library 即（ CYT4BB 开源库）是一个基于官方 SDK 接口的第三方开源库
* Copyright (c) 2022 SEEKFREE 逐飞科技
*
* 本文件是 CYT4BB 开源库的一部分
*
* CYT4BB 开源库 是免费软件
* 您可以根据自由软件基金会发布的 GPL（GNU General Public License，即 GNU通用公共许可证）的条款
* 即 GPL 的第3版（即 GPL3.0）或（您选择的）任何后来的版本，重新发布和/或修改它
*
* 本开源库的发布是希望它能发挥作用，但并未对其作任何的保证
* 甚至没有隐含的适销性或适合特定用途的保证
* 更多细节请参见 GPL
*
* 您应该在收到本开源库的同时收到一份 GPL 的副本
* 如果没有，请参阅<https://www.gnu.org/licenses/>
*
* 额外注明：
* 本开源库使用 GPL3.0 开源许可证协议 以上许可申明为译文版本
* 许可申明英文版在 libraries/doc 文件夹下的 GPL3_permission_statement.txt 文件中
* 许可证副本在 libraries 文件夹下 即该文件夹下的 LICENSE 文件
* 欢迎各位使用并传播本程序 但修改内容时必须保留逐飞科技的版权声明（即本声明）
*
* 文件名称          main_cm7_0
* 公司名称          成都逐飞科技有限公司
* 版本信息          查看 libraries/doc 文件夹内 version 文件 版本说明
* 开发环境          IAR 9.40.1
* 适用平台          CYT4BB
* 店铺链接          https://seekfree.taobao.com/
*
* 修改记录
* 日期              作者                备注
* 2024-1-4       pudding            first version
********************************************************************************************************************/

#include "zf_common_headfile.h"
// 打开新的工程或者工程移动了位置务必执行以下操作
// 第一步 关闭上面所有打开的文件
// 第二步 project->clean  等待下方进度条走完

// 本例程是开源库空工程 可用作移植或者测试各类内外设
// 本例程是开源库空工程 可用作移植或者测试各类内外设
// 本例程是开源库空工程 可用作移植或者测试各类内外设

// **************************** 代码区域 ****************************

//Xbox_Ctrl_t xbox_data;        // Xbox控制数据
//Param_t motor_param;          // 电机参数
float avg_x,avg_y;
float beacon_x,beacon_y;


 int main(void)
{       
    clock_init(SYSTEM_CLOCK_250M); 	// 时钟配置及系统初始化<务必保留>
    debug_init();                       // 调试串口信息初始化
    // 此处编写用户代码 例如外设初始化代码等   
/*---------------------外设初始化------------------------------------------------*/
    timer_init(TC_TIME2_CH0, TIMER_MS);
    Motor_Init();
//    tft180_set_dir(TFT180_PORTAIT_180);
    tft180_init(); 
    encoder_init();   
    timer_start(TC_TIME2_CH0);
//    gpio_init (P17_4, GPO,1,GPO_PUSH_PULL);   
    lora3a22_init();
    imu660ra_init();
//    mt9v03x_init();
//    dl1b_init();
/*-------------------------参数初始化----------------------------------*/
    pid_init_all();
    Err_Reduce();
    
/*-------------------------中断初始化--------------------------------- */
   pit_ms_init(PIT_CH0, 3);                                                
//    pit_ms_init(PIT_CH1, 10);  
   pit_ms_init(PIT_CH2, 10);//角度误差   & //xbox control   
    
/* ---------------------无线转串口初始化--------------------*/
    
//    seekfree_assistant_interface_init(SEEKFREE_ASSISTANT_WIRELESS_UART);
//    wireless_uart_init();
//    xbox_control_init();
    
/* ---------------------菜单初始化--------------------*/
    
//    menu_init(); 
//    key_init(10);
    
/*---------------------------------------------------*/    
    
  
    // 此处编写用户代码 例如外设初始化代码等
    while(true)
    {

//      xuse=lora3a22_uart_transfer.joystick[1];
//      yuse=lora3a22_uart_transfer.joystick[0];
//      wuse=lora3a22_uart_transfer.joystick[2];
//         tft180_show_float(50,25,yuse,3,2);     
//        tft180_show_float(50,50,wuse,3,2);
//      dl1b_get_distance();
//        if (mt9v03x_finish_flag)
//      {
//        sobel(mt9v03x_image[0], image_sobel[0], MT9V03X_W, MT9V03X_H, 120);
//         if (two_pass(image_sobel,&max_point,&avg_x,&avg_y))
//            {
//              find_real_beacons(&beacon_x,&beacon_y);
//            }
//          tft180_show_gray_image(0, 0, beacon_only[0], MT9V03X_W, MT9V03X_H, MT9V03X_W/2, MT9V03X_H/2, 0);
//         tft180_show_gray_image(0, 0, mt9v03x_image[0], MT9V03X_W, MT9V03X_H, MT9V03X_W/2, MT9V03X_H/2, 0);
//       tft180_show_float(0,110,dl1b_distance_mm,5,3);
//       tft180_show_float(50,110,beacon_y,3,2);
//       tft180_draw_point(beacon_x/2, beacon_y/2, RGB565_RED);
//       image_data[0]=beacon_x;
//       image_data[1]=beacon_y;
//       SCB_CleanInvalidateDCache_by_Addr(&image_data, sizeof(image_data));
//        mt9v03x_finish_flag = 0;
        
//       }
        
      
      
      
      
      
//       key_scanner();  
//       menu_update();

         tft180_show_int(0,70, encoder_data_dir[0],6);
         tft180_show_int(70,70,encoder_data_dir[1],6);
         tft180_show_int(0,90, encoder_data_dir[2],6);
         tft180_show_int(70,90,encoder_data_dir[3],6);
         
         tft180_show_string(0, 0, "Pitch");    
         tft180_show_string(0, 25, "Roll");
         tft180_show_string(0, 50,  "Yaw");
         tft180_show_float(50,0,my_angle.Pitch,3,2);
         tft180_show_float(50,25,my_angle.Roll,3,2);     
         tft180_show_float(50,50,Yaw,3,2);
//
//       tft180_show_float(70,105,pitch_speed,3,2);
//       tft180_show_float(0,110, roll_speed,6,3);

//     send_euler(encoder_data_dir[0],encoder_data_dir[1],encoder_data_dir[2],encoder_data_dir[3],(int32_t)motor1.vel_ex,(int32_t)motor2.vel_ex,(int32_t)motor3.vel_ex,(int32_t)motor4.vel_ex,1);

//     printf("%.2f,%.2f,%.2f,%.2f\n",(float)encoder_data_dir[0],(float)encoder_data_dir[1],(float)encoder_data_dir[2],(float)encoder_data_dir[3]);
        // 此处编写需要循环执行的代码
    }
}

// **************************** 代码区域 ****************************
