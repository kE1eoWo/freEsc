#include "zf_common_headfile.h"

#define Kp      2.26f                        // 比例增益控制着加速度计/磁力计的收敛速度//1.42f
#define Ki      0.000f                       //积分增益控制陀螺仪偏差的收敛速度
#define halfT   0.0025f                   // 采样周期的一半
#define TIME    0.005f
#define MY_PI 3.14159265358979323846 // 圆周率π的定义
/* 新增积分限幅宏定义（根据实际情况调整数值） */
#define INTEGRAL_LIMIT 0.1f  // 积分项最大绝对值限制，建议初始值0.2~1.0
// 带死区的角速度处理（单位：rad/s）
#define GYRO_DEADZONE_THRESHOLD 5.0f  // 死区阈值，根据实际噪声调整
int   data_getflag = 0;
static float q0 = 1, q1 = 0, q2 = 0, q3 = 0;    // 表示估计方向的四元数元素
static float exInt = 0, eyInt = 0, ezInt = 0;    // 比例积分误差
ANGLE my_angle;
//static int time_6ms=0,time_12ms=0;
int wheel_clear=0,Drive_clear=0;
int Unicycle_speed,Unicycle_turning=0,test_speed1=0;//遥控器目标速度，和转角
int go_speed=20,Turn_speed=15,break_speed=0;
int test_speed=15;
uint32 t =0;
float alpha = 0.1;  // 滤波系数（0~1，越小越平滑）
float Yaw;

float my_abs(float num)
{
  if(num<0)
    num = -num; 
  else 
    num = num;
  return num;
}
/***************************************************************
* 函数名称：uint8 Err_Reduce(void)
* 函数输入：无
* 函数输出：0
* 功能说明：陀螺仪去零漂
***************************************************************/
uint8 Err_Reduce(void)
{
    float Err[3]={0};
    my_angle.Gyro.err[0]=0.0f;
    my_angle.Gyro.err[1]=0.0f;
    my_angle.Gyro.err[2]=0.0f;
    for(int i=0;i<1000;i++)
    {
        imu660ra_get_gyro();
        Err[0]+=imu660ra_gyro_x;
        Err[1]+=imu660ra_gyro_y;
        Err[2]+=imu660ra_gyro_z;
        system_delay_ms(5);
    }
    my_angle.Gyro.err[0]=Err[0]/1000;
    my_angle.Gyro.err[1]=Err[1]/1000;
    my_angle.Gyro.err[2]=Err[2]/1000;

    return 0;
}

