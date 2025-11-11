#include "PID.h"

// PIDController pid;
// /* PID初始化 */
// void PID_Init(PIDController* pid) {
//   pid->Kp = 5;
//   pid->Ki = 4;
//   pid->Kd = 12;
//   pid->integral = 0.0;
//   pid->prev_error = 0.0;
//   pid->prev_measure = 0.0;
//   pid->output_max = 10000.0;
//   pid->output_min = 0.0;
// }

// /* PID计算 */
// float PID_Compute(PIDController* pid, float setpoint, float measure) {
//   // 计算误差
//   float error = setpoint - measure;
  
//   // 比例项
//   float P = pid->Kp * error;
  
//   // 积分项（带抗饱和）
//   pid->integral += error;
  
//   // 积分限幅
//   if (pid->integral > (pid->output_max - P) / pid->Ki)
//     pid->integral = (pid->output_max - P) / pid->Ki;
//   if (pid->integral < (pid->output_min - P) / pid->Ki)
//     pid->integral = (pid->output_min - P) / pid->Ki;
  
//   float I = pid->Ki * pid->integral;
  
//   // 微分项（对测量值微分，减少设定值突变的影响）
//   float derivative = measure - pid->prev_measure;
//   float D = -pid->Kd * derivative;
  
//   // 保存当前状态
//   pid->prev_error = error;
//   pid->prev_measure = measure;
  
//   // 计算输出
//   float output = P + I + D;
  
//   // 输出限幅
//   if (output > pid->output_max) output = pid->output_max;
//   if (output < pid->output_min) output = pid->output_min;
  
//   return output;
// }

// // // 增量式PID控制器结构体
Incremental_PID  pid1;

 void Incremental_PID_Init(Incremental_PID* pid1) {
    pid1->Kp = 4.0f;
    pid1->Ki = 5.0f;
    pid1->Kd = 0.0f;
    pid1->last_error = 0.0f;
    pid1->last_error2 = 0.0f;
    pid1->output_min = -100.0f; // 输出增量最小值
    pid1->output_max = 100.0f;  // 输出增量最大值
    pid1->last_output = 0.0f;
  }

extern float Incremental_PID_Update(Incremental_PID* pid, float setpoint, float measurement, float dt) {
    // 计算当前误差
    float error = setpoint - measurement;
    
    // 计算PID增量
    float delta_u = pid->Kp * (error - pid->last_error)  / dt
                  + pid->Ki * error
                  + pid->Kd * (error - 2 * pid->last_error + pid->last_error2) / dt / dt;
    // 更新历史误差
    // pid->last_error2 = pid->last_error;
    // pid->last_error = error;
    // 输出增量限幅
    // delta_u = (delta_u < pid->output_min) ? pid->output_min : last
    //          (delta_u > pid->output_max) ? pid->output_max : delta_u;
    // 计算实际输出值
    float output = pid->last_output + delta_u;
    if (output > 10000){
        output = 10000;
    }
    // 更新历史误差
    pid->last_error2 = pid->last_error;
    pid->last_error = error;
    pid->last_output = output;

    return output;
}
