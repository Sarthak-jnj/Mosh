#include <Arduino.h>
#include "config.h"
#include "Imu.h"
#include "PID.h"

IMUManager imu;
PIDManager pid;

uint32_t dt = 1;       //So first derivative term doesn't divide by 0
uint32_t Last_millis = 0;
uint32_t Last_Baro = 0;

int8_t Throttle = 0;        //Temporary Value of throttle for tabletop tilt-testing

void setup() {

imu.begin();
imu.calibrateMPU(1000);
pid.reset();
pid.MTRController();

}

void loop() {

    if(millis() - Last_millis > FLIGHT_LOOP_ms){

    dt = (millis() - Last_millis)/1000.0f;
    Last_millis = millis();
    
    imu.GetMPUdata();

    imu.True_MPU_Value();

    pid.compute(pid.Roll_PID, pid.Pitch_PID, pid.Yaw_PID, imu.Gx, imu.Gy, imu.Gz, dt);
    
    pid.PID_execution();

    int M1 = Throttle + pid.Pitch_PID + pid.Roll_PID - pid.Yaw_PID;          //FL motor, CW
    int M2 = Throttle + pid.Pitch_PID - pid.Roll_PID + pid.Yaw_PID;          //FR motor, CCW
    int M3 = Throttle - pid.Pitch_PID + pid.Roll_PID + pid.Yaw_PID;          //RL motor, CW
    int M4 = Throttle - pid.Pitch_PID - pid.Roll_PID - pid.Yaw_PID;          //RR motor, CCW

    int Motor_1 = constrain(M1, 0, 1023);
    int Motor_2 = constrain(M2, 0, 1023);
    int Motor_3 = constrain(M3, 0, 1023);
    int Motor_4 = constrain (M4, 0, 1023);

    ledcWrite(MOTOR_1_FL, Motor_1);
    ledcWrite(MOTOR_2_FR, Motor_2);
    ledcWrite(MOTOR_3_RL, Motor_3);
    ledcWrite(MOTOR_4_RR, Motor_4);
    
    if(millis() - Last_Baro > BARO_LOOP_ms){
        
        Last_Baro = millis();
        imu.GetBMPdata();
        imu.True_BMP_Value();
    }
}

}