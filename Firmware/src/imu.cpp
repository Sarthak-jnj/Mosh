#include "Imu.h"
#include "config.h"
#include <Wire.h>


float Ax = 0.0f;
float Ay = 0.0f;
float Az = 0.0f;

float Gx = 0.0f;
float Gy = 0.0f;
float Gz = 0.0f;


void IMUManager::writeRegister(uint8_t device,uint8_t reg, uint8_t value){
    Wire.beginTransmission(device);
    Wire.write(reg);
    Wire.write(value);
    Wire.endTransmission();
}

void IMUManager::readRegister(uint8_t device, uint8_t reg, uint8_t count, uint8_t* dest){
    Wire.beginTransmission(device);
    Wire.write(reg);
    Wire.endTransmission(false);
    Wire.requestFrom(device, count, true);
    for (uint8_t i = 0; i < count && Wire.available(); i++) {
        dest[i] = Wire.read();
    }
}



bool IMUManager::begin()
{
    Wire.begin(SDA, SCL);
    Wire.setClock(400000);

    uint8_t MPU = 0;
    readRegister(MPU_ADDR, 0x75, 1, &MPU);
    if (MPU == 0xFF || MPU == 0x00)
    {
        return false;
    }

    
    writeRegister(MPU_ADDR, 0x6B, 0x00); // Wake up the MPU6050
    delay(50);
    writeRegister(MPU_ADDR, 0x1A, 0x03); // DLPF
    writeRegister(MPU_ADDR, 0x1B, 0x10); // gyro +/- 1000 deg/s
    writeRegister(MPU_ADDR, 0x1C, 0x10); // accel +/- 8g

    uint8_t BMP = 0;
    readRegister(BMP_ADDR, 0xD0, 1, &BMP);
    if (BMP == 0xFF || BMP == 0x00)
    {
        return false;
    }

    Wire.beginTransmission(BMP_ADDR);
    Wire.write(0xF4);
    Wire.write(0x53);
    Wire.write(0xF5);
    Wire.write(0x0C);
    Wire.endTransmission();

    Wire.beginTransmission(BMP_ADDR);
    Wire.write(0x88);
    Wire.endTransmission();

    Wire.requestFrom(BMP_ADDR, 24);

     dig_T1 = (Wire.read()) | (Wire.read() << 8);
     dig_T2 = (Wire.read()) | (Wire.read() << 8);
     dig_T3 = (Wire.read()) | (Wire.read() << 8);
     dig_P1 = (Wire.read()) | (Wire.read() << 8);
     dig_P2 = (Wire.read()) | (Wire.read() << 8);
     dig_P3 = (Wire.read()) | (Wire.read() << 8);
     dig_P4 = (Wire.read()) | (Wire.read() << 8);
     dig_P5 = (Wire.read()) | (Wire.read() << 8);
     dig_P6 = (Wire.read()) | (Wire.read() << 8);
     dig_P7 = (Wire.read()) | (Wire.read() << 8);
     dig_P8 = (Wire.read()) | (Wire.read() << 8);
     dig_P9 = (Wire.read()) | (Wire.read() << 8);


    return true;
}

bool IMUManager::GetMPUdata()
{
    int16_t AcX, AcY, AcZ, Tmp, GyX, GyY, GyZ;

    Wire.beginTransmission(MPU_ADDR);
    Wire.write(0x3B);
    Wire.endTransmission(false);
    if (Wire.requestFrom(MPU_ADDR, 14, true) != 14)
    {
        return false;
    }

    AcX = (Wire.read() << 8) | (Wire.read());
    AcY = (Wire.read() << 8) | (Wire.read());
    AcZ = (Wire.read() << 8) | (Wire.read());
    Tmp = (Wire.read() << 8) | (Wire.read());
    GyX = (Wire.read() << 8) | (Wire.read());
    GyY = (Wire.read() << 8) | (Wire.read());
    GyZ = (Wire.read() << 8) | (Wire.read());

     AccelX = AcX / 4096.0f;
     AccelY = AcY / 4096.0f;
     AccelZ = AcZ / 4096.0f;
     GyroX = GyX / 32.768f;
     GyroY = GyY / 32.768f;
     GyroZ = GyZ / 32.768f;

    if (AccelZ >= 0.0f){        //To accomodate for Gravity
        AccelZ -= 1.0f;
    }
    else {
        AccelZ += 1.0f;
    }

     AccelX_smooth = AccelX_smooth * Ax_CORRECTION_COEFFICIENT + AccelX * (1.0f - Ax_CORRECTION_COEFFICIENT);
     AccelY_smooth = AccelY_smooth * Ay_CORRECTION_COEFFICIENT + AccelY * (1.0f - Ay_CORRECTION_COEFFICIENT);
     AccelZ_smooth = AccelZ_smooth * Az_CORRECTION_COEFFICIENT + AccelZ * (1.0f - Az_CORRECTION_COEFFICIENT);
     GyroX_smooth = GyroX_smooth * Gx_CORRECTION_COEFFICIENT + GyroX * (1.0f - Gx_CORRECTION_COEFFICIENT);
     GyroY_smooth = GyroY_smooth * Gy_CORRECTION_COEFFICIENT + GyroY * (1.0f - Gy_CORRECTION_COEFFICIENT);
     GyroZ_smooth = GyroZ_smooth * Gz_CORRECTION_COEFFICIENT + GyroZ * (1.0f - Gz_CORRECTION_COEFFICIENT);

   
    return true;
}

