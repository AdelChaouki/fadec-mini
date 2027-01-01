CC     = gcc
CFLAGS = -Wall -Wextra

.PHONY: test motor pid

test: motor pid

motor: sim_motor.exe
	./sim_motor.exe

pid: sim_pid.exe
	./sim_pid.exe

sim_motor.exe: src/motor.c src/motor.h tests/sim_motor.c
	$(CC) $(CFLAGS) src/motor.c tests/sim_motor.c -o sim_motor.exe

sim_pid.exe: src/motor.c src/motor.h src/pid.c src/pid.h tests/sim_pid.c
	$(CC) $(CFLAGS) src/motor.c src/pid.c tests/sim_pid.c -o sim_pid.exe