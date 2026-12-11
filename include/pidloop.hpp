#pragma once

#include "mathutils.hpp"

namespace PIDUtils
{
    struct PIDGains
    {
        const float kP;
        const float kI;
        const float kD;
    };

    class PIDLoopController
    {

    private:
        const PIDGains pid_gains;
        float (*encoder_feedback)();

        float intergal = 0.0f;
        float intergal_limit = 1.0f;

        float lastError = 0.0f;

    public:
        PIDLoopController(const PIDGains pid, float (*feedback)());

        float PIDLoopController::calculate(float setpoint, float dt);
    };
}