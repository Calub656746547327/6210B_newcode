#pragma once

#include "EZ-Template/api.hpp"
#include "api.h"
#include "pros/adi.hpp"
#include "pros/motors.hpp"
#include "pros/rotation.hpp"

extern pros::Controller controller;
extern Drive chassis;

// Your motors, sensors, etc. should go here.  Below are examples
//motors
extern pros::Motor intake; 
extern pros::Motor liftL;
extern pros::Motor liftR;
extern pros::Motor claw;
extern pros::Motor clawrot;
//pneumatics
extern pros::adi::Pneumatics intakelift;
//sensors
extern pros::Rotation liftRot;
