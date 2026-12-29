#include "main.h"
#include "pros/abstract_motor.hpp"
// Your motors, sensors, etc. should go here.  Below are examples
pros::Controller controller(pros::E_CONTROLLER_MASTER);
//motors

pros::Motor intake (3,  pros::v5::MotorGears::blue, pros::v5::MotorEncoderUnits::degrees);
pros::Motor liftL (5,  pros::v5::MotorGears::blue, pros::v5::MotorEncoderUnits::degrees);
pros::Motor liftR (4,  pros::v5::MotorGears::blue, pros::v5::MotorEncoderUnits::degrees);
pros::Motor claw (2,  pros::v5::MotorGears::green, pros::v5::MotorEncoderUnits::degrees);
pros::Motor clawrot (9,  pros::v5::MotorGears::green, pros::v5::MotorEncoderUnits::degrees);
//pneumatics
pros::adi::Pneumatics intakelift (1, pros::E_MOTOR_GEARSET_36, false);
//sensors
pros::Rotation liftRot(10);