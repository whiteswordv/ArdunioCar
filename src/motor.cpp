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
        int pwm = map(abs(dutycycle * 1000), 0, 1000, 0, 255);

        if (MathUtils::sign(dutycycle) == 1.0)
        {
            analogWrite(enable_pin, pwm);

            digitalWrite(input_pin_one, HIGH);
            digitalWrite(input_pin_two, LOW);

            return;
        }

        if (MathUtils::sign(dutycycle) == -1.0)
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

    // Servo::Servo(const uint8_t servo_pin) : servo_pin(servo_pin)
    // {
    //     pinMode(servo_pin, OUTPUT);
    // }

    // int Motor::get_raw_pwm()
    // {
    //     return analogRead(enable_pin);
    // }

    // void Servo::set_angle(float degree)
    // {
    //     int pwm = map(constrain(degree, 0, 180), 0, 180, 0, 255);

    //     analogWrite(servo_pin, pwm);
    // }

    // int Servo::get_angle()
    // {
    //     int angle = map(analogRead(servo_pin), 0, 255, 0, 180);

    //     return angle;
    // }

    // int Servo::get_raw_pwm()
    // {
    //     return analogRead(servo_pin);
    // }

}
