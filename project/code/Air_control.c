//#include "zf_common_headfile.h"
//
////----------------------------------------------------------------------------------------------------
//// Definitions
//float I_angle = 0;
//
//float Kp 	=	10.0f;//10.0f					// proportional gain governs rate of convergence to accelerometer/magnetometer
//float Ki	=	0.01f;//0.01f				        // integral gain governs rate of convergence of gyroscope biases
//#define halfT 0.0025		// half the sample period
//#define EXPECTED_GRAVITY 9.80665f   // 假设单位是g
////---------------------------------------------------------------------------------------------------
//// Variable definitions
//float q0 = 1, q1 = 0, q2 = 0, q3 = 0;	// quaternion elements representing the estimated orientation
//float q0_last = 1, q1_last = 0, q2_last = 0, q3_last = 0;
//float exInt = 0, eyInt = 0, ezInt = 0;	// scaled integral error
//air_imu_ air_imu;
//typedef struct {
//    float value;
//    float alpha;
//}LowPassFilter;
//
//LowPassFilter acc_filters[3], gyro_filters[3];
//
////---------------------------------------------------------------------------------------------------
//// Aircraft pid definitions
//float Pitch, Roll, Yaw;
//float pitch_des, roll_des, yaw_des;
//int Motor_INIT, Motor_MAX;
//
////---------------------------------------------------------------------------------------------------
//// Control variants
//float Kp_OuterLoop_Pitch, Ki_OuterLoop_Pitch, Kd_OuterLoop_Pitch;			// Outer loop PID para
//float Kp_InnerLoop_Pitch, Ki_InnerLoop_Pitch, Kd_InnerLoop_Pitch;			// Inner loop PID para
//
//float Angle_Rad_Pitch, Angular_Velocity_Rad_Pitch;		// Current angle & angluar velocity // radius
//float Angle_Rad_Last_Pitch = 0;		// Last time angle storage // radius
//float Angle_Rad_Acc_Pitch;		// Angle integral // radius
//float Angle_Rad_Des_Pitch;
//
//float Output_OuterLoop_Pitch;		// Outer loop output - Angular velocity expectation
//
//float Angular_Velocity_Rad_Acc_Pitch;		// Angular velocity integral // radius
//float Angular_Velocity_Rad_Last_Pitch = 0;	// Last time angular velocity
//float Output_OuterLoop_Last_Pitch = 0;			// Last time outerloop output - Angular velocity expectation
//
//float f_ut_Pitch;								// Control quantity output - Inner loop output
//float f_Lambda_Pitch;						// Control coefficient
//float f_Lock_Pitch;							// Yaw lock pitch angle
//
//////////////////////////////////////////////////////////////////////////////////////////////////////////////
//float Kp_OuterLoop_Roll, Ki_OuterLoop_Roll, Kd_OuterLoop_Roll;			// Outer loop PID para
//float Kp_InnerLoop_Roll, Ki_InnerLoop_Roll, Kd_InnerLoop_Roll;			// Inner loop PID para
//
//float Angle_Rad_Roll, Angular_Velocity_Rad_Roll;		// Current angle & angluar velocity // radius
//float Angle_Rad_Last_Roll = 0;		// Last time angle storage // radius
//float Angle_Rad_Acc_Roll;		// Angle integral // radius
//float Angle_Rad_Des_Roll;
//
//float Output_OuterLoop_Roll;		// Outer loop output - Angular velocity expectation
//
//float Angular_Velocity_Rad_Acc_Roll;		// Angular velocity integral // radius
//float Angular_Velocity_Rad_Last_Roll = 0;	// Last time angular velocity
//float Output_OuterLoop_Last_Roll = 0;			// Last time outerloop output - Angular velocity expectation
//
//float f_ut_Roll;								// Control quantity output - Inner loop output
//float f_Lambda_Roll;						// Control coefficient
//float f_Lock_Roll;							// Yaw lock roll angle
//
//
//// Control variants
//float Kp_OuterLoop_Yaw, Ki_OuterLoop_Yaw, Kd_OuterLoop_Yaw;			// Outer loop PID para
//float Kp_InnerLoop_Yaw, Ki_InnerLoop_Yaw, Kd_InnerLoop_Yaw;			// Inner loop PID para
//
//float Angle_Rad_Yaw, Angular_Velocity_Rad_Yaw;		// Current angle & angluar velocity // radius
//float Angle_Rad_Last_Yaw = 0;		// Last time angle storage // radius
//float Angle_Rad_Acc_Yaw;		// Angle integral // radius
//float Angle_Rad_Des_Yaw;
//
//float Output_OuterLoop_Yaw;		// Outer loop output - Angular velocity expectation
//
//float Angular_Velocity_Rad_Acc_Yaw;		// Angular velocity integral // radius
//float Angular_Velocity_Rad_Last_Yaw = 0;	// Last time angular velocity
//float Output_OuterLoop_Last_Yaw = 0;			// Last time outerloop output - Angular velocity expectation
//
//float f_ut_Yaw;								// Control quantity output - Inner loop output
//float f_Lambda_Yaw;						// Control coefficient
//float f_Lambda_Yaw_Co;				// Yaw lock ratio counterback
//
//
//float PWM_1, PWM_2, PWM_3, PWM_4;
//
//float CCR_Pitch_Motor_1,CCR_Pitch_Motor_2,CCR_Pitch_Motor_3,CCR_Pitch_Motor_4;
//float CCR_Roll_Motor_1,CCR_Roll_Motor_2,CCR_Roll_Motor_3,CCR_Roll_Motor_4;
//float CCR_Yaw_Motor_1,CCR_Yaw_Motor_2,CCR_Yaw_Motor_3,CCR_Yaw_Motor_4;
//
//long Set_Width;
//
/////////////////////////////////////////////////////////////////////////////////////
////////////////////////// CONTROL PARA INITIALIZATION //////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
//
//float constrain_float(float exInt,float neg_max,float ops_max)
//{
//  if(exInt<=neg_max)
//  {
//    exInt = neg_max;
//    return exInt;
//  }
//  else if (exInt >= ops_max)
//  {
//    exInt = ops_max;
//    return exInt;
//  }
//  else
//    return exInt;
//}
//
//void PID_Limit(void)
//{
//	int PWM_LOW, PWM_HIGH;
//	
//	PWM_LOW = Motor_PWM_MIN + Motor_PWM_IDLE;
//	PWM_HIGH = Motor_MAX;
//	
//	value_limit(PWM_1, PWM_LOW, PWM_HIGH);
//	value_limit(PWM_2, PWM_LOW, PWM_HIGH);
//	value_limit(PWM_3, PWM_LOW, PWM_HIGH);
//	value_limit(PWM_4, PWM_LOW, PWM_HIGH);
//	
//}
//
//void PID_Init(void)
//{
//	Motor_INIT = 3600;
//	Motor_MAX = 4200;
//	
//	CCR_Pitch_Motor_1 = Motor_INIT;
//	CCR_Pitch_Motor_2 = Motor_INIT;
//	CCR_Pitch_Motor_3 = Motor_INIT;
//	CCR_Pitch_Motor_4 = Motor_INIT;
//	
//	CCR_Roll_Motor_1 = Motor_INIT;
//	CCR_Roll_Motor_2 = Motor_INIT;
//	CCR_Roll_Motor_3 = Motor_INIT;
//	CCR_Roll_Motor_4 = Motor_INIT;
//
//	CCR_Yaw_Motor_1 = Motor_INIT;
//	CCR_Yaw_Motor_2 = Motor_INIT;
//	CCR_Yaw_Motor_3 = Motor_INIT;
//	CCR_Yaw_Motor_4 = Motor_INIT;
//	
//	Kp_OuterLoop_Pitch = 6;
//	Ki_OuterLoop_Pitch = 0.1;		
//	Kd_OuterLoop_Pitch = 0.0;
// 	
//    Kp_InnerLoop_Pitch = 4;
//	Ki_InnerLoop_Pitch = 0.1;		
//	Kd_InnerLoop_Pitch = 0.1;
//	
//	Angle_Rad_Acc_Pitch = 0.0;
//	Angle_Rad_Last_Pitch = 0.0;
//	Angular_Velocity_Rad_Acc_Pitch = 0.0;
//	
//	f_Lambda_Pitch = 15000.0;		//60
//	
//////////////////////////////////////////////
//	
//	Kp_OuterLoop_Roll = 6;
//	Ki_OuterLoop_Roll = 0.1;
//	Kd_OuterLoop_Roll = 0.0;
//	
//    Kp_InnerLoop_Roll = 4;	
//	Ki_InnerLoop_Roll = 0.1;
//	Kd_InnerLoop_Roll = 0.1;	
//	
//	Angle_Rad_Acc_Roll = 0.0;
//	Angle_Rad_Last_Roll = 0.0;
//	Angular_Velocity_Rad_Acc_Roll = 0.0;
//	
//	f_Lambda_Roll = 15000;		//60
//	
//////////////////////////////////////////////
//	
//	Kp_OuterLoop_Yaw = 3.0;	
//	Ki_OuterLoop_Yaw = 0.6;
//	Kd_OuterLoop_Yaw = 0;
//	
//	Kp_InnerLoop_Yaw = 15;	
//	Ki_InnerLoop_Yaw = 0.3;
//	Kd_InnerLoop_Yaw = 0.3;
//	
//	Angle_Rad_Acc_Yaw = 0.0;
//	Angle_Rad_Last_Yaw = 0.0;
//	Angular_Velocity_Rad_Acc_Yaw = 0.0;
//	
//	f_Lambda_Yaw = 15000.0;	//60
//	
//	Set_Width = (Motor_INIT - Motor_PWM_MIN) * (Motor_INIT - Motor_PWM_MIN);
//}
//
//
////---------------------------------------------------------------------------------------------------
//// Functions
//
//float LowPass_Filter(LowPassFilter* filter, float input) 
//{
//    filter->value = filter->alpha * input + (1.0f - filter->alpha) * filter->value;
//    return filter->value;
//}
//
//void Init_Filters(void) {
//    for(int i = 0; i < 3; i++) {
//        acc_filters[i].alpha = 0.3f;   // 加速度计滤波系数
//        gyro_filters[i].alpha = 0.1f;  // 陀螺仪滤波系数
//        acc_filters[i].value = 0;
//        gyro_filters[i].value = 0;
//    }
//}
//void IMU_Init(void) {
//    imu660ra_init();
//    // 初始化所有变量为0
//    air_imu.acc_x = 0;
//    air_imu.acc_y = 0;
//    air_imu.acc_z = 0;
//    air_imu.gyro_x = 0;
//    air_imu.gyro_y = 0;
//    air_imu.gyro_z = 0;
//    air_imu.Pitch = 0;
//    air_imu.Roll = 0;
//    air_imu.Yaw = 0;
//    air_imu.real_acc_x = 0; air_imu.real_acc_y = 0; air_imu.real_acc_z = 0;
//    air_imu.gyro_bias_x = 0;air_imu.gyro_bias_y = 0;air_imu.gyro_bias_z = 0;
//    air_imu.acc_bias_x = 0;air_imu.acc_bias_y = 0;air_imu.acc_bias_z = 0;
//    
//    float gyro_x_sum = 0, gyro_y_sum = 0, gyro_z_sum = 0;
//    float acc_x_sum = 0, acc_y_sum = 0, acc_z_sum = 0;
//    
//    for(uint16_t i = 0; i < 1000; i++) {
//        imu660ra_get_acc(); 
//        imu660ra_get_gyro();
//        air_imu.real_acc_x = imu660ra_acc_transition(imu660ra_acc_x); 
//        air_imu.real_acc_y = imu660ra_acc_transition(imu660ra_acc_y); 
//        air_imu.real_acc_z = imu660ra_acc_transition(imu660ra_acc_z); 
//        air_imu.real_gyro_x = imu660ra_gyro_transition(imu660ra_gyro_x);
//        air_imu.real_gyro_y = imu660ra_gyro_transition(imu660ra_gyro_y);
//        air_imu.real_gyro_z = imu660ra_gyro_transition(imu660ra_gyro_z);
//        // 累加用于计算平均值
//        gyro_x_sum += air_imu.real_gyro_x;
//        gyro_y_sum += air_imu.real_gyro_y;
//        gyro_z_sum += air_imu.real_gyro_z;
//        acc_x_sum += air_imu.real_acc_x;
//        acc_y_sum += air_imu.real_acc_y;
//        acc_z_sum += air_imu.real_acc_z;
//        system_delay_ms(1);
//    }
//    
//    // 计算零偏
//    air_imu.gyro_bias_x = gyro_x_sum / 1000.0f;
//    air_imu.gyro_bias_y = gyro_y_sum / 1000.0f;
//    air_imu.gyro_bias_z = gyro_z_sum / 1000.0f;
//    air_imu.acc_bias_x = acc_x_sum / 1000.0f;
//    air_imu.acc_bias_y = acc_y_sum / 1000.0f;
//    air_imu.acc_bias_z = (acc_z_sum / 1000.0f) - EXPECTED_GRAVITY;
//    system_delay_ms(100);
//    // 注意：Z轴加速度计校准
//    // 静止时az应该约等于1g（或9.8m/s2）
//    // 如果你需要az零偏，可以添加：
//    // air_imu.acc_z_bias = acc_z_sum/1000.0f - 1.0f; // 减去重力
//}
//void IMU_Process_RealTime_Data(void) {
//    // 1. 读取原始数据
//    imu660ra_get_acc();
//    imu660ra_get_gyro();
//    
//    // 2. 加速度计处理
//    // a. 转换到物理单位
//    float ax_raw = imu660ra_acc_transition(imu660ra_acc_x);
//    float ay_raw = imu660ra_acc_transition(imu660ra_acc_y);
//    float az_raw = imu660ra_acc_transition(imu660ra_acc_z);
//    
//    // b. 去零偏
//    ax_raw = ax_raw - air_imu.acc_bias_x;
//    ay_raw = ay_raw - air_imu.acc_bias_y;
//    az_raw = az_raw - air_imu.acc_bias_z;
//    
//    // c. 低通滤波
//    air_imu.acc_x = LowPass_Filter(&acc_filters[0], ax_raw);
//    air_imu.acc_y = LowPass_Filter(&acc_filters[1], ay_raw);
//    air_imu.acc_z = LowPass_Filter(&acc_filters[2], az_raw);
//    
//    // 保存实时原始值（未滤波）
//    air_imu.real_acc_x = ax_raw;
//    air_imu.real_acc_y = ay_raw;
//    air_imu.real_acc_z = az_raw;
//    
//    // 3. 陀螺仪处理
//    // a. 转换到 °/s
//    float gx_raw = imu660ra_gyro_transition(imu660ra_gyro_x);
//    float gy_raw = imu660ra_gyro_transition(imu660ra_gyro_y);
//    float gz_raw = imu660ra_gyro_transition(imu660ra_gyro_z);
//      
//    air_imu.real_gyro_x = gx_raw;
//    air_imu.real_gyro_y = gy_raw;
//    air_imu.real_gyro_z = gz_raw;
//    
//    // b. 去零偏
//    gx_raw = gx_raw - air_imu.gyro_bias_x;
//    gy_raw = gy_raw - air_imu.gyro_bias_y;
//    gz_raw = gz_raw - air_imu.gyro_bias_z;
//    
//    // c. 转换为 rad/s（IMU_update需要）
//    float gx_rad = gx_raw * PI/180;
//    float gy_rad = gy_raw * PI/180;
//    float gz_rad = gz_raw * PI/180;
//    
//    // d. 低通滤波
//    air_imu.gyro_x = LowPass_Filter(&gyro_filters[0], gx_rad);
//    air_imu.gyro_y = LowPass_Filter(&gyro_filters[1], gy_rad);
//    air_imu.gyro_z = LowPass_Filter(&gyro_filters[2], gz_rad);
//    
//}
//void IMU_update(float gx, float gy, float gz, float ax, float ay, float az,float* pitch,float* roll,float* yaw) 
//{
//	float norm;
//	float vx, vy, vz;
//	float ex, ey, ez;         
//	
//	// normalise the measurements
//	norm = sqrt(ax*ax + ay*ay + az*az);   
//	if(norm >= 0.01)
//	{	
//		ax = ax / norm;
//		ay = ay / norm;
//		az = az / norm;  
//	}
//	else
//	{
//		ax=0; ay=0; az=0;
//	}
//	
//	// estimated direction of gravity
//	vx = 2*(q1*q3 - q0*q2);
//	vy = 2*(q0*q1 + q2*q3);
//	vz = q0*q0 - q1*q1 - q2*q2 + q3*q3;
//	
//	// error is sum of cross product between reference direction of field and direction measured by sensor
//	ex = (ay*vz - az*vy);
//	ey = (az*vx - ax*vz);
//	ez = (ax*vy - ay*vx);
//	
//	// integral error scaled integral gain
//	exInt = exInt + ex*Ki*2.0*halfT;
//	eyInt = eyInt + ey*Ki*2.0*halfT;
//	ezInt = ezInt + ez*Ki*2.0*halfT;
//	
//	// adjusted gyroscope measurements
//	gx = gx + Kp*ex + exInt;
//	gy = gy + Kp*ey + eyInt;
//	gz = gz + Kp*ez + ezInt;
//	
//	// integrate quaternion rate and normalise
//	q0 = q0_last + (-q1_last*gx - q2_last*gy - q3_last*gz)*halfT;
//	q1 = q1_last + (q0_last*gx + q2_last*gz - q3_last*gy)*halfT;
//	q2 = q2_last + (q0_last*gy - q1_last*gz + q3_last*gx)*halfT;
//	q3 = q3_last + (q0_last*gz + q1_last*gy - q2_last*gx)*halfT;  
//	
//	// normalise quaternion
//	norm = sqrt(q0*q0 + q1*q1 + q2*q2 + q3*q3);
//	if (norm >= 0.01)
//	{
//		q0 = q0 / norm;
//		q1 = q1 / norm;
//		q2 = q2 / norm;
//		q3 = q3 / norm;
//	}
//	else
//	{
//		q0=1; q1=0; q2=0; q3=0;
//	}
//
//	// Calculate Euler angles
//	*pitch = asin(-2 * q1 * q3 + 2 * q0* q2)* 57.3;
//	*roll  = atan2(2 * q2 * q3 + 2 * q0 * q1, -2 * q1 * q1 - 2 * q2* q2 + 1)* 57.3;
//	*yaw   = atan2(2*(q1*q2 + q0*q3),q0*q0+q1*q1-q2*q2-q3*q3) * 57.3;
//
//	q0_last = q0;
//	q1_last = q1;
//	q2_last = q2;
//	q3_last = q3;
//	
//}
//
//void Aircraft_control(void)
//{
//    // 1. 处理IMU数据
//    IMU_Process_RealTime_Data();
//    
//    // 2. 更新姿态
//    IMU_update(air_imu.gyro_x, air_imu.gyro_y, air_imu.gyro_z,
//               air_imu.acc_x, air_imu.acc_y, air_imu.acc_z,
//               &air_imu.Pitch, &air_imu.Roll, &air_imu.Yaw);
//    
//    // 3. 现在可以使用姿态数据
//    Pitch = air_imu.Pitch;    // 度
//    Roll = air_imu.Roll;      // 度
//    Yaw = air_imu.Yaw; 
//    
//    // 4. 角速度（rad/s）
////    float pitch_rate = air_imu.gyro_y;
////    float roll_rate = air_imu.gyro_x;
////    float yaw_rate = air_imu.gyro_z;
//    float f_Pos;
//    float f_Neg;
//    ///////////////////////////////// Control law starts
//    //  Add your own codes below
//    
//    ///// Pitch control
//    Angle_Rad_Pitch = pitch * 3.1416 / 180.0;
//    Angular_Velocity_Rad_Pitch = air_imu.gyro_y;
//    Angle_Rad_Des_Pitch = pitch_des * 3.1416 / 180.0;
//    
//    Angle_Rad_Acc_Pitch += 0.5*(Angle_Rad_Pitch + Angle_Rad_Last_Pitch)*CONTROL_INTER;
//    Output_OuterLoop_Pitch = -Kp_OuterLoop_Pitch * Angle_Rad_Pitch-Ki_OuterLoop_Pitch*Angle_Rad_Acc_Pitch;
//    
//    Angular_Velocity_Rad_Acc_Pitch += 0.5 * (Angular_Velocity_Rad_Pitch - Output_OuterLoop_Pitch + Angular_Velocity_Rad_Last_Pitch - Output_OuterLoop_Last_Pitch) * CONTROL_INTER;
//    
//    f_ut_Pitch = - Kp_InnerLoop_Pitch * (Angular_Velocity_Rad_Pitch - Output_OuterLoop_Pitch)
//                                                            - Ki_InnerLoop_Pitch * Angular_Velocity_Rad_Acc_Pitch
//                                                            - Kd_InnerLoop_Pitch * (Angular_Velocity_Rad_Pitch - Output_OuterLoop_Pitch
//                                                            -Angular_Velocity_Rad_Last_Pitch+ Output_OuterLoop_Last_Pitch) / CONTROL_INTER;
//    f_ut_Pitch *= f_Lambda_Pitch;
//    
//    f_Pos = Set_Width + f_ut_Pitch;
//    f_Neg = Set_Width - f_ut_Pitch;
//    value_limit(f_Pos, 0, f_Pos);
//    value_limit(f_Neg, 0, f_Neg);
//    
//    CCR_Pitch_Motor_2 = sqrt(f_Pos) + Motor_PWM_MIN;
//    CCR_Pitch_Motor_3 = sqrt(f_Pos) + Motor_PWM_MIN;
//    CCR_Pitch_Motor_1 = sqrt(f_Neg) + Motor_PWM_MIN;
//    CCR_Pitch_Motor_4 = sqrt(f_Neg) + Motor_PWM_MIN;
//    
//    ///// Roll control
//    Angle_Rad_Roll = roll * 3.1416 / 180.0;
//    Angular_Velocity_Rad_Roll = air_imu.gyro_x;
//    Angle_Rad_Des_Roll = roll_des * 3.1416 / 180.0;
//       
//    
//    Angle_Rad_Acc_Roll += 0.5*(Angle_Rad_Roll + Angle_Rad_Last_Roll)*CONTROL_INTER;
//    Output_OuterLoop_Roll = -Kp_OuterLoop_Roll * Angle_Rad_Roll-Ki_OuterLoop_Roll*Angle_Rad_Acc_Roll;
//    
//    Angular_Velocity_Rad_Acc_Roll += 0.5 * (Angular_Velocity_Rad_Roll - Output_OuterLoop_Roll + Angular_Velocity_Rad_Last_Roll - Output_OuterLoop_Last_Roll) * CONTROL_INTER;
//    
//    f_ut_Roll = - Kp_InnerLoop_Roll * (Angular_Velocity_Rad_Roll - Output_OuterLoop_Roll)
//                                                            - Ki_InnerLoop_Roll * Angular_Velocity_Rad_Acc_Roll
//                                                            - Kd_InnerLoop_Roll * (Angular_Velocity_Rad_Roll - Output_OuterLoop_Roll
//                                                            -Angular_Velocity_Rad_Last_Roll+ Output_OuterLoop_Last_Roll) / CONTROL_INTER;
//    f_ut_Roll *= f_Lambda_Roll;
//    
//    f_Pos = Set_Width + f_ut_Roll;
//    f_Neg = Set_Width - f_ut_Roll;
//    value_limit(f_Pos, 0, f_Pos);
//    value_limit(f_Neg, 0, f_Neg);
//    CCR_Roll_Motor_3 = sqrt(f_Neg) + Motor_PWM_MIN;
//    CCR_Roll_Motor_1 = sqrt(f_Pos) + Motor_PWM_MIN;
//    CCR_Roll_Motor_4 = sqrt(f_Neg) + Motor_PWM_MIN;
//    CCR_Roll_Motor_2 = sqrt(f_Pos) + Motor_PWM_MIN;
//    
/////// Yaw control
//    Angle_Rad_Yaw = Yaw * 3.1416 / 180.0;
//    Angular_Velocity_Rad_Yaw = air_imu.gyro_z;
//    Angle_Rad_Des_Yaw = yaw_des * 3.1416 / 180.0;
//
//    Angle_Rad_Acc_Yaw += 0.5*(Angle_Rad_Yaw + Angle_Rad_Last_Yaw)*CONTROL_INTER;
//    Output_OuterLoop_Yaw = -Kp_OuterLoop_Yaw * Angle_Rad_Yaw-Ki_OuterLoop_Yaw*Angle_Rad_Acc_Yaw;
//    
//    Angular_Velocity_Rad_Acc_Yaw += 0.5 * (Angular_Velocity_Rad_Yaw - Output_OuterLoop_Yaw + Angular_Velocity_Rad_Last_Yaw - Output_OuterLoop_Last_Yaw) * CONTROL_INTER;
//    
//    f_ut_Yaw = - Kp_InnerLoop_Yaw * (Angular_Velocity_Rad_Yaw - Output_OuterLoop_Yaw)
//                                                            - Ki_InnerLoop_Yaw * Angular_Velocity_Rad_Acc_Yaw
//                                                            - Kd_InnerLoop_Yaw * (Angular_Velocity_Rad_Yaw - Output_OuterLoop_Yaw
//                                                            -Angular_Velocity_Rad_Last_Yaw+ Output_OuterLoop_Last_Yaw) / CONTROL_INTER;
//    f_ut_Yaw *= f_Lambda_Yaw;
//       
//    //  Add your own codes above
//
//    //偏航
//    f_Pos = Set_Width + f_ut_Yaw;
//    f_Neg = Set_Width - f_ut_Yaw;
//    value_limit(f_Pos, 0, f_Pos);
//    value_limit(f_Neg, 0, f_Neg);
//    CCR_Yaw_Motor_2 = sqrt(f_Neg) + Motor_PWM_MIN;
//    CCR_Yaw_Motor_1 = sqrt(f_Pos) + Motor_PWM_MIN;
//    CCR_Yaw_Motor_3 = sqrt(f_Pos) + Motor_PWM_MIN;
//    CCR_Yaw_Motor_4 = sqrt(f_Neg) + Motor_PWM_MIN;
//    
//    //最终控制
//    PWM_1 = CCR_Pitch_Motor_1 + CCR_Roll_Motor_1 + CCR_Yaw_Motor_1 - 2 * Motor_INIT;
//    PWM_2 = CCR_Pitch_Motor_2 + CCR_Roll_Motor_2 + CCR_Yaw_Motor_2 - 2 * Motor_INIT;
//    PWM_3 = CCR_Pitch_Motor_3 + CCR_Roll_Motor_3 + CCR_Yaw_Motor_3 - 2 * Motor_INIT;
//    PWM_4 = CCR_Pitch_Motor_4 + CCR_Roll_Motor_4 + CCR_Yaw_Motor_4 - 2 * Motor_INIT;
// 
//    Angle_Rad_Last_Pitch = Angle_Rad_Pitch;
//    Angular_Velocity_Rad_Last_Pitch = Angular_Velocity_Rad_Pitch;
//    Output_OuterLoop_Last_Pitch = Output_OuterLoop_Pitch;
//    
//    Angle_Rad_Last_Roll = Angle_Rad_Roll;
//    Angular_Velocity_Rad_Last_Roll = Angular_Velocity_Rad_Roll;
//    Output_OuterLoop_Last_Roll = Output_OuterLoop_Roll;
//    
//    Angle_Rad_Last_Yaw = Angle_Rad_Yaw;
//    Angular_Velocity_Rad_Last_Yaw = Angular_Velocity_Rad_Yaw;
//    Output_OuterLoop_Last_Yaw = Output_OuterLoop_Yaw;
//    
//    ///// Evoke motors
//    PID_Limit();
//    
////    M1 = PWM_1;
////    M2 = PWM_2;
////    M3 = PWM_3;
////    M4 = PWM_4;
//	
//}
