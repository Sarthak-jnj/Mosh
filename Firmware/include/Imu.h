#pragma once
#include <Arduino.h>

class IMUManager{
    public:
        float roll = 0.0f;
        float pitch = 0.0f;

        float gyroX = 0.0f;
        float gyroY = 0.0f;
        float gyroZ = 0.0f;

        bool begin();
        void calibrateMPU(uint16_t Samples = 1000);
        void update(float dt);
        void GetMPUdata();
        void True_MPU_Value();
        void GetBMPdata();
        void True_BMP_Value();

    private:
        float gyroXOffset = 0.0f;
        float gyroYOffset = 0.0f;
        float gyroZOffset = 0.0f;

        void writeRegister(uint8_t reg, uint8_t value);
        void readRegisters(uint8_t reg, uint8_t count, uint8_t* dest);
}

#define Ax_CORRECTION_COEFFICIENT 0.98f
#define Ay_CORRECTION_COEFFICIENT 0.98f
#define Az_CORRECTION_COEFFICIENT 0.98f

#define Gx_CORRECTION_COEFFICIENT 0.95f
#define Gy_CORRECTION_COEFFICIENT 0.95f
#define Gz_CORRECTION_COEFFICIENT 0.95f