/***************************************************************
* 函数名称：float gyro_deadzone_filter(float value)
* 函数输入：角速度计数值
* 函数输出：无
* 功能说明：限制角速度计范围
***************************************************************/
// 带死区滤波的角速度计算函数
float gyro_deadzone_filter(float value)
{
    // 两阶段死区处理（提高中心归零稳定性）
    if (fabsf(value) < GYRO_DEADZONE_THRESHOLD )
        return 0.0f;  // 核心死区强制归零

    return value;  // 正常值直接输出
}
/***************************************************************
* 函数名称：void imu660ra_value_get(void)
* 函数输入：无
* 函数输出：无
* 功能说明：陀螺仪数据读取
***************************************************************/
void imu660ra_value_get(void)
{
    imu660ra_get_gyro();
    imu660ra_get_acc();

//    my_angle.x_true=180*atan((double)imu963ra_acc_y/imu963ra_acc_z)/MY_PI;
//    my_angle.y_true=180*atan((double)imu963ra_acc_x/imu963ra_acc_z)/MY_PI;
//    my_angle.z_true=180*atan((double)imu963ra_acc_y/imu963ra_acc_x)/MY_PI;

//    my_angle.Gyro.x=gyro_deadzone_filter(imu963ra_gyro_transition(imu963ra_gyro_x-Err_X));//真实角速度
//    my_angle.Gyro.y=gyro_deadzone_filter(imu963ra_gyro_transition(imu963ra_gyro_y-Err_Y));
//    my_angle.Gyro.z=gyro_deadzone_filter(imu963ra_gyro_transition(imu963ra_gyro_z-Err_Z));
    my_angle.Gyro.x=(imu660ra_gyro_transition(imu660ra_gyro_x-Err_X));//真实角速度
    my_angle.Gyro.y=(imu660ra_gyro_transition(imu660ra_gyro_y-Err_Y));
    my_angle.Gyro.z=(imu660ra_gyro_transition(imu660ra_gyro_z-Err_Z));

    my_angle.Acc.x=imu660ra_acc_transition(imu660ra_acc_x);
    my_angle.Acc.y=imu660ra_acc_transition(imu660ra_acc_y);
    my_angle.Acc.z=imu660ra_acc_transition(imu660ra_acc_z);
    system_delay_ms(1);
    
    my_angle.Acc.ax_filtered = alpha * my_angle.Acc.x + (1-alpha) * my_angle.Acc.ax_filtered;//滤波后的加速度计值
    my_angle.Acc.ay_filtered = alpha * my_angle.Acc.y + (1-alpha) * my_angle.Acc.ay_filtered;
    my_angle.Acc.az_filtered = alpha * my_angle.Acc.z + (1-alpha) * my_angle.Acc.az_filtered;

    my_angle.x_true=180*atan((double)my_angle.Acc.ay_filtered/my_angle.Acc.az_filtered)/MY_PI;
    my_angle.y_true=180*atan((double)my_angle.Acc.ax_filtered/my_angle.Acc.az_filtered)/MY_PI;
    my_angle.z_true=180*atan((double)my_angle.Acc.ay_filtered/my_angle.Acc.ax_filtered)/MY_PI;

    my_angle.Gyro.x_PI=my_angle.Gyro.x*(MY_PI/180.0);//弧度制角速度
    my_angle.Gyro.y_PI=my_angle.Gyro.y*(MY_PI/180.0);
    my_angle.Gyro.z_PI=my_angle.Gyro.z*(MY_PI/180.0);

}
/***************************************************************
* 函数名称：void IMU_Update(float gx, float gy, float gz, float ax, float ay, float az)
* 函数输入：gx:角速度计X轴数值(必须是弧度制)             ax:加速度计X轴值
*           gy:角速度计y轴数值(必须是弧度制)             ay:加速度计y轴值
*           gz:角速度计z轴数值(必须是弧度制)             az:加速度计z轴值
* 函数输出：无
* 功能说明：四元数解算
* //解算出来pitch和roll相反，-180<=roll<=180,-90<=pitch<=90,-180<=yaw<=180
* //所以直接将两者换位，以后注意坐标系
***************************************************************/
//四元数解算
void IMU_Update(float gx, float gy, float gz, float ax, float ay, float az)
{
  
    t++;

    float norm;
    float vx, vy, vz;
    float ex, ey, ez;
    float temp0, temp1, temp2, temp3;

    float q0q0 = q0 * q0;
    float q0q1 = q0 * q1;
    float q0q2 = q0 * q2;
//    float q0q3 = q0 * q3;
    float q1q1 = q1 * q1;
//    float q1q2 = q1 * q2;
    float q1q3 = q1 * q3;
    float q2q2 = q2 * q2;
    float q2q3 = q2 * q3;
    float q3q3 = q3 * q3;

    if (ax * ay * az == 0)
    {
        return;
    }

    norm = sqrt(ax * ax + ay * ay + az * az);       //
    ax = ax / norm;
    ay = ay / norm;
    az = az / norm;

    // 重力和通量的估计方向（v和w）
    vx = 2 * (q1q3 - q0q2);
    vy = 2 * (q0q1 + q2q3);
    vz = q0q0 - q1q1 - q2q2 + q3q3 ;

    // 误差是场的参考方向与传感器测量的方向之间的叉积之和
    ex = (ay * vz - az * vy) ;
    ey = (az * vx - ax * vz) ;
    ez = (ax * vy - ay * vx) ;

    exInt = exInt + ex * Ki;
    eyInt = eyInt + ey * Ki;
    ezInt = ezInt + ez * Ki;
    exInt = (exInt > INTEGRAL_LIMIT) ? INTEGRAL_LIMIT :
            ((exInt < -INTEGRAL_LIMIT) ? -INTEGRAL_LIMIT : exInt);
    eyInt = (eyInt > INTEGRAL_LIMIT) ? INTEGRAL_LIMIT :
            ((eyInt < -INTEGRAL_LIMIT) ? -INTEGRAL_LIMIT : eyInt);
    ezInt = (ezInt > INTEGRAL_LIMIT) ? INTEGRAL_LIMIT :
            ((ezInt < -INTEGRAL_LIMIT) ? -INTEGRAL_LIMIT : ezInt);

    //调整后的陀螺仪测量
    gx = gx + Kp * ex + exInt;
    gy = gy + Kp * ey + eyInt;
    gz = gz + Kp * ez + ezInt;

    // 四元数率的积分与归一化
    temp0 = q0;
    temp1 = q1;
    temp2 = q2;
    temp3 = q3;
    q0 += (-temp1 * gx - temp2 * gy - temp3 * gz) * halfT;
    q1 += (temp0 * gx + temp2 * gz - temp3 * gy) * halfT;
    q2 += (temp0 * gy - temp1 * gz + temp3 * gx) * halfT;
    q3 += (temp0 * gz + temp1 * gy - temp2 * gx) * halfT;

    // 归一化四元数
    norm = sqrt(q0*q0 + q1*q1 + q2*q2 + q3*q3);
    if (norm < 1e-6) // 防止除零
    {
        q0 = 1.0; q1 = q2 = q3 = 0.0;
    }
    else
    {
        q0 /= norm;
        q1 /= norm;
        q2 /= norm;
        q3 /= norm;
    }

//    my_angle.Yaw = atan2(2 * q1 * q2 + 2 * q0 * q3, -2 * q2 * q2 - 2 * q3 * q3 + 1) * 57.3; // 单位：度
//    my_angle.Pitch= asin(-2 * q1 * q3 + 2 * q0 * q2) * 57.3;
//    my_angle.Roll = atan2(2 * q2 * q3 + 2 * q0 * q1, -2 * q1 * q1 - 2 * q2 * q2 + 1) * 57.3;
    if(t>40)
    {
        my_angle.Yaw = atan2(2 * q1 * q2 + 2 * q0 * q3, -2 * q2 * q2 - 2 * q3 * q3 + 1) * 57.3; // 单位：度
        my_angle.Pitch= asin(-2 * q1 * q3 + 2 * q0 * q2) * 57.3;
        my_angle.Roll = atan2(2 * q2 * q3 + 2 * q0 * q1, -2 * q1 * q1 - 2 * q2 * q2 + 1) * 57.3;
    }
}
/***************************************************************
* 函数名称：void IMU_Value_Get(void)
* 函数输入：无
* 函数输出：0
* 功能说明：一阶互补滤波
***************************************************************/
//一阶互补
float roll = 0;
float pitch = 0;
float roll_com = 0;
float pitch_com = 0;
void IMU_Value_Get(void)
{
    float order1 = 0.9985;//Pitch 0.99
    float order2 = 0.999;//Roll 0.963
    roll_com  = order1 * (roll_com  + (my_angle.Gyro.x * TIME)) + (1 - order1)*my_angle.x_true;
    pitch_com = order2 * (pitch_com + ( my_angle.Gyro.y * TIME)) - (1 - order2)*my_angle.y_true;

    if(my_abs(roll_com) <= 180 || my_abs(pitch_com) <= 180)
    {
        my_angle.Roll   = roll_com;
        my_angle.Pitch  = pitch_com;
    }
    if( my_abs(my_angle.Gyro.z)>3.0f)
    {
        my_angle.Yaw+=my_angle.Gyro.z*TIME;
    }
//    if(my_angle.Yaw>=180)
//    {
//        my_angle.Yaw-=360;
//    }
//    else if(my_angle.Yaw<=-180)
//    {
//        my_angle.Yaw+=360;
//    }
}
/***************************************************************
* 函数名称：void IMU_Value_Get(void)
* 函数输入：无
* 函数输出：float angle_m：加速度计值
*        float gyro_m：角速度计值
*        float acc_ratio：加速度计参数
*        float gyro_ratio：角速度计参数
*        float dt：程序执行周期
* 功能说明：一阶互补滤波（一次只能计算一个轴）
* 示例：my_angle.Roll=angle_calc( my_angle.x_true,my_angle.Gyro.x,1.0,1.6,0.002);
***************************************************************/
float angle_calc(float angle_m, float gyro_m,float acc_ratio,float gyro_ratio,float dt)
{
    float temp_angle;
    float gyro_now;
    float error_angle;
    static float last_angle;
    static int first_angle;
    if(!first_angle)//判断是否为第一次运行本函数
    {            //如果是第一次运行，则将上次角度值设置为与加速度值一致
        first_angle = 1;
        last_angle = angle_m;
    }
    gyro_now = gyro_m * gyro_ratio;              //根据测量到的加速度值转换为角度之后与上次的角度值求偏差
    error_angle = (angle_m - last_angle)*acc_ratio;            //根据偏差与陀螺仪测量得到的角度值计算当前角度值
    temp_angle = last_angle + (error_angle + gyro_now)*dt;             //保存当前角度值
    last_angle = temp_angle;
    return temp_angle;
}

