#pragma once

#include <Arduino.h>

namespace SensorUtils
{
    class LightSensor
    {
    private:
        const uint8_t input_pin;
        int tolerance;

    public:
        LightSensor(uint8_t pin, int tolerance);

        void set_tolerance(int tolerance);

        int get_tolerance(void);

        int get(void);

        bool get_detected(void);
    };

    class UltraSonicSensor
    {
    private:
        const uint8_t echo_pin, trigger_pin;

    public:
        UltraSonicSensor(const uint8_t echo_pin, const uint8_t trigger_pin);

        float get_distance(void);

        bool is_object_detected(void);
    };

}