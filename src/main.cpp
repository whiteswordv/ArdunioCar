#include <Arduino.h>
#include <Servo.h>

#include "motor.hpp"
#include "sensor.hpp"
#include "kinematics.hpp"
#include "operations.hpp"

SensorUtils::Gyro gyro = new SensorUtils::Gyro(8);

// 66 is the diameter
const float conversion = PI * 66.0;
const float track_width = 90.0;

// motors
MotorUtils::Motor *left_motor = new MotorUtils::Motor(conversion, 6, 5, 4);
MotorUtils::Motor *right_motor = new MotorUtils::Motor(conversion, 10, 9, 8);

Servo *servo = new Servo();

// sensors
SensorUtils::UltraSonicSensor *ultra = new SensorUtils::UltraSonicSensor(3, 2, 50.0f);

const int light_tolerance = 30;

SensorUtils::AnalogSensor *left_sensor = new SensorUtils::AnalogSensor(A0, light_tolerance);
SensorUtils::AnalogSensor *right_sensor = new SensorUtils::AnalogSensor(A1, light_tolerance);
SensorUtils::AnalogSensor *center_sensor = new SensorUtils::AnalogSensor(A2, light_tolerance);

SensorUtils::AnalogSensor *inferred_sensor = new SensorUtils::AnalogSensor(A3, 26);

Kinematics::DifferentialDrive drive(*left_motor, *right_motor, conversion, track_width);

void setup(void)
{

    // servo->set_angle(90);
    Serial.begin(9600);
    Wire.begin();
    servo->attach(13);

    right_motor->set_inverted(true);
}

void loop(void)
{
    // Kinematics::Velocity v = Operations::get_drive_velocity(ultra, servo);

    // drive.drive(v);
    // drive.update();

    left_motor->set(1.0);
    right_motor->set(1.0);
}