/***************************************************************
* 函数名称：void first_order_complementary_filtering(int16 gyro_raw_data, int16 acc_raw_data )
* 函数输入：无
* 函数输出：两个轴的数据
*         gyro_raw_data角速度
*         acc_raw_data加速度
* 功能说明：一阶互补滤波
***************************************************************/
//#define gyro_ration 4.0f
//#define acc_ration  4.0f
//float angle_temp=0;
//void first_order_complementary_filtering(int gyro_raw_data,int acc_raw_data)
//{
//    float gyro_temp;
//    float acc_temp;
//
//    gyro_temp=gyro_raw_data * gyro_ration;//角速度数据 *角速度置信度(一般给4)
//    acc_temp =(acc_raw_data-angle_temp)* acc_ration;
//    angle_temp += ((gyro_temp + acc_temp)* TIME);
//    my_angle.Pitch=-angle_temp;
//}
typedef float Matrix3f[3][3];
typedef float Vector3f[3];
/************************ 基础矩阵/向量运算函数 ************************/
// 3x3矩阵求逆（卡尔曼增益计算必需）
void matrix3f_inverse(const Matrix3f A, Matrix3f A_inv) {
    // 计算行列式
    float det = A[0][0] * (A[1][1]*A[2][2] - A[1][2]*A[2][1])
              - A[0][1] * (A[1][0]*A[2][2] - A[1][2]*A[2][0])
              + A[0][2] * (A[1][0]*A[2][1] - A[1][1]*A[2][0]);

    // 行列式接近0时返回单位矩阵，避免除零
    if (fabs(det) < 1e-8) {
        memcpy(A_inv, (float[3][3]){{1,0,0},{0,1,0},{0,0,1}}, sizeof(Matrix3f));
        return;
    }

    float inv_det = 1.0f / det;
    // 伴随矩阵转置 / 行列式 = 逆矩阵
    A_inv[0][0] = (A[1][1]*A[2][2] - A[1][2]*A[2][1]) * inv_det;
    A_inv[0][1] = (A[0][2]*A[2][1] - A[0][1]*A[2][2]) * inv_det;
    A_inv[0][2] = (A[0][1]*A[1][2] - A[0][2]*A[1][1]) * inv_det;
    A_inv[1][0] = (A[1][2]*A[2][0] - A[1][0]*A[2][2]) * inv_det;
    A_inv[1][1] = (A[0][0]*A[2][2] - A[0][2]*A[2][0]) * inv_det;
    A_inv[1][2] = (A[0][2]*A[1][0] - A[0][0]*A[1][2]) * inv_det;
    A_inv[2][0] = (A[1][0]*A[2][1] - A[1][1]*A[2][0]) * inv_det;
    A_inv[2][1] = (A[0][1]*A[2][0] - A[0][0]*A[2][1]) * inv_det;
    A_inv[2][2] = (A[0][0]*A[1][1] - A[0][1]*A[1][0]) * inv_det;
}

