#include "PID.h"
#include "config.h"
#include <Wire.h>


void PIDManager::MTRController(){ //for void setup, normal flight 

    ledcAttach(MOTOR_1_FL, PWM_FREQ, PWM_RESOLUTION);
    ledcAttach(MOTOR_2_FR, PWM_FREQ, PWM_RESOLUTION);
    ledcAttach(MOTOR_3_RL, PWM_FREQ, PWM_RESOLUTION);
    ledcAttach(MOTOR_4_RR, PWM_FREQ, PWM_RESOLUTION);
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

void PIDManager::compute(float T_Roll, float T_Pitch, float T_Yaw, float Gx, float Gy, float Gz, float dt){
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

void PIDManager::PID_execution(){
    Roll_PID = Kp * error_x + Ki * Integral_x + Kd * Derivative_x;   
    Pitch_PID = Kp * error_y + Ki * Integral_y + Kd * Derivative_y;
    Yaw_PID = Kp * error_z + Ki * Integral_z + Kd * Derivative_z;
}
