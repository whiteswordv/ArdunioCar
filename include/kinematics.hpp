#pragma once

#include "mathutils.hpp"
#include "motor.hpp"
namespace Kinematics
{

    struct Velocity
    {
        float x;
        float y;
        float rotations_per_second;
    };

    class DifferentialDrive
    {

    private:
        MotorUtils::Motor &left_motor, &right_motor;
        const float track_width, conversion_factor;

        float left_setpoint = 0.0;
        float right_setpoint = 0.0;

    public:
        DifferentialDrive(MotorUtils::Motor &left_motor,
                          MotorUtils::Motor &right_motor,
                          const float conversion,
                          const float track_width);

        void update(void);

        void drive(Velocity speeds);
        void stop();
    };

}