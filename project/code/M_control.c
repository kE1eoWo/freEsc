#include "zf_common_headfile.h"

float error1=0,error2=0,error3_=0,error4=0;

float x_speed=0,y_speed = 0,w_speed = 0;


//左前为1号 其余顺时针
_Motor motor1 = {.vel_ex = 0,\
                 .vel_ac = 0,\
                 .duty=0,\
                 .dis=0,\
                 .duty_p=0};
_Motor motor2 = {.vel_ex = 0,\
                 .vel_ac = 0,\
                 .duty=0,\
                 .dis=0,\
                 .duty_p=0};
_Motor motor3 = {.vel_ex = 0,\
                 .vel_ac = 0,\
                 .duty=0,\
                 .dis=0,\
                 .duty_p=0};
_Motor motor4 = {.vel_ex = 0,\
                 .vel_ac = 0,\
                 .duty=0,\
                 .dis=0,\
                .duty_p=0};

void Motor_Init(void)
{
    // 左前轮
    pwm_init(PWM_LF, 17000, 0);
    gpio_init(DIR_LF, GPO, 0, GPO_PUSH_PULL);
    
    // 右前轮
    pwm_init(PWM_RF, 17000, 0);
    gpio_init(DIR_RF, GPO, 0, GPO_PUSH_PULL);
    
    // 左后轮
    pwm_init(PWM_LB, 17000, 0);
    gpio_init(DIR_LB, GPO, 0, GPO_PUSH_PULL);
    
    // 右后轮
    pwm_init(PWM_RB, 17000, 0);
    gpio_init(DIR_RB, GPO, 0, GPO_PUSH_PULL);
}
// 控制左后轮
//void Set_Motor_RF(float Speed)  
//{
//    if(Speed >= 0) {
//        gpio_set_level(DIR_RB, GPIO_LOW);  // 正转
//        pwm_set_duty(PWM_RB, (uint32)Speed);
//    } else {
//        gpio_set_level(DIR_RB, GPIO_HIGH);  // 反转
//        pwm_set_duty(PWM_RB, (uint32)(-Speed));
//    }
//}

void Set_Motor_RB(float Speed)  
{
    if(Speed >= 0) {
        gpio_set_level(DIR_RB, GPIO_HIGH);  // 正转
        pwm_set_duty(PWM_RB, (uint32)Speed);
    } else {
        gpio_set_level(DIR_RB, GPIO_LOW);  // 反转
        pwm_set_duty(PWM_RB, (uint32)(-Speed));
    }
}

// 控制右后轮
void Set_Motor_RF(float Speed)  
{
    if(Speed >= 0) {
        gpio_set_level(DIR_RF, GPIO_HIGH);  // 正转
        pwm_set_duty(PWM_RF, (uint32)Speed);
    } else {
        gpio_set_level(DIR_RF, GPIO_LOW);  // 反转
        pwm_set_duty(PWM_RF, (uint32)(-Speed));
    }
}

// 控制左前轮
void  Set_Motor_LF(float Speed)  
{
    if(Speed >= 0) {
        gpio_set_level(DIR_LF, GPIO_HIGH);  // 正转
        pwm_set_duty(PWM_LF, (uint32)Speed);
    } else {
        gpio_set_level(DIR_LF, GPIO_LOW);  // 反转
        pwm_set_duty(PWM_LF, (uint32)(-Speed));
    }
}

// 控制左前轮
void Set_Motor_LB(float Speed)  
{
    if(Speed >= 0) {
        gpio_set_level(DIR_LB, GPIO_HIGH);  // 正转
        pwm_set_duty(PWM_LB, (uint32)Speed);
    } else {
        gpio_set_level(DIR_LB, GPIO_LOW);  // 反转
        pwm_set_duty(PWM_LB, (uint32)(-Speed));
    }
}

//控制车运动 输入为 xyw三个方向的期望速度
void wheel_control(float x,float y,float w)
{
    // 在此添加角度闭环
    //    w1=turn_Yaw();
    // 前馈
    motor1.vel_ex = (float)(x - y - k_r_x_y*(w)); //一号轮 左前轮
    motor2.vel_ex = (float)(x + y + k_r_x_y*(w)); //二号轮 右前轮
    motor3.vel_ex = (float)(x - y + k_r_x_y*(w)); //三号轮 右后轮
    motor4.vel_ex = (float)(x + y - k_r_x_y*(w)); //四号轮 左后轮  
    if(motor1.vel_ex>1500)  motor1.vel_ex = 1500;
    if(motor2.vel_ex>1500)  motor2.vel_ex = 1500;
    if(motor3.vel_ex>1500)  motor3.vel_ex = 1500;     
    if(motor4.vel_ex>1500)  motor4.vel_ex = 1500;
    Set_Motor_LF((int16)motor1.vel_ex);
    Set_Motor_RF((int16)motor2.vel_ex);
    Set_Motor_RB((int16)motor3.vel_ex);
    Set_Motor_LB((int16)motor4.vel_ex);
}
//给四个电机pwm
void motor_set(float motor1_duty1,float motor2_duty1,float motor3_duty1,float motor4_duty1)
{
   Set_Motor_LF(motor1_duty1);
   Set_Motor_RF(motor2_duty1);
   Set_Motor_RB(motor3_duty1);
   Set_Motor_LB(motor4_duty1);   
}

