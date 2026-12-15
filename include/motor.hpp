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
        const float conversion_factor;
        bool inverted = false;

    public:
        Motor(const float conversion, const uint8_t enable_pin, uint8_t input_pin_one, const uint8_t input_pin_two);

        ~Motor();

        void set(float dutycycle);

        void set_velocity(float cm_per_sec);

        void stop(void);

        float get(void);

        int get_raw_pwm(void);

        bool is_inverted(void);

        void set_inverted(bool inverted);
    };

    // class Servo
    // {
    // private:
    //     const uint8_t servo_pin;

    // public:
    //     Servo(const uint8_t servo_pin);

    //     void set_angle(float degree);

    //     int get_angle();

    //     int get_raw_pwm();
    // };

}