void IMUManager::calibrateMPU(uint16_t Samples)
{

     AccelX_Err_C = 0.0f;
     AccelY_Err_C = 0.0f;
     AccelZ_Err_C = 0.0f;
     GyroX_Err_C = 0.0f;
     GyroY_Err_C = 0.0f;
     GyroZ_Err_C = 0.0f;

    float AccelXOffset = 0.0f;
    float AccelYOffset = 0.0f;
    float AccelZOffset = 0.0f;

    float GyroXOffset = 0.0f;
    float GyroYOffset = 0.0f;
    float GyroZOffset = 0.0f;

    int i = 0;
    while (i < Samples)
    {

        while (millis() - lastUpdate >= 10) 
        {

            GetMPUdata();

             AccelXOffset += AccelX;
             AccelYOffset += AccelY;
             AccelZOffset += AccelZ;

             GyroXOffset += GyroX;
             GyroYOffset += GyroY;
             GyroZOffset += GyroZ;
            i++;

            lastUpdate = millis();
        }
    }
    AccelX_Err_C = AccelXOffset / Samples;
    AccelY_Err_C = AccelYOffset / Samples;
    AccelZ_Err_C = AccelZOffset / Samples;
    GyroX_Err_C = GyroXOffset / Samples;
    GyroY_Err_C = GyroYOffset / Samples;
    GyroZ_Err_C = GyroZOffset / Samples;
}

bool IMUManager::True_MPU_Value()
{
    Ax = AccelX_smooth - AccelX_Err_C;
    Ay = AccelY_smooth - AccelY_Err_C;
    Az = AccelZ_smooth - AccelZ_Err_C;

    Gx = GyroX_smooth - GyroX_Err_C;
    Gy = GyroY_smooth - GyroY_Err_C;
    Gz = GyroZ_smooth - GyroZ_Err_C;

    Tmp = (Tmp - 10.0f) / 333.8f + 21.0f;

    return true;
}

bool IMUManager::GetBMPdata()
{

    Wire.beginTransmission(BMP_ADDR);
    Wire.write(0xF7);
    Wire.endTransmission();
    Wire.requestFrom(BMP_ADDR, 6);

    if (Wire.available() < 6)
    {
        return false;
    }

    uint8_t p_msb = Wire.read();
    uint8_t p_lsb = Wire.read();
    uint8_t p_xlsb = Wire.read();

    uint8_t t_msb = Wire.read();
    uint8_t t_lsb = Wire.read();
    uint8_t t_xlsb = Wire.read();

    int32_t P_raw = (p_msb << 12) | (p_lsb << 4) | (p_xlsb >> 4);
    int32_t T_raw = (t_msb << 12) | (t_lsb << 4) | (t_xlsb >> 4);

    int64_t var1 = ((((T_raw >> 3) - ((int32_t)dig_T1 << 1))) * // BMP Temperature Coefficient formula picked from Adafruit_BMP280_Library (in °C)
                    ((int32_t)dig_T2)) >>
                   11;

    int64_t var2 = (((((T_raw >> 4) - ((int32_t)dig_T1)) *
                      ((T_raw >> 4) - ((int32_t)dig_T1))) >>
                     12) *
                    ((int32_t)dig_T3)) >>
                   14;

    int32_t t_fine = var1 + var2;

    float t = (t_fine * 5 + 128) >> 8;
    T = t / 100;

    var1 = ((int64_t)t_fine) - 128000; // BMP Pressure Coefficient formula picked from Adafruit_BMP280_Library (in Pa)
    var2 = var1 * var1 * (int64_t)dig_P6;
    var2 = var2 + ((var1 * (int64_t)dig_P5) << 17);
    var2 = var2 + (((int64_t)dig_P4) << 35);
    var1 = ((var1 * var1 * (int64_t)dig_P3) >> 8) +
           ((var1 * (int64_t)dig_P2) << 12);
    var1 =
        (((((int64_t)1) << 47) + var1)) * ((int64_t)dig_P1) >> 33;

    if (var1 == 0)
    {
        return 0; // avoid exception caused by division by zero
    }
    int64_t p = 1048576 - P_raw;
    p = (((p << 31) - var2) * 3125) / var1;
    var1 = (((int64_t)dig_P9) * (p >> 13) * (p >> 13)) >> 25;
    var2 = (((int64_t)dig_P8) * p) >> 19;

    p = ((p + var1 + var2) >> 8) + (((int64_t)dig_P7) << 4);
    P = (float)p / 256;

    return true;
}

bool IMUManager::True_BMP_Value()
{
    Temperature = (T + Tmp) / 2.0f;
    Altitude = 44330.0f * (1.0f - pow(P / 101325.0f, 0.1903f)); // 101325 Pa / 1013.25 hPa = Sea level
    return true;
    ;
}
