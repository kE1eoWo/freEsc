#ifndef CODE_pid_control_H_
#define CODE_pid_control_H_

extern float test_p,test_i,test_d;
extern int count;
typedef struct {
    float kp, ki, kd;          // PID参数
    float integral;            // 积分项（必须每个电机独立！）
    float last_error;          // 上次误差（必须每个电机独立！）
    float maxOutput;        // 输出限幅
    float maxIout;      // 积分限幅（防饱和）
  float lastError;
    float last2Error;
    float output;
    float err;
} PID_I;
typedef struct {
    float kp, ki, kd;          // PID参数
    float integral;            // 积分项（必须每个电机独立！）
    float last_error;          // 上次误差（必须每个电机独立！）
    float output_limit;        // 输出限幅
    float integral_limit;      // 积分限幅（防饱和）
} PID_Controller;

//extern float err_LF,err_RF,err_LB,err_RB;
//extern float err_last_LF,err_last_RF,err_last_LB,err_last_RB; 
// 全局变量
extern float encoder_speed[4];     // 编码器测量的实际速度
extern float target_speed[4];     // 期望速度
extern float pwm_output[4];        // PID输出的PWM值
extern float dt;                  // 采样时间10ms
extern float pitch_speed,roll_speed;
//void pid_init();



float pid_calculate(PID_Controller *pid, float target, float current, float dt);
void  pid_init_all();


//-------------------------------
extern int count;
extern int speed;
extern PID_I pid_LF1 ; 
extern PID_I pid_RF1 ;
extern PID_I pid_LB1 ;
extern PID_I pid_RB1 ;

extern PID_Controller Pitch_con;
extern PID_Controller Roll_con;    
extern int sum;
  
void PID_I_Init(PID_I *pid, float p, float i, float d, float maxI, float maxOut);
void PID_I_Calculate(PID_I *pid, float present, float target);
void angle_control(void);

#endif