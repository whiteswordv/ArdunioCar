
// #include "mathutils.hpp"
// #include "motor.hpp"
// #include "encoder.hpp"
// #include "pidloop.hpp"

// namespace Kinematics
// {

//     struct Velocity
//     {
//         float x;
//         float y;
//         float rotations_per_second;
//     };

//     class DifferentialDrive
//     {

//     private:
//         const MotorUtils::Motor left_motor, right_motor;
//         const EncoderUtils::Encoder left_encoder, right_encoder;
//         const PIDUtils::PIDLoopController left_closeloop, right_closedloop;
//         const float track_width;

//         int current_tick = 0;
//         int last_tick = 0;

//         float left_setpoint = 0.0;
//         float right_setpoint = 0.0;

//     public:
//         DifferentialDrive(
//             const MotorUtils::Motor left_motor,
//             const MotorUtils::Motor right_motor,
//             const EncoderUtils::Encoder left_encoder,
//             const EncoderUtils::Encoder right_encoder,
//             const PIDUtils::PIDGains gains,
//             const float track_width) : left_motor(left_motor),
//                                        right_motor(right_motor),
//                                        left_encoder(left_encoder),
//                                        right_encoder(right_encoder),
//                                        track_width(track_width)

//         {
//             left_closeloop = new PIDUtils::PIDLoopController(gains, left_encoder.get_velocity());
//             right_closedloop = new PIDUtils::PIDLoopController(gains, right_encoder.get_velocity());
//         }

//         void update()
//         {
//             current_tick++;
//             int dt = current_tick = last_tick;
//             last_tick = current_tick;
//         }

//         void drive(Velocity speeds)
//         {
//             float turn = PI * track_width * speeds.rotations_per_second;

//             left_setpoint = speeds.x - turn;
//             right_setpoint = speeds.x + turn;
//         }

//         void stop()
//         {
//             drive(Velocity{0.0, 0.0, 0.0});
//         }
//     }

// }