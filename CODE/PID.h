#ifndef __PID_H
#define __PID_H
#include "NEUQ_lib_include.h"
typedef struct {
  float Kp;              // 比例增益
  float Ki;              // 积分增益
  float Kd;              // 微分增益
  float integral;        // 积分项
  float prev_error;      // 上一次误差
  float prev_measure;    // 上一次测量值
  float output_max;      // 输出最大值
  float output_min;      // 输出最小值
} PIDController;

typedef struct {
    float Kp, Ki, Kd;    // PID参数
    float last_error;     // 上一次误差
    float last_error2;    // 上上次误差
    float output_min;     // 输出增量限幅最小值
    float output_max;     // 输出增量限幅最大值
    float last_output;    // 上一次的输出值
} Incremental_PID;

extern PIDController pid;
extern Incremental_PID pid1;

/* 函数声明 */
void PID_Init(PIDController* pid);
float PID_Compute(PIDController* pid, float setpoint, float measure);
void Incremental_PID_Init(Incremental_PID* pid1);
float Incremental_PID_Update(Incremental_PID* pid1, float setpoint, float measurement, float dt);


#endif