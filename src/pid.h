#ifndef PID_H
#define PID_H


typedef struct{
    float kp,
    ki,
    integral;
} Pid;

float pid_step(Pid *Pid, float setpoint, float measured, float dt_s);


#endif