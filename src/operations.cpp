#include <Servo.h>
#include "sensor.hpp"
#include "kinematics.hpp"
#include "operations.hpp"

void Operations::req_angle(Servo *servo, int angle)
{
    servo->write(angle);

    delay(1000);
}

bool last_check = false;

void Operations::periodic_check(Servo *servo)
{
    if (last_check)
    {
        req_angle(servo, 60);

        last_check = false;
    }
    else
    {
        req_angle(servo, 120);

        last_check = true;
    }
}

float Operations::get_reroute_rotation(SensorUtils::UltraSonicSensor *ultra, Servo *servo)
{
    float rotation = 20.0;

    req_angle(servo, 0);
    float left_distance = ultra->get_distance();

    req_angle(servo, 180);
    float right_distance = ultra->get_distance();

    req_angle(servo, 90);

    if (right_distance < left_distance) // left
        return -rotation;

    return rotation;
}

const float distance_threshold = 800.0f;
const float reroute_distance_threshold = 150.0f;

// cm/s
const float full_speed = 1000.0f;
const float slow_speed = 150.0f;

Kinematics::Velocity Operations::get_drive_velocity(SensorUtils::UltraSonicSensor *ultra, Servo *servo)
{
    float distance = ultra->get_distance();

    bool past_threshold = distance_threshold > distance;
    bool should_reroute = reroute_distance_threshold > distance;

    if (should_reroute)
    {
        float rotation = get_reroute_rotation(ultra, servo);

        return Kinematics::Velocity{
            1.2 * (-distance), 0.0f, rotation};
    }

    if (past_threshold)
        return Kinematics::Velocity{
            slow_speed * (distance / distance_threshold), 0.0f, 0.0f};

    return Kinematics::Velocity{
        full_speed, 0.0f, 0.0f};
}
