#pragma once
#include <Arduino.h>

class IMUManager {
    public:
        float Ax = 0.0f;
        float Ay = 0.0f;
        float Az = 0.0f;

        float Gx = 0.0f;
        float Gy = 0.0f;
        float Gz = 0.0f;

        bool begin();
        void calibrateMPU(uint16_t Samples);
        bool GetMPUdata();
        bool True_MPU_Value();
        bool GetBMPdata();
        bool True_BMP_Value();

    private:

        float Tmp;
        float T, P;

        float Temperature, Altitude;

        float AccelX_smooth = 0.0f;
        float AccelY_smooth = 0.0f;
        float AccelZ_smooth = 0.0f;
        float GyroX_smooth  = 0.0f;
        float GyroY_smooth  = 0.0f;
        float GyroZ_smooth  = 0.0f;

        float gyroXOffset = 0.0f;
        float gyroYOffset = 0.0f;
        float gyroZOffset = 0.0f;

        void writeRegister(uint8_t device, uint8_t reg, uint8_t value);
        void readRegister(uint8_t device, uint8_t reg, uint8_t count, uint8_t* dest);

        uint16_t dig_T1;
        int16_t dig_T2, dig_T3;
        uint16_t dig_P1;
        int16_t dig_P2,dig_P3, dig_P4, dig_P5, dig_P6, dig_P7, dig_P8, dig_P9;
        int32_t t_fine;

        uint32_t lastUpdate = 0.0f;

        float AccelX, AccelY, AccelZ, GyroX, GyroY, GyroZ;

        float AccelX_Err_C, AccelY_Err_C, AccelZ_Err_C, GyroX_Err_C, GyroY_Err_C, GyroZ_Err_C;
};

#define Ax_CORRECTION_COEFFICIENT 0.98f
#define Ay_CORRECTION_COEFFICIENT 0.98f
#define Az_CORRECTION_COEFFICIENT 0.98f

#define Gx_CORRECTION_COEFFICIENT 0.95f
#define Gy_CORRECTION_COEFFICIENT 0.95f
#define Gz_CORRECTION_COEFFICIENT 0.95f