#include <Arduino.h>
#include "encoder.hpp"

namespace EncoderUtils
{
    Encoder::Encoder(uint8_t pulsePin, float conversionFactor) : pulsePin(pulsePin)
    {
        set_conversion(conversionFactor);

        pinMode(pulsePin, INPUT);
    }

    void Encoder::update()
    {
        bool state = digitalRead(pulsePin) == HIGH;

        if (state && !lastState)
            pulses++;

        lastState = state;
        currentTick++;
    }

    void Encoder::set_conversion(float conversion)
    {
        if (conversion != 0.0f)
            conversionFactor = conversion;
    }

    float Encoder::get_velocity()
    {
        int dt = currentTick - lastTick;

        if (dt == 0)
            return 0.0f;

        // derivative

        float v = (float)(pulses - lastPulses) / (float)(dt * conversionFactor);

        lastPulses = pulses;

        return v;
    }

    float Encoder::get_position()
    {
        return (float)(pulses * conversionFactor);
    }

    float Encoder::get_pulses()
    {
        return pulses;
    }

    float Encoder::get_pulses_per_tick()
    {
        return currentTick == 0 ? 0.0f : (float)pulses / (float)currentTick;
    }
}