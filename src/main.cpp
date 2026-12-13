#include <Arduino.h>
#include <Servo.h>

#include "motor.hpp"
#include "sensor.hpp"
#include "kinematics.hpp"

// SensorUtils::Gyro gyro = new SensorUtils::Gyro(0x6B);

// 66 is the diameter
const float conversion = PI * 66.0;
const float track_width = 180.0;

// motors
MotorUtils::Motor *left_motor = new MotorUtils::Motor(conversion, 6, 5, 4);
MotorUtils::Motor *right_motor = new MotorUtils::Motor(conversion, 10, 9, 8);

Servo *servo = new Servo();

// sensors
SensorUtils::UltraSonicSensor *ultra = new SensorUtils::UltraSonicSensor(3, 2);

const int light_tolerance = 30;

SensorUtils::LightSensor *left_sensor = new SensorUtils::LightSensor(A0, light_tolerance);
SensorUtils::LightSensor *right_sensor = new SensorUtils::LightSensor(A1, light_tolerance);
SensorUtils::LightSensor *center_sensor = new SensorUtils::LightSensor(A2, light_tolerance);

Kinematics::DifferentialDrive drive(*left_motor, *right_motor, conversion, track_width);

const float distance_threshold = 50.0f;
const float reroute_distance_threshold = 20.0f;

// cm/s
const float full_speed = 500.0f;
const float slow_speed = 250.0f;
const float wheel_rotation = 0.8f;

float get_reroute_rotation(void)
{
    servo->write(0);

    delay(180);

    float left_distance = ultra->get_distance();

    servo->write(180);

    delay(180);

    float right_distance = ultra->get_distance();

    if (right_distance < left_distance) // left
        return -wheel_rotation;

    return wheel_rotation;
}

Kinematics::Velocity get_drive_velocity(void)
{
    float distance = ultra->get_distance();

    bool past_threshold = distance_threshold > distance;
    bool should_reroute = reroute_distance_threshold > distance;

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

    Kinematics::Velocity v = get_drive_velocity();

    drive.drive(v);
    drive.update();
}