// 3x3矩阵乘法：C = A * B
void matrix3f_mult(const Matrix3f A, const Matrix3f B, Matrix3f C) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            C[i][j] = 0.0f;
            for (int k = 0; k < 3; k++) {
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

// 3x3矩阵转置：B = A^T
void matrix3f_transpose(const Matrix3f A, Matrix3f B) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            B[i][j] = A[j][i];
        }
    }
}

// 3x3矩阵加法：C = A + B
void matrix3f_add(const Matrix3f A, const Matrix3f B, Matrix3f C) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            C[i][j] = A[i][j] + B[i][j];
        }
    }
}

// 3x3矩阵减法：C = A - B
void matrix3f_sub(const Matrix3f A, const Matrix3f B, Matrix3f C) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            C[i][j] = A[i][j] - B[i][j];
        }
    }
}

// 3x3矩阵数乘：B = A * k
void matrix3f_scale(const Matrix3f A, float k, Matrix3f B) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            B[i][j] = A[i][j] * k;
        }
    }
}

// 3x3矩阵乘3维向量：b = A * a
void matrix3f_mult_vec3f(const Matrix3f A, const Vector3f a, Vector3f b) {
    for (int i = 0; i < 3; i++) {
        b[i] = 0.0f;
        for (int j = 0; j < 3; j++) {
            b[i] += A[i][j] * a[j];
        }
    }
}

