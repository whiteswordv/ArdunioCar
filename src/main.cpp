#include <Arduino.h>
#include <Servo.h>

#include "motor.hpp"
#include "sensor.hpp"
#include "kinematics.hpp"
#include "operations.hpp"

// 66 is the diameter
const float conversion = PI * 66.0;
const float track_width = 180.0;

// motors
MotorUtils::Motor *left_motor = new MotorUtils::Motor(conversion, 6, 5, 4);
MotorUtils::Motor *right_motor = new MotorUtils::Motor(conversion, 10, 9, 8);

Servo *servo = new Servo();

// sensors
SensorUtils::UltraSonicSensor *ultra = new SensorUtils::UltraSonicSensor(3, 2);

Kinematics::DifferentialDrive drive(*left_motor, *right_motor, conversion, track_width);

void setup(void)
{
    // servo->set_angle(90);
    Serial.begin(9600);
    servo->attach(13);
}

void loop(void)
{
    drive.drive(Operations::get_drive_speed());
    drive.update();
    servo->write(90);
}
}