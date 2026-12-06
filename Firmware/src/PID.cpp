#include "PID.h"
#include "config.h"
#include <Wire.h>


void PIDManager::PIDController(float Kp, float Ki, float Kd){ //for void setup, normal flight 
    Kp_ = Kp;
    Ki_ = Ki;
    Kd_ = Kd;
}

void PIDManager::setGains(float Kp, float Ki, float Kd){ //for void loop, only testing and tuning
    Kp_ = Kp;
    Ki_ = Ki;
    Kd_ = Kd;
}

void PIDManager::reset(){
    Integral_x = 0.0f;
    Integral_y = 0.0f;
    Integral_z = 0.0f;
    Last_Error_x = 0.0f;
    Last_Error_y = 0.0f;
    Last_Error_z = 0.0f;
}

float PIDManager::compute(float T_Roll, float T_Pitch, float T_Yaw, float Gx, float Gy, float Gz, float dt){
    error_x = T_Roll - Gx;    //Currently setting setpoint to 0 for testing
    Integral_x += error_x * dt;
    Derivative_x = (error_x - Last_Error_x) / dt;

    error_y = T_Yaw - Gy;    //Currently setting setpoint to 0 for testing
    Integral_y += error_y * dt;
    Derivative_y = (error_y - Last_Error_y) / dt;

    error_z = T_Pitch - Gz;    //Currently setting setpoint to 0 for testing
    Integral_z += error_z * dt;
    Derivative_z = (error_z - Last_Error_z) / dt;

    Last_Error_x = error_x;
    Last_Error_y = error_y;
    Last_Error_z = error_z;
}

float PIDManager::PID_execution(){
    Roll_PID = Kp_ * error_x + Ki_ * Integral_x + Kd_ * Derivative_x;   
    Pitch_PID = Kp_ * error_y + Ki_ * Integral_y + Kd_ * Derivative_y;
    Yaw_PID = Kp_ * error_z + Ki_ * Integral_z + Kd_ * Derivative_z;
    return true;
}
