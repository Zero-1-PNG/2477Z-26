#pragma once

#include "EZ-Template/api.hpp"
#include "api.h"

// Motors & PID (replace 1 and -2 with your actual ports)
extern pros::MotorGroup lifters;
void set_lifters_input(int speed);
void lifters_opcontrol();