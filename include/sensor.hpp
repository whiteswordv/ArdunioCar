#pragma once

#include <Arduino.h>
#include <Wire.h>

namespace SensorUtils
{
    class AnalogSensor
    {
    private:
        const uint8_t input_pin;
        int tolerance;

    public:
        AnalogSensor(uint8_t pin, int tolerance);

        void set_tolerance(int tolerance);

        int get_tolerance(void);

        int get(void);

        bool get_detected(void);
    };

    class UltraSonicSensor
    {
    private:
        const uint8_t echo_pin, trigger_pin;
        const float threshold;

    public:
        UltraSonicSensor(const uint8_t echo_pin, const uint8_t trigger_pin, const float threshold);

        float get_distance(void);

        bool get_detected(void);
    };

    struct CoordFrame
    {
        float x;
        float y;
        float z;
    };

    class Gyro
    {
        const uint8_t address;

    public:
        Gyro(const uint8_t address);

        ~Gyro();

        CoordFrame get_coord_frame(void);
    };
}