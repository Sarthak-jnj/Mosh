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
    writeRegister(0x1B, 0x10); // gyro +/- 1000 deg/s 
    writeRegister(0x1C, 0x10); // accel +/- 8g
    Wire.endtransmission();

    return true;
}

bool IMUManager::GetIMUdata(){
    int16_t AcX, AcY, AcZ, Tmp, GyX, GyY, GyZ;

    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x3B); 
    Wire.endTransmission(false);
    if (Wire.requestFrom(MPU_ADDR, 14, true) != 14) {
        return false;
    }

    AcX = Wire.read() << 8 | Wire.read();
    AcY = Wire.read() << 8 | Wire.read();
    AcZ = Wire.read() << 8 | Wire.read();
    Tmp = Wire.read() << 8 | Wire.read();
    GyX = Wire.read() << 8 | Wire.read();
    GyY = Wire.read() << 8 | Wire.read();
    GyZ = Wire.read() << 8 | Wire.read();

    AccelX = AcX / 4096.0f;
    AccelY = AcY / 4096.0f;
    AccelZ = AcZ / 4096.0f; 
    GyroX = GyX / 32.768f;  
    GyroY = GyY / 32.768f;
    GyroZ = GyZ / 32.768f;

    AccelX_smooth = AccelX_smooth * Ax_CORRECTION_COEFFICIENT + AccelX * (1.0f - Ax_CORRECTION_COEFFICIENT);
    AccelY_smooth = AccelY_smooth * Ay_CORRECTION_COEFFICIENT + AccelY * (1.0f - Ay_CORRECTION_COEFFICIENT);
    AccelZ_smooth = AccelZ_smooth * Az_CORRECTION_COEFFICIENT + AccelZ * (1.0f - Az_CORRECTION_COEFFICIENT);
    GyroX_smooth = GyroX_smooth * Gx_CORRECTION_COEFFICIENT + GyroX * (1.0f - Gx_CORRECTION_COEFFICIENT);
    GyroY_smooth = GyroY_smooth * Gy_CORRECTION_COEFFICIENT + GyroY * (1.0f - Gy_CORRECTION_COEFFICIENT);
    GyroZ_smooth = GyroZ_smooth * Gz_CORRECTION_COEFFICIENT + GyroZ * (1.0f - Gz_CORRECTION_COEFFICIENT);
    
    return true;

}

bool IMUManager::calibrateIMU(uint16_t Samples) {

    AccelX_Err = 0.0f;
    AccelY_Err = 0.0f;
    AccelZ_Err = 0.0f;
    GyroX_Err = 0.0f;
    GyroY_Err = 0.0f;
    GyroZ_Err = 0.0f;

    int i = 0;
    while (i < Samples) {
        GetIMUdata();

        AccelXOffset += AccelX;
        AccelYOffset += AccelY;
        AccelZOffset += AccelZ;

        delay(5);

        GyroXOffset += GyroX;
        GyroYOffset += GyroY;
        GyroZOffset += GyroZ;
        i++;

    }
        AccelX_Err = AccelXOffset / Samples;
        AccelY_Err = AccelYOffset / Samples;
        AccelZ_Err = AccelZOffset / Samples;
        GyroX_Err = GyroXOffset / Samples;
        GyroY_Err = GyroYOffset / Samples;
        GyroZ_Err = GyroZOffset / Samples;

        if AccelZ >= 0.0f {
            AccelZ_Err -= 1.0f;
        } else {
            AccelZ_Err += 1.0f;
        }

    return true;
}

bool IMUManager::True_IMU_Value(){
    Ax = AccelX_smooth - AccelX_Err;
    Ay = AccelY_smooth - AccelY_Err;
    Az = AccelZ_smooth - AccelZ_Err;

    Gx = GyroX_smooth - GyroX_Err;
    Gy = GyroY_smooth - GyroY_Err;
    Gz = GyroZ_smooth - GyroZ_Err;
    return true;
}