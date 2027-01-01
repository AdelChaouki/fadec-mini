#ifndef MOTOR_H
#define MOTOR_H

typedef struct{
    float speed_rpm, 
    gain,
    tau_s;
} Motor;

void motor_step(Motor *m, float command_pct, float dt_s);

#endif
