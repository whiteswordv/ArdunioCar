#include <Arduino.h>
#include "motor.hpp"
#include "mathutils.hpp"

namespace MotorUtils
{
    Motor::Motor(const float conversion, const uint8_t enable_pin, uint8_t input_pin_one, const uint8_t input_pin_two)
        : enable_pin(enable_pin), input_pin_one(input_pin_one), input_pin_two(input_pin_two), conversion_factor(conversion)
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
        float duty = inverted ? -dutycycle : dutycycle;

        int pwm = map(abs(duty * 1000), 0, 1000, 0, 255);

        if (MathUtils::sign(duty) == 1.0)
        {
            analogWrite(enable_pin, pwm);

            digitalWrite(input_pin_one, HIGH);
            digitalWrite(input_pin_two, LOW);

            return;
        }

        if (MathUtils::sign(duty) == -1.0)
        {
            analogWrite(enable_pin, pwm);

            digitalWrite(input_pin_one, LOW);
            digitalWrite(input_pin_two, HIGH);

            return;
        }

        stop();
    }

    void Motor::set_velocity(float velocity)
    {
        float value = (velocity / conversion_factor) * 1000.0f;

        float dutycycle = MathUtils::clamp(
            value / 1000.0f,
            -1.0f,
            1.0f);

        this->set(dutycycle);
    }

    void Motor::stop()
    {
        analogWrite(enable_pin, LOW);
        digitalWrite(input_pin_one, LOW);
        digitalWrite(input_pin_two, LOW);
    }

    float Motor::get()
    {
        return (float)map(get_raw_pwm(), 0, 255, 0, 1000) / 1000;
    }

    bool Motor::is_inverted()
    {
        return inverted;
    }

    void Motor::set_inverted(bool inverted)
    {
        this->inverted = inverted;
    }
}
