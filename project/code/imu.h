#ifndef _imu_h_
#define _imu_h_

#include "zf_common_headfile.h"

#define Err_X  my_angle.Gyro.err[0]
#define Err_Y  my_angle.Gyro.err[1]
#define Err_Z  my_angle.Gyro.err[2]
typedef struct
{
    float x;
    float y;
    float z;
    float x_PI;//角速度弧度制
    float y_PI;
    float z_PI;

    float err[3];
}XGYRO,*XGYR;

typedef struct
{
    float x;
    float y;
    float z;
    float ax_filtered;//加速度计滤波
    float ay_filtered;
    float az_filtered;
}XACC,*XAC;

typedef struct
{
        float Pitch;//俯仰角
        float Roll;//横滚角
        float Yaw;//偏航角

        float x_true;
        float y_true;
        float z_true;
        XGYRO  Gyro;
        XACC  Acc;
}ANGLE,*ANG;

extern float Yaw;
extern int data_getflag;
extern ANGLE my_angle;
extern float roll;
extern float pitch;
extern float roll_com;
extern float pitch_com;
extern int wheel_clear,Drive_clear;
extern int Unicycle_speed,Unicycle_turning,test_speed1,Turn_speed,break_speed,go_speed;
extern int test_speed;
uint8 Err_Reduce(void);
void imu660ra_value_get(void);
void IMU_Update(float gx, float gy, float gz, float ax, float ay, float az);
void IMU_Value_Get(void);

float gyro_deadzone_filter(float value);
float angle_calc(float angle_m, float gyro_m,float acc_ratio,float gyro_ratio,float dt);
void first_order_complementary_filtering(int16 gyro_raw_data, int16 acc_raw_data ) ;
void KF_6_Axis(float acc_x,float acc_y,float acc_z,
                float gyro_x,float gyro_y,float gyro_z);


#endif