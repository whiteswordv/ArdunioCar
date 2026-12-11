#pragma once

#include <Arduino.h>

namespace MotorUtils
{

    class Motor
    {
    private:
        const uint8_t enable_pin;
        const uint8_t input_pin_one;
        const uint8_t input_pin_two;
        const int max_applied_pwm = 255;

    public:
        Motor(const uint8_t enable_pin, uint8_t input_pin_one, const uint8_t input_pin_two);

        ~Motor();

        void set(float dutycycle);

        void stop(void);

        float get(void);

        int get_raw_pwm(void);
    };

    class Servo
    {
    private:
    public:
        const uint8_t pin;

        Servo(const uint8_t pin);

        ~Servo();
    };

}