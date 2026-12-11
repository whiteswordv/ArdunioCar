#include "mathutils.hpp"
#include "pidloop.hpp"

namespace PIDUtils
{

    PIDLoopController::PIDLoopController(const PIDGains pid, float (*feedback)()) : pid_gains(pid), encoder_feedback(feedback)
    {
    }

    float PIDLoopController::calculate(float setpoint, float dt)
    {
        float error = setpoint - encoder_feedback();

        intergal += error * dt;
        intergal = MathUtils::clamp(intergal, -intergal_limit, intergal_limit);

        float derivative = (error - lastError) / dt;
        lastError = error;

        return (pid_gains.kP * error) +
               (pid_gains.kI * intergal) +
               (pid_gains.kD * derivative);
    }
}