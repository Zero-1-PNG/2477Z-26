#pragma once

#include "EZ-Template/api.hpp"
#include "api.h"

// Motors & PID (replace 1 and -2 with your actual ports)
inline pros::Motor left_lifters(12);
inline pros::Motor right_lifters(-17);

void set_left_input(int lifters);
void set_right_input(int lifters);
void lifters_opcontrol();