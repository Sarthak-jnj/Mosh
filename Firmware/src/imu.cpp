#include "imu.h"
#include "config.h"
#include <Wire.h>

bool IMUManager::begin() {
    Wire.begin(PIN_SDA, PIN_SCL);   
    Wire.setClock(400000); 

    uint8_t WhoAmI = 0;
    readRegisters(0x75, 1, &WhoAmI);
    if (WhoAmI == 0xFF || WhoAmI == 0x00) {
        return false;
    }

    writeRegister(0x6B, 0x00); // Wake up the MPU6050
    delay(50);
    writeRegister(0x1A, 0x03); //DLPF
    writeRegister(0x1B, 0x08); // gyro +/- 500 deg/s 
    writeRegister(0x1C, 0x10); // accel +/- 8g

    return true;
}