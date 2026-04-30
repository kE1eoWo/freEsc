#ifndef _M_control_h_
#define _M_control_h_


void Motor_Init(void);

//void Set_Motor1(float Speed);
//void Set_Motor2(float Speed);
//void Set_Motor3(float Speed);
//void Set_Motor4(float Speed);

void Car_Stop(void);

//运动转换 决定角速度
#define k_r_x_y 1   //(0.18/2+0.21/2) //500

//电机结构体
typedef struct{
    float vel_ex;   //期望速度
    float vel_ac;   //实际速度
    float duty;
    float dis;//距离
    float duty_p;
//可以参考上交代码 加个模式选择
}_Motor;
extern _Motor motor1, motor2, motor3, motor4;
extern float error1,error2,error3_,error4;
extern float x_speed,y_speed,w_speed;
extern float theta;

float constrain(float val, float min_val, float max_val);
void draw_cir(void);
void turn_control();
void pid_motor_set();
void motor_set(float motor1_duty,float motor2_duty,float motor3_duty,float motor4_duty);
void wheel_control(float x,float y,float w);
void Set_Motor_LF(float Speed);
void Set_Motor_RF(float Speed);
void Set_Motor_LB(float Speed);
void Set_Motor_RB(float Speed);

void wheel_speedcon(float x,float y,float w);

//#define PWM_LB  TCPWM_CH11_P05_2  // 左前轮PWM TCPWM_CH29_P10_1  
//#define DIR_LB  P05_3             // 左前轮方向 P10_2            
//                                                               
//#define PWM_RF  TCPWM_CH30_P10_2  // 右前轮PWM  TCPWM_CH12_P05_3 
//#define DIR_RF  P10_1             // 右前轮方向 P05_2            
//                                                               
//#define PWM_LF  TCPWM_CH09_P05_0  // 左后轮PWM TCPWM_CH24_P09_0   
//#define DIR_LF  P05_1             // 左后轮方向 P09_1                
//                                                               
//#define PWM_RB  TCPWM_CH24_P09_0  // 右后轮PWM TCPWM_CH09_P05_0  
//#define DIR_RB  P09_1             // 右后轮方向 P05_1            

#define PWM_LB    TCPWM_CH11_P05_2// 左前轮PWM TCPWM_CH29_P10_1  
#define DIR_LB  P05_3             // 左前轮方向 P10_2            
                                                               
#define PWM_RF    TCPWM_CH30_P10_2// 右前轮PWM  TCPWM_CH12_P05_3 
#define DIR_RF      P10_1         // 右前轮方向 P05_2            
                                                               
#define PWM_LF    TCPWM_CH10_P05_1// 左后轮PWM TCPWM_CH24_P09_0   
#define DIR_LF      P05_0         // 左后轮方向 P09_1                
                                                               
#define PWM_RB    TCPWM_CH25_P09_1// 右后轮PWM TCPWM_CH09_P05_0  
#define DIR_RB      P09_0         // 右后轮方向 P05_1            
//#define MOTOR1_DIR  P10_2
//#define MOTOR1_PWM  TCPWM_CH29_P10_1
//#define MOTOR2_DIR  P05_2
//#define MOTOR2_PWM  TCPWM_CH12_P05_3 
//#define MOTOR3_DIR  P09_1
//#define MOTOR3_PWM  TCPWM_CH24_P09_0 
//#define MOTOR4_DIR  P05_1 
//#define MOTOR4_PWM  TCPWM_CH09_P05_0 

#endif