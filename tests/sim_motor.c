#include <stdio.h>
#include "../src/motor.h"

int main(void) {
    Motor m = { .speed_rpm = 0.0f, .gain = 100.0f, .tau_s = 1.0f };

    for (int i = 1; i <= 500; i++) {
        motor_step(&m, 100.0f, 0.01f);
        if (i % 50 == 0)
            printf("t = %.1f s   vitesse = %.0f RPM\n", i * 0.01f, m.speed_rpm);
    }
    return 0;
}