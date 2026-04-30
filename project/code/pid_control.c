#include "zf_common_headfile.h"

int count=0;
//int speed=0;
//float encoder_speed[4] = {0};     // 编码器测量的实际速度
//float target_speed[4] = {0};      // 期望速度
//float pwm_output[4] = {0};        // PID输出的PWM值
//float dt = 0.01;                  // 采样时间10ms
//
//// 每个电机都需要独立的PID控制器
//PID_Controller pid_LF = {0}, pid_RF = {0}, pid_LB = {0}, pid_RB = {0};

//// PID初始化

PID_Controller Pitch_con;
PID_Controller Roll_con;
float test_p=0,test_i=0,test_d=0;
void pid_init_all(void)
{
    Pitch_con.kp = 1.25; 
    Pitch_con.ki = 0.0;
    Pitch_con.kd = 0.0;
    Pitch_con.integral = 0;
    Pitch_con.last_error = 0;
    Pitch_con.output_limit = 30;    // PWM输出限幅
    Pitch_con.integral_limit = 100;   // 积分限幅
    
    Roll_con.kp = 1.25;
    Roll_con.ki = 0.0;
    Roll_con.kd = 0.0;
    Roll_con.integral = 0;
    Roll_con.last_error = 0;
    Roll_con.output_limit =  30;    // PWM输出限幅
    Roll_con.integral_limit = 100;  // 积分限幅
    
//    PID_I_Init(&pid_LF1, 0.65f, 0.55f, 0.6f, 1000, 8000);  // 0.65 0.55 0.6
//    PID_I_Init(&pid_RF1, 0.65f,  0.62f,  0.6f, 1000, 8000);  // 0.5 0.7 0.0
//    PID_I_Init(&pid_RB1,0.70f, 0.55f, 0.6f, 1000, 8000);  // 0.60 0.55 0.60
//    PID_I_Init(&pid_LB1, 0.60f, 0.70f, 0.6f, 1000,8000);  // 0.6 0.55 0.3
//  
    PID_I_Init(&pid_LF1, 8.0f, 1.2f, 0.0f, 1000, 8000);
    PID_I_Init(&pid_RF1, 8.0f, 1.5f, 0.0f, 1000, 8000);
    PID_I_Init(&pid_RB1, 9.0f, 1.5f, 0.0f, 1000, 8000);
    PID_I_Init(&pid_LB1, 10.0f, 1.3f, 0.0f, 1000, 8000);




}

/*        角度环pid         */
float pid_calculate(PID_Controller *pid, float target, float current, float dt)
{
    // 1. 计算误差
    float error = target - current;
    
    // 2. 比例项
//    if(target >= 40)
//    {
//        pid-> kp = 0.35;
//    }
    float p_term = pid->kp * error;
    
    // 3. 积分项（带限幅）
    pid->integral += error * dt;
    
    // 积分限幅（防饱和）
    if(pid->integral > pid->integral_limit)
        pid->integral = pid->integral_limit;
    if(pid->integral < -pid->integral_limit)
        pid->integral = -pid->integral_limit;
    
    float i_term = pid->ki * pid->integral;
    
    // 4. 微分项
    float derivative = (error - pid->last_error) / dt;
    float d_term = pid->kd * derivative;
    
    // 5. 计算总输出
    float output = p_term + i_term + d_term;
    
    // 6. 保存本次误差（用于下次微分计算）
    pid->last_error = error;
    
    // 7. 输出限幅
    if(output > pid->output_limit)
        output = pid->output_limit;
    if(output < -pid->output_limit)
        output = -pid->output_limit;
    
    return output;
    
}
    
    
    
//-----------------------------------------------------
    
PID_I pid_LF1 ; 
PID_I pid_RF1 ;
PID_I pid_LB1 ;
PID_I pid_RB1 ;

void PID_I_Init(PID_I *pid, float p, float i, float d, float maxI, float maxOut)
{
    pid->kp = p;
    pid->ki = i;
    pid->kd = d;
    pid->maxIout=maxI;
    pid->maxOutput = maxOut;
}

void PID_I_Calculate(PID_I *pid, float present, float target)
{
    float e  = target - present;
    pid->err=e;
    float de = e - pid->lastError;
    float d2e = e - 2.0f*pid->lastError + pid->last2Error;

    float delta = pid->kp*de
                + pid->ki*e
                + pid->kd*d2e;

    pid->output += delta;

    if(pid->output >  pid->maxOutput) pid->output =  pid->maxOutput;
    if(pid->output < -pid->maxOutput) pid->output = -pid->maxOutput;
    
//    float deadzone = 4;
//    if (fabs(pid->output) > 0 && fabs(pid->output) < deadzone) {
//        pid->output = (pid->output >= 0) ? deadzone : -deadzone;
//    }                  
  
    pid->last2Error = pid->lastError;
    pid->lastError  = e;
}
float pitch_speed,roll_speed;
float last_pitch_speed = 0, last_roll_speed = 0;

#define MAX_RATE 20   // 每10ms最大变化20（单位与速度一致）
void angle_control(void)
{
  
//  pitch_speed =  pid_calculate(&Pitch_con,my_angle.Pitch,0,0.01);
//  roll_speed  =  pid_calculate(&Roll_con,my_angle.Roll,0,0.01);             
     float raw_pitch = pid_calculate(&Pitch_con, 0, my_angle.Pitch, 0.01);
    float raw_roll  = pid_calculate(&Roll_con, 0, my_angle.Roll, 0.01);
  pitch_speed = raw_pitch - last_pitch_speed;
    if(pitch_speed > MAX_RATE) pitch_speed = last_pitch_speed + MAX_RATE;
    else if(pitch_speed < -MAX_RATE) pitch_speed = last_pitch_speed - MAX_RATE;
    else pitch_speed = raw_pitch;
    
    roll_speed = raw_roll - last_roll_speed;
  if(roll_speed > MAX_RATE) roll_speed = last_roll_speed + MAX_RATE;
  else if(roll_speed < -MAX_RATE) roll_speed = last_roll_speed - MAX_RATE;
  else roll_speed = raw_roll;
  
   last_pitch_speed = pitch_speed;
    last_roll_speed = roll_speed;
}
  
int sum;