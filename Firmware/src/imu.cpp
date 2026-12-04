#include "imu.h"
#include "config.h"
#include <Wire.h>

bool IMUManager::begin()
{
    Wire.begin(PIN_SDA, PIN_SCL);
    Wire.setClock(400000);

    uint8_t MPU = 0;
    readRegisters(0x75, 1, &MPU);
    if (MPU == 0xFF || MPU == 0x00)
    {
        return false;
    }

    writeRegister(0x6B, 0x00); // Wake up the MPU6050
    delay(50);
    writeRegister(0x1A, 0x03); // DLPF
    writeRegister(0x1B, 0x10); // gyro +/- 1000 deg/s
    writeRegister(0x1C, 0x10); // accel +/- 8g
    Wire.endtransmission();

    return true;

    unit_t BMP = 0;
    readRegisters(0xD0, 1, &BMP);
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

    return true;

    uint16_t dig_T1 = 0x88;
    int16_t dig_T2 = 0x8A;
    int16_t dig_T3 = 0x8C;
    uint16_t dig_P1 = 0x8E;
    int16_t dig_P2 = 0x90;
    int16_t dig_P3 = 0x92;
    int16_t dig_P4 = 0x94;
    int16_t dig_P5 = 0x96;
    int16_t dig_P6 = 0x98;
    int16_t dig_P7 = 0x9A;
    int16_t dig_P8 = 0x9C;
    int16_t dig_P9 = 0x9E;
    int32_t t_fine;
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

bool IMUManager::calibrateMPU(uint16_t Samples)
{

    AccelX_Err = 0.0f;
    AccelY_Err = 0.0f;
    AccelZ_Err = 0.0f;
    GyroX_Err = 0.0f;
    GyroY_Err = 0.0f;
    GyroZ_Err = 0.0f;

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
    AccelX_Err = AccelXOffset / Samples;
    AccelY_Err = AccelYOffset / Samples;
    AccelZ_Err = AccelZOffset / Samples;
    GyroX_Err = GyroXOffset / Samples;
    GyroY_Err = GyroYOffset / Samples;
    GyroZ_Err = GyroZOffset / Samples;

    if (AccelZ >= 0.0f)
    {
        AccelZ_Err -= 1.0f;
    }
    else
    {
        AccelZ_Err += 1.0f;
    }

    return true;
}

bool IMUManager::True_MPU_Value()
{
    Ax = AccelX_smooth - AccelX_Err;
    Ay = AccelY_smooth - AccelY_Err;
    Az = AccelZ_smooth - AccelZ_Err;

    Gx = GyroX_smooth - GyroX_Err;
    Gy = GyroY_smooth - GyroY_Err;
    Gz = GyroZ_smooth - GyroZ_Err;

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
