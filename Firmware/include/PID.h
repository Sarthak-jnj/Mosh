#pragma once
#include <Arduino.h>

class PIDManager {
    public:
        void PIDController(float Kp, float Ki, float Kd);
        void setGains(float Kp, float Ki, float Kd);
        void reset();
        float compute(float T_Roll, float T_Pitch, float T_Yaw, float Gx, float Gy, float Gz, float dt);
        float PID_execution();

        float Roll_PID;
        float Pitch_PID;
        float Yaw_PID;

    private:
        float Kp_;
        float Ki_;
        float Kd_;

        float Integral_x;
        float Integral_y;
        float Integral_z;
        float Last_Error_x;
        float Last_Error_y;
        float Last_Error_z;

        float error_x;
        float error_y;
        float error_z;

        float Derivative_x;
        float Derivative_y;
        float Derivative_z;
        float Integral_x;
        float Integral_y;
        float Integral_z;

};