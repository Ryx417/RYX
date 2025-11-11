#ifndef CODE_PID_H_
#define CODE_PID_H_
#include "../Library/NEUQ_lib/NEUQ_lib_include.h"

// extern float place_errorplace;
// extern float place_last_errorplace;
// extern float place_outplace;
// extern float place_last_outplace;
// extern float place_kpplace;
// extern float place_kdplace;

// extern float base_l_speed;
// extern float l_speed_error;
// extern float l_speed_last_error;
// extern float l_speed_out;
// extern float l_speed_last_out;
// extern float l_speed_ki;
// extern float l_speed_kp;

// extern float base_r_speed;
// extern float r_speed_error;
// extern float r_speed_last_error;
// extern float r_speed_out;
// extern float r_speed_last_out;
// extern float r_speed_ki;
// extern float r_speed_kp;

typedef struct {
    float place_error;
    float place_last_error;
    float place_out;
    float place_last_out;
    float place_kp;
    float place_kd;
    float place_ki;
    float place_gyro_kd;
    float gyro_z; //陀螺仪z轴角速度反馈值,需要在主程序中更新
} Cascade_PID_place;

typedef struct {
    float base_l_speed;
    float l_speed_error;
    float l_speed_last_error;
    float l_speed_out;
    float l_speed_last_out;
    float l_speed_ki;
    float l_speed_kp;
    float l_speed_kd;
} Cascade_PID_l;
typedef struct {
    float base_r_speed;
    float r_speed_error;
    float r_speed_last_error;
    float r_speed_out;
    float r_speed_last_out;
    float r_speed_ki;
    float r_speed_kp;
    float r_speed_kd;
} Cascade_PID_r;

extern Cascade_PID_place place_pid;
extern Cascade_PID_l l_speed_pid;
extern Cascade_PID_r r_speed_pid;

void Cascade_PID_place_init(void);
void Cascade_PID_L_init(void);
void Cascade_PID_r_init(void);
float place_pid_Update(Cascade_PID_place *place_pid,float error);
float l_speed_pid_Update(Cascade_PID_l *l_speed_pid,float aim_speed,float now_speed);
float r_speed_pid_Update(Cascade_PID_r *r_speed_pid,float aim_speed,float now_speed);
void Incremental_PID_l_Init(Cascade_PID_l *l_speed_pid);
float Incremental_PID_l_Update(Cascade_PID_l *l_speed_pid_l,float setpoint, float measurement, float dt);

#endif /* CODE_PID_H_ */