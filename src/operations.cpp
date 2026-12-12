#include "kinematics.hpp"
#include "operations.hpp"

namespace Operations
{

    const float distance_threshold = 120;
    const float reroute_distance_threshold = 100;

    float get_reroute_rotation()
    {
        servo->write(0);

        delay(1000);

        float left_distance = ultra->get_distance();

        servo->write(180);

        delay(1000);

        float right_distance = ultra->get_distance();

        if (right_distance < left_distance) // left
            return -0.8f;

        return 0.8f;
    }

    Kinematics::Velocity get_drive_speed(void)
    {
        float distance = ultra->get_distance();
        bool past_threshold = distance_threshold > distance;

        if (past_threshold && distance < reroute_distance_threshold)
        {
            float rotation = get_reroute_rotation();

            return Kinematics::Velocity{
                -300.0f, 0.0f, rotation};
        }

        if (past_threshold)
            return Kinematics::Velocity{
                250.0f * (distance / distance_threshold), 0.0f, 0.0f};

        servo->write(90);

        return Kinematics::Velocity{
            1000.0f, 0.0f, 0.0f};
    }