
#include "mathutils.hpp"
#include "motor.hpp"
#include "kinematics.hpp"

namespace Kinematics
{

    DifferentialDrive::DifferentialDrive(
        MotorUtils::Motor &left_motor,
        MotorUtils::Motor &right_motor,
        const float conversion,
        const float track_width) : left_motor(left_motor),
                                   right_motor(right_motor),
                                   track_width(track_width),
                                   conversion_factor(conversion)

    {
    }

    void DifferentialDrive::update(void)
    {
        left_motor.set_velocity(left_setpoint);
        right_motor.set_velocity(right_setpoint);
    }

    void DifferentialDrive::drive(Velocity speeds)
    {
        float turn = PI * track_width * speeds.rotations_per_second;

        left_setpoint = speeds.x - turn;
        right_setpoint = speeds.x + turn;
    }

    void DifferentialDrive::stop()
    {
        drive(Velocity{0.0, 0.0, 0.0});
    }
}