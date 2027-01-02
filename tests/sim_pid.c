#include <stdio.h>
#include "../src/motor.h"
#include "../src/pid.h"

int main(void) {
    Motor m = { .speed_rpm = 0.0f, .gain = 100.0f, .tau_s = 1.0f };
    Pid pid = { .kp = 0.05f, .ki = 0.1f };
    float setpoint = 5000.0f;

    for (int i = 1; i <= 300; i++) {
        float command = pid_step(&pid, setpoint, m.speed_rpm, 0.01f);
        motor_step(&m, command, 0.01f);
        if (i % 20 == 0)
            printf("t = %.1f s   commande = %5.1f %%   vitesse = %.0f RPM\n",
                   i * 0.01f, command, m.speed_rpm);
    }
    return 0;
}