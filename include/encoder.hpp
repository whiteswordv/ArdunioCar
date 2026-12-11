#pragma once

#include <Arduino.h>

namespace EncoderUtils
{

    class Encoder
    {
    private:
        const uint8_t pulsePin;

        int pulses = 0;
        int lastPulses = 0;

        float conversionFactor = 1.0;

        bool lastState = false;

        int currentTick = 0;
        int lastTick = 0;

    public:
        Encoder(uint8_t pulsePin, float conversionFactor);

        void update(void);

        void set_conversion(float conversion);

        float get_velocity(void);

        float get_position(void);

        float get_pulses(void);

        float get_pulses_per_tick(void);
    };

}