#include <Arduino.h>
#include <Servo.h>

#include "motor.hpp"
#include "sensor.hpp"
#include "kinematics.hpp"

// 66 is the diameter
const float conversion = PI * 66.0;
const float track_width = 180.0;

// motors
MotorUtils::Motor *left_motor = new MotorUtils::Motor(conversion, 6, 5, 4);
MotorUtils::Motor *right_motor = new MotorUtils::Motor(conversion, 10, 9, 8);

Servo *servo = new Servo();

// sensors
SensorUtils::UltraSonicSensor *ultra = new SensorUtils::UltraSonicSensor(3, 2);

SensorUtils::LightSensor *left_sensor = new SensorUtils::LightSensor(12, 10.0);
SensorUtils::LightSensor *right_sensor = new SensorUtils::LightSensor(13, 10.0);
SensorUtils::LightSensor *center_sensor = new SensorUtils::LightSensor(14, 10.0);

Kinematics::DifferentialDrive drive(*left_motor, *right_motor, conversion, track_width);

const float distance_threshold = 120;
const float reroute_distance_threshold = 100;
const float rotation = 0.8f;

// cm/s
const float full_speed = 500.0f;
const float slow_speed = 300.0f;

float get_reroute_rotation(void)
{
    servo->write(0);

    delay(1000);

    float left_distance = ultra->get_distance();

    servo->write(180);

    delay(1000);

    float right_distance = ultra->get_distance();

    if (right_distance < left_distance) // left
        return -rotation;

    return rotation;
}

Kinematics::Velocity get_drive_speed(void)
{
    float distance = ultra->get_distance();

    bool past_threshold = distance_threshold > distance;
    bool should_reroute = distance < reroute_distance_threshold;

    if (should_reroute)
    {
        float rotation = get_reroute_rotation();

        return Kinematics::Velocity{
            -slow_speed, 0.0f, rotation};
    }

    if (past_threshold)
        return Kinematics::Velocity{
            slow_speed * (distance / distance_threshold), 0.0f, 0.0f};

    servo->write(90);

    return Kinematics::Velocity{
        full_speed, 0.0f, 0.0f};
}

void setup(void)
{
    // servo->set_angle(90);
    Serial.begin(9600);
    servo->attach(13);
}

void loop(void)
{
    servo->write(90);

    drive.drive(get_drive_speed());
    drive.update();
}