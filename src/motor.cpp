#include <Arduino.h>
#include "motor.hpp"
#include "mathutils.hpp"

namespace MotorUtils
{
    Motor::Motor(const uint8_t enable_pin, uint8_t input_pin_one, const uint8_t input_pin_two)
        : enable_pin(enable_pin), input_pin_one(input_pin_one), input_pin_two(input_pin_two)
    {
        pinMode(input_pin_one, OUTPUT);
        pinMode(input_pin_two, OUTPUT);
    }

    Motor::~Motor()
    {
        stop();
    }

    void Motor::set(float dutycycle)
    {
        int pwm = (float)max_applied_pwm * MathUtils::clamp(dutycycle, -1.0, 1.0);

        if (MathUtils::sign(pwm) == 1.0)
        {
            analogWrite(enable_pin, abs(pwm));

            digitalWrite(input_pin_one, HIGH);
            digitalWrite(input_pin_two, LOW);

            return;
        }

        if (MathUtils::sign(pwm) == -1.0)
        {
            analogWrite(enable_pin, abs(pwm));

            digitalWrite(input_pin_one, LOW);
            digitalWrite(input_pin_two, HIGH);

            return;
        }

        stop();
    }

    void Motor::stop()
    {
        analogWrite(enable_pin, 0.0);
        digitalWrite(input_pin_one, LOW);
        digitalWrite(input_pin_two, LOW);
    }

    float Motor::get()
    {
        return (float)max_applied_pwm / get_raw_pwm();
    }

    int Motor::get_raw_pwm()
    {
        return analogRead(enable_pin);
    }
}
