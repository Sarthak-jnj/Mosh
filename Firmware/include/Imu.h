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
        void calibrateGyro(uint16_t samples = 1000);
        void update(float dt);

    private:
        float gyroXOffset = 0.0f;
        float gyroYOffset = 0.0f;
        float gyroZOffset = 0.0f;

        void writeRegister(uint8_t reg, uint8_t value);
        void readRegisters(uint8_t reg, uint8_t count, uint8_t* dest);
}