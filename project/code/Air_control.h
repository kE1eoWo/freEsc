//#ifndef CODE_Air_control_H_
//#define CODE_Air_control_H_
//
//extern float I_angle;
//
//typedef struct{
//  //加速度
//  float  acc_x;
//  float  acc_y;
//  float  acc_z;
//  float  real_acc_x,real_acc_y,real_acc_z;
//  float  real_gyro_x,real_gyro_y,real_gyro_z;
//  //角速度
//  float gyro_x;
//  float gyro_y;
//  float gyro_z;
//  //角度
//  float Roll;    // 滚转角
//  float Pitch;   // 俯仰角  
//  float Yaw;     // 偏航角
//  float raw_yaw;
//  //自检
//  float acc_bias_x, acc_bias_y, acc_bias_z;  // 加速度计三轴零偏
//  float gyro_bias_x, gyro_bias_y, gyro_bias_z; // 陀螺仪三轴零偏
//}air_imu_;
//
//#define CONTROL_INTER		0.005
//
//#define Motor_PWM_MIN		3000
//#define Motor_PWM_MAX		6000
//#define Motor_PWM_IDLE	200
//#define value_limit(x,small,big)   if(x<small)x=small;if(x>big)x=big;
//
//extern air_imu_ air_imu;
//extern float PWM_1,
//             PWM_2,
//             PWM_3,
//             PWM_4;
//extern float Pitch, Roll, Yaw;
//
//void Aircraft_control(void);
//void IMU_update(float gx,float gy,float gz,float ax,float ay,float az,float* pitch,float* roll,float* yaw);
//void IMU_Process_RealTime_Data(void) ;
//void IMU_Init(void);
//void Init_Filters(void);
////float LowPass_Filter(LowPassFilter* filter, float input);
//void PID_Init(void);
//void PID_Limit(void);
//
//#endif
