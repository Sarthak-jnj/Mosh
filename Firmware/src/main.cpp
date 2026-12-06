#include <Arduino.h>
#include "config.h"
#include "Imu.h"
#include "PID.h"

IMUManager imu;
PIDManager pid;

void setup() {
imu.begin();
imu.calibrateMPU(1000);
pid.reset();
}

void loop() {

}