//控制车运动 输入为 xyw三个方向的期望速度
//void wheel_speedcon(float x,float y,float w)
//{
//    motor1.vel_ex = (float)(x - y - k_r_x_y*(w)); //一号轮 左前轮
//    motor2.vel_ex = (float)(x + y + k_r_x_y*(w)); //二号轮 右前轮
//    motor3.vel_ex = (float)(x - y + k_r_x_y*(w)); //三号轮 右后轮
//    motor4.vel_ex = (float)(x + y - k_r_x_y*(w)); //四号轮 左后轮  
//    PID_I_Calculate(&pid_LF1, encoder_data_dir[0],  motor1.vel_ex);
//    PID_I_Calculate(&pid_RF1, encoder_data_dir[1],  motor2.vel_ex);
//    PID_I_Calculate(&pid_RB1, encoder_data_dir[2],  motor3.vel_ex);
//    PID_I_Calculate(&pid_LB1, encoder_data_dir[3],  motor4.vel_ex);
//    
//    motor_set(pid_LF1.output,pid_RF1.output,pid_RB1.output,pid_LB1.output);
//}

// 在 wheel_speedcon 中添加
void wheel_speedcon(float x, float y, float w)
{
//     1. 速度平滑滤波
    static float filtered_x = 0, filtered_y = 0;
    float alpha = 0.3;  // 滤波系数
    filtered_x = alpha * x + (1-alpha) * filtered_x;
    filtered_y = alpha * y + (1-alpha) * filtered_y;
    
    // 2. 速度死区
//    float deadzone = 0.05;
//    if(fabs(filtered_x) < deadzone) filtered_x = 0;
//    if(fabs(filtered_y) < deadzone) filtered_y = 0;
    
    // 3. 运动学解算
    motor1.vel_ex = x - y - k_r_x_y * w;
    motor2.vel_ex = x + y + k_r_x_y * w;
    motor3.vel_ex = x - y + k_r_x_y * w;
    motor4.vel_ex = x + y - k_r_x_y * w;
    
    // 4. 速度限幅
    float max_speed = 70;  // 根据你的编码器范围调整
    motor1.vel_ex = constrain(motor1.vel_ex, -max_speed, max_speed);
    motor2.vel_ex = constrain(motor2.vel_ex, -max_speed, max_speed);
    motor3.vel_ex = constrain(motor3.vel_ex, -max_speed, max_speed);
    motor4.vel_ex = constrain(motor4.vel_ex, -max_speed, max_speed);
    
//    static int sum=0;
//    static int count=1;
//    sum++;
//    if(sum>1000) 
//    {
//      count++;
//      if(count>6)
//        count=0;
//      sum=0;
//    }
//    motor1.vel_ex = 20*count;
//    motor2.vel_ex = 20*count;
//    motor3.vel_ex = 20*count;
//    motor4.vel_ex = 20*count;
 
    // 5. PID计算
    PID_I_Calculate(&pid_LF1, encoder_data_dir[2], motor1.vel_ex);
    PID_I_Calculate(&pid_RF1, encoder_data_dir[3], motor2.vel_ex);
    PID_I_Calculate(&pid_RB1, encoder_data_dir[0], motor3.vel_ex);
    PID_I_Calculate(&pid_LB1, encoder_data_dir[1], motor4.vel_ex);
    
//     6. 输出限制（防止启动大电流）
//    float max_pwm_start = 300;  // 限制启动时的最大PWM
//    static uint32_t start_counter = 0;
//    if(start_counter < 100) {
//        float limit = max_pwm_start * (start_counter / 100.0);
//        pid_LF1.output = constrain(pid_LF1.output, -limit, limit);
//        pid_RF1.output = constrain(pid_RF1.output, -limit, limit);
//        pid_RB1.output = constrain(pid_RB1.output, -limit, limit);
//        pid_LB1.output = constrain(pid_LB1.output, -limit, limit);
//        start_counter++;
//    }
//    
   Set_Motor_LF(pid_LF1.output);
   Set_Motor_RF(pid_RF1.output);
   Set_Motor_RB(pid_RB1.output);
   Set_Motor_LB(pid_LB1.output);  
//    motor_set(pid_LF1.output, pid_RF1.output, pid_RB1.output, pid_LB1.output);
}

// 辅助函数
float constrain(float val, float min_val, float max_val)
{
    if(val > max_val) return max_val;
    if(val < min_val) return min_val;
    return val;
}

void draw_cir(void)
{
   static float theta = 0;  
   
    theta += 0.035;  
    
    if(theta > 2*PI) 
        theta -= 2*PI;
    if( sqrt(my_angle.Pitch*my_angle.Pitch+my_angle.Roll*my_angle.Roll) <= 10)
    {
      x_speed = 50 * cos(theta);
      y_speed = 50 * sin(theta);
    }
    else
    {
      x_speed = 0 * cos(theta);
      y_speed = 0 * sin(theta);
    }
//    wheel_speedcon(pitch_speed,roll_speed,0); 
}
