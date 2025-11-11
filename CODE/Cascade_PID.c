#include "Cascade_PID.h"

Cascade_PID_place place_pid;
Cascade_PID_l l_speed_pid;
Cascade_PID_r r_speed_pid;



void Cascade_PID_place_init(void){
    place_pid.place_error = 0.0f;
    place_pid.place_last_error = 0.0f;
    place_pid.place_out = 0.0f;
    place_pid.place_last_out = 0.0f;
    place_pid.place_kp = 0.01f;
    place_pid.place_kd = 0.0f;
    place_pid.place_ki = 0.0f;
    place_pid.place_gyro_kd =angular_data.angular_velocity;
    place_pid.gyro_z = angular_data.angular_acceleration;
}

float place_pid_Update(Cascade_PID_place *place_pid,float current_yaw)//方向外环计算pid，函数输入为小车循迹的反馈误差
{
    float A= 0.8;//低通滤波系数,一般可以为0.9 or 0.8
    float error = current_yaw;
    place_pid->place_error = error;
    place_pid->place_out = place_pid->place_kp * place_pid->place_error + place_pid->place_kd * (place_pid->place_error - place_pid->place_last_error) + place_pid->place_gyro_kd * place_pid->gyro_z;//最后加上角速度kd和滤波后的Z轴角加速度
    place_pid->place_out = place_pid->place_out * A + place_pid->place_last_out * (1-A);
        place_pid->place_last_out = place_pid->place_out;//更新上一次值
    place_pid->place_last_error = place_pid->place_error;//更新上一次值
    return place_pid->place_out;
}

void Cascade_PID_L_init(void){
    // l_speed_pid.base_l_speed = motor_l.target_speed;
    l_speed_pid.l_speed_error = 0.0f;
    l_speed_pid.l_speed_last_error = 0.0f;
    l_speed_pid.l_speed_out = 0.0f;
    l_speed_pid.l_speed_last_out = 0.0f;
    l_speed_pid.l_speed_ki = 6.85f;
    l_speed_pid.l_speed_kp = 0.07f;
    l_speed_pid.l_speed_last_out = 0.0f;
}

float l_speed_pid_Update(Cascade_PID_l *speed_pid_l,float set_speed,float now_speed)
{
// float aim_speed;
// speed_pid_l->l_speed_error = aim_speed - now_speed;
    
    // 计算PID增量
    // float delta_u = speed_pid_l->l_speed_kp * (speed_pid_l->l_speed_error - speed_pid_l->l_speed_last_error)  / 0.01
    //               + speed_pid_l->l_speed_ki * speed_pid_l->l_speed_error;
    // speed_pid_l->l_speed_out = pid->last_output + delta_u;
    // l_speed_pid.l_speed_last_out = speed_pid_l->l_speed_out;
    //     speed_pid_l->l_speed_last_out = speed_pid_l->l_speed_out;//更新上一次值
    // speed_pid_l->l_speed_last_error = speed_pid_l->l_speed_error;//更新上一次值
    // return speed_pid_l->l_speed_out;

    // float A = 0.8;//低通滤波系数,一般可以为0.9 or 0.8
    float aim_speed;
    // aim_speed = set_speed +0;
    aim_speed = set_speed + place_pid.place_out;//串上方向外环的输出值，实现改变期望速度，根据实际转向调整符号
    speed_pid_l->l_speed_error = aim_speed - now_speed;
    speed_pid_l->l_speed_out += speed_pid_l->l_speed_ki * speed_pid_l->l_speed_error + speed_pid_l->l_speed_kp * (speed_pid_l->l_speed_error - speed_pid_l->l_speed_last_error);
    // speed_pid_l->l_speed_out = speed_pid_l->l_speed_out * A + speed_pid_l->l_speed_last_out * (1-A);//最后计算出速度环pwm输出，直接给电机控制函数
    speed_pid_l->l_speed_last_out = speed_pid_l->l_speed_out;//更新上一次值
    speed_pid_l->l_speed_last_error = speed_pid_l->l_speed_error;//更新上一次值
    if(speed_pid_l->l_speed_out >=6000){
        speed_pid_l->l_speed_out = 6000;
    }
    else if(speed_pid_l->l_speed_out<=-6000){
        speed_pid_l->l_speed_out = -6000;
    }
    return speed_pid_l->l_speed_out;
}

void Cascade_PID_r_init(void){
    // r_speed_pid.base_r_speed = 100.0f;
    r_speed_pid.r_speed_error = 0.0f;
    r_speed_pid.r_speed_last_error = 0.0f;
    r_speed_pid.r_speed_out = 0.0f;
    r_speed_pid.r_speed_last_out = 0.0f;
    // r_speed_pid.r_speed_ki = l_speed_pid.l_speed_ki;
    r_speed_pid.r_speed_ki =5.85f;
    // r_speed_pid.r_speed_kp = l_speed_pid.l_speed_kp;
    r_speed_pid.r_speed_kp =0.03f;
}

float r_speed_pid_Update(Cascade_PID_r *speed_pid_r,float set_speed,float now_speed)
{
    
    // float A = 0.8;//低通滤波系数,一般可以为0.9 or 0.8
    float aim_speed;
    // aim_speed = set_speed -0;
    aim_speed = set_speed - place_pid.place_out;//串上方向外环的输出值，实现改变期望速度，根据实际转向调整符号
    speed_pid_r->r_speed_error = aim_speed - now_speed;
    speed_pid_r->r_speed_out += speed_pid_r->r_speed_ki * speed_pid_r->r_speed_error + speed_pid_r->r_speed_kp * (speed_pid_r->r_speed_error - speed_pid_r->r_speed_last_error);
    // speed_pid_r->r_speed_out = speed_pid_r->r_speed_out * A + speed_pid_r->r_speed_last_out * (1-A);//最后计算出速度环pwm输出，直接给电机控制函数
    speed_pid_r->r_speed_last_out = speed_pid_r->r_speed_out;//更新上一次值
    speed_pid_r->r_speed_last_error = speed_pid_r->r_speed_error;//更新上一次值
    if(speed_pid_r->r_speed_out >=6000){
        speed_pid_r->r_speed_out = 6000;
    }
    else if(speed_pid_r->r_speed_out <=-6000){
        speed_pid_r->r_speed_out = -6000;
    }
    return speed_pid_r->r_speed_out;
}