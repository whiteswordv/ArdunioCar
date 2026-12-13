#include <Arduino.h>
#include <Wire.h>
#include "sensor.hpp"

namespace SensorUtils
{

    LightSensor::LightSensor(uint8_t pin, int tolerance) : input_pin(pin), tolerance(tolerance)
    {
        pinMode(input_pin, INPUT);
    }

    void LightSensor::set_tolerance(int tolerance)
    {
        this->tolerance = tolerance;
    }

    int LightSensor::get_tolerance()
    {
        return tolerance;
    }

    int LightSensor::get()
    {
        return analogRead(input_pin);
    }

    bool LightSensor::get_detected()
    {
        return analogRead(input_pin) < tolerance;
    }

    UltraSonicSensor::UltraSonicSensor(const uint8_t echo_pin, const uint8_t trigger_pin) : echo_pin(echo_pin), trigger_pin(trigger_pin)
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

        return distance;
    }

    bool UltraSonicSensor::is_object_detected()
    {
        return digitalRead(echo_pin) == HIGH;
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
        return;
    }

}