// 3维向量加法：c = a + b
void vec3f_add(const Vector3f a, const Vector3f b, Vector3f c) {
    c[0] = a[0] + b[0];
    c[1] = a[1] + b[1];
    c[2] = a[2] + b[2];
}

// 3 维向量减法：c = a - b
void vec3f_sub(const Vector3f a, const Vector3f b, Vector3f c) {
    c[0] = a[0] - b[0];
    c[1] = a[1] - b[1];
    c[2] = a[2] - b[2];
}

//Q 矩阵：反映陀螺仪的信任度，飞行速度越快，Q 应调小（减少陀螺仪漂移的影响）；
//R 矩阵：反映加速度计的信任度，机动越剧烈，R 应调大（加速度计受运动加速度干扰，可信度降低）。
//可通过 “固定机身摆动”“低速悬停” 两个场景，逐步微调参数，记录欧拉角的稳定性。

/***************************************************************
* 函数名称：void KF_6_Axis(float acc_x, float acc_y, float acc_z,
               float gyro_x, float gyro_y, float gyro_z)
* 函数输入：加速度计数值（m/s^2）
*       陀螺仪角速度值（rad/s）
* 函数输出：无
* 功能说明：陀螺仪数据卡尔曼滤波
***************************************************************/
void KF_6_Axis(float acc_x,float acc_y,float acc_z,
                float gyro_x,float gyro_y,float gyro_z)
{
    static Matrix3f Q = {{0.002f,0,0},{0,0.002f,0},{0,0,0.002f}};//过程噪声矩阵
    static Matrix3f R = {{0.2f,0,0},{0,0.2f,0},{0,0,0.2f}};//观测噪声矩阵

    static Matrix3f A = {{1,0,0},{0,1,0},{0,0,1}};//状态转移矩阵
    static Matrix3f B = {{1,0,0},{0,1,0},{0,0,1}};//输入矩阵
    static Matrix3f H = {{1,0,0},{0,1,0},{0,0,0}};//观测矩阵

    static Vector3f X_bar_k_1 = {0, 0, 0}; // 上一时刻估计状态 (roll/pitch/yaw)
    static Vector3f u_k = {0, 0, 0};       // 输入量（各轴角速度）
    static Vector3f X_bar_k__ = {0,0,0};   // 预测状态
    static Vector3f X_bar_k = {0,0,0};     // 更新后状态
    static Vector3f Z_k = {0,0,0};         // 观测值（加速度计解算角度）

    static Matrix3f P_k_1 = {{0,0,0}, {0,0,0}, {0,0,0}}; // 上一时刻协方差矩阵
    static Matrix3f P_k__ = {{0,0,0}, {0,0,0}, {0,0,0}}; // 预测协方差矩阵
    static Matrix3f P_k = {{1,0,0}, {0,1,0}, {0,0,1}};   // 更新后协方差矩阵
    static Matrix3f K_k = {{0,0,0}, {0,0,0}, {0,0,0}};   // 卡尔曼增益
    static Matrix3f I = {{1,0,0}, {0,1,0}, {0,0,1}};     // 单位矩阵

    matrix3f_scale(B, 0.003f, B);

    float roll = X_bar_k[0];    // 当前估计滚转角
    float pitch = X_bar_k[1];   // 当前估计俯仰角
    float cos_pitch = cos(pitch);
    //        避免cos_pitch为0导致除零
    if (fabs(cos_pitch) < 1e-8)
    {
        cos_pitch = 1e-8;
    }

    //         Roll轴角速度计算
    float droll_dt = gyro_x +
                    (sin(pitch)*sin(roll)/cos_pitch)*gyro_y +
                    (sin(pitch)*cos(roll)/cos_pitch)*gyro_z;
    // Pitch轴角速度计算
    float dpitch_dt = cos(roll)*gyro_y - sin(roll)*gyro_z;
            // y  轴角速度计算
    float dyaw_dt = (sin(roll)/cos_pitch)*gyro_y + (cos(roll)/cos_pitch)*gyro_z;

    u_k[0] = droll_dt;
    u_k[1] = dpitch_dt;
    u_k[2] = dyaw_dt;

    // -------------------------- 3. 卡尔曼滤波核心步骤 --------------------------
    // 步骤1：状态预测 X_k' = A*X_{k-1} + B*u_k
    Vector3f A_X, B_u;
    matrix3f_mult_vec3f(A, X_bar_k_1, A_X);       // A * X_bar_k_1
    matrix3f_mult_vec3f(B, u_k, B_u);             // B * u_k
    vec3f_add(A_X, B_u, X_bar_k__);               // 预测状态,A_X+B_u

    // 步骤2：协方差预测 P_k' = A*P_{k-1}*A^T + Q
    Matrix3f A_P, A_P_AT, A_T;
    matrix3f_mult(A, P_k_1, A_P);                 // A * P_k_1
    matrix3f_transpose(A, A_T);                   // A的转置
    matrix3f_mult(A_P, A_T, A_P_AT);              // (A*P_k_1)*A^T
    matrix3f_add(A_P_AT, Q, P_k__);               // 加过程噪声Q,A_P_AT+Q

    // 步骤3：计算卡尔曼增益 K_k = P_k'*H^T*(H*P_k'*H^T + R)^-1
    Matrix3f H_T, P_Ht, H_P_Ht, H_P_Ht_R, H_P_Ht_R_inv;
    matrix3f_transpose(H, H_T);                   // H的转置
    matrix3f_mult(P_k__, H_T, P_Ht);              // P_k' * H^T

    matrix3f_mult(H, P_k__, H_P_Ht);              // H * P_k'
    matrix3f_mult(H_P_Ht, H_T, H_P_Ht);           // (H*P_k')*H^T
    matrix3f_add(H_P_Ht, R, H_P_Ht_R);            // 加观测噪声R,H_P_Ht + R
    matrix3f_inverse(H_P_Ht_R, H_P_Ht_R_inv);     // 求逆矩阵
    matrix3f_mult(P_Ht, H_P_Ht_R_inv, K_k);       // 最终卡尔曼增益，H_P_Ht_R_inv * P_Ht

    // 步骤4：更新协方差矩阵 P_k = (I - K_k*H) * P_k'
    Matrix3f K_H, I_K_H;
    matrix3f_mult(K_k, H, K_H);                   // K_k * H
    matrix3f_sub(I, K_H, I_K_H);                  // I - K_k*H
    matrix3f_mult(I_K_H, P_k__, P_k);             // 最终协方差，I_K_H * P_k__

    // -------------------------- 4. 计算观测值Z_k（加速度计解算角度） --------------------------
    // Roll角：a tan(acc_y / acc_z)
    float acc_roll = atan2(acc_y, acc_z);
    // Pitch角：-a tan(acc_x / s q r t(acc_y *acc_y + acc_z*acc_z))
    float acc_pitch = -atan2(acc_x, sqrt(acc_y*acc_y + acc_z*acc_z));


    Z_k[0] = acc_roll;
    Z_k[1] = acc_pitch;
    Z_k[2] = 0.0f; // Y a w轴无观测值

    // -------------------------- 5. 更新状态量 X_k = X_k' + K_k*(Z_k - H*X_k') --------------------------
    Vector3f H_X, Z_HX, K_ZHX;
    matrix3f_mult_vec3f(H, X_bar_k__, H_X);        // H * X_bar_k__
    vec3f_sub(Z_k, H_X, Z_HX);                    // Z_k - H*X_bar_k__
    matrix3f_mult_vec3f(K_k, Z_HX, K_ZHX);        // K_k * (Z_k - H*X_bar_k__)
    vec3f_add(X_bar_k__, K_ZHX, X_bar_k);         // 最终估计状态

    // -------------------------- 6. 保存状态供下次循环使用 --------------------------
    memcpy(P_k_1, P_k, sizeof(Matrix3f));
    memcpy(X_bar_k_1, X_bar_k, sizeof(Vector3f));

    // -------------------------- 7. 输出解算后的欧拉角 --------------------------
    my_angle.Roll = X_bar_k[0] * 57.3; // roll
    my_angle.Pitch = X_bar_k[1] * 57.3; // pitch
//    my_angle.Yaw = X_bar_k[2] * 57.3; // y a w

}


