#include <Servo.h>
#include "sensor.hpp"
#include "kinematics.hpp"
#include "operations.hpp"

void Operations::req_angle(Servo servo, float angle)
{
    do
        while (servo->read() >=)
            angle
            {
                servo->write(angle);

                delay(1);
            }
}

const float distance_threshold = 800.0f;
const float reroute_distance_threshold = 500.0f;

float Operations::get_reroute_rotation(SensorUtils::UltraSonicSensor *ultra, Servo *servo)
{
    float rotation = 2.5;

    req_angle(servo, 0);
    float left_distance = ultra->get_distance();

    req_angle(servo, 180);
    float right_distance = ultra->get_distance();

    req_angle(servo, 90);

    if (right_distance < left_distance) // left
        return -rotation;

    return rotation;
}

// cm/s
const float full_speed = 500.0f;
const float slow_speed = 250.0f;

Kinematics::Velocity Operations::get_drive_velocity(SensorUtils::UltraSonicSensor *ultra, Servo *servo)
{
    float distance = ultra->get_distance();

    bool past_threshold = distance_threshold > distance;
    bool should_reroute = reroute_distance_threshold > distance;

    if (should_reroute)
    {
        float rotation = get_reroute_rotation(ultra, servo);

        servo->write(90);

        return Kinematics::Velocity{
            1.2 * (-distance * 10), 0.0f, rotation};
    }

    if (past_threshold)
        return Kinematics::Velocity{
            slow_speed * (distance / distance_threshold), 0.0f, 0.0f};

    return Kinematics::Velocity{
        full_speed, 0.0f, 0.0f};
}
