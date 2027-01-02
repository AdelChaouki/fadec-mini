#include "pid.h"

float pid_step(Pid *pid, float setpoint, float measured, float dt_s){
    float error = setpoint - measured;
    float temp_integral = pid->integral + error * dt_s;
    float command = pid->kp * error + pid->ki * temp_integral;
    if(command>100){
        command = 100;
    }
    else if (command < 0){
        command = 0;
    }
    else{
        pid->integral = temp_integral;
    }
    return command;
}