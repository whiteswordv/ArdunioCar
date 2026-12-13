#include <Arduino.h>
#include <Wire.h>
#include "sensor.hpp"

namespace SensorUtils
{

    AnalogSensor::AnalogSensor(uint8_t pin, int tolerance) : input_pin(pin), tolerance(tolerance)
    {
        pinMode(input_pin, INPUT);
    }

    void AnalogSensor::set_tolerance(int tolerance)
    {
        this->tolerance = tolerance;
    }

    int AnalogSensor::get_tolerance()
    {
        return tolerance;
    }

    int AnalogSensor::get()
    {
        return analogRead(input_pin);
    }

    bool AnalogSensor::get_detected()
    {
        return analogRead(input_pin) < tolerance;
    }

    UltraSonicSensor::UltraSonicSensor(const uint8_t echo_pin, const uint8_t trigger_pin, const float threshold) : echo_pin(echo_pin),
                                                                                                                   trigger_pin(trigger_pin),
                                                                                                                   threshold(threshold)
    {
        pinMode(echo_pin, INPUT);
        pinMode(trigger_pin, OUTPUT);

        digitalWrite(trigger_pin, LOW);
    }

    float UltraSonicSensor::get_distance()
    {
        digitalWrite(trigger_pin, LOW);
        delayMicroseconds(2);
        digitalWrite(trigger_pin, HIGH);
        delayMicroseconds(10);
        digitalWrite(trigger_pin, LOW);

        float time = pulseIn(echo_pin, HIGH);

        // cm
        float distance = (time * 0.0343) / 2;

        return distance * 10;
    }

    bool UltraSonicSensor::get_detected()
    {
        return analogRead(echo_pin) < threshold;
    }

    Gyro::Gyro(const uint8_t address) : address(address)
    {
        Wire.begin(address);
    }

    Gyro::~Gyro(void)
    {
        Wire.end();
    }

    CoordFrame Gyro::get_coord_frame(void)
    {
        uint8_t coords[3];
        size_t bytesRead = Wire.readBytes(coords, sizeof(coords));

        float x = static_cast<float>(coords[0]);
        float y = static_cast<float>(coords[1]);
        float z = static_cast<float>(coords[2]);

        Serial.println(bytesRead);

        return CoordFrame{x, y, z};
    }

}