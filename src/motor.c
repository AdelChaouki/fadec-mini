#include "motor.h"

void motor_step(Motor *m, float command_pct, float dt_s){
    float cible  = m->gain * command_pct;
    m->speed_rpm += (cible - m->speed_rpm) * dt_s / m->tau_s;
}