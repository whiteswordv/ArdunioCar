#pragma once

#include <Arduino.h>
#include "sensor.hpp"
#include "kinematics.hpp"

namespace Operations
{
    float get_reroute_rotation(SensorUtils::UltraSonicSensor *ultra, Servo *servo);
    Kinematics::Velocity get_drive_velocity(SensorUtils::UltraSonicSensor *ultra, Servo *servo);
    void req_angle(Servo *servo, int angle);

    void periodic_check(Servo *servo);
}