#pragma once

#include "EZ-Template/api.hpp"
#include "api.h"

// Motors & PID (replace 1 and -2 with your actual ports)
pros::MotorGroup lifters({12, -17});
void set_lifters_input(int speed);
void lifters_opcontrol();