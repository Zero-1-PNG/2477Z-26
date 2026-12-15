#pragma once

#include "EZ-Template/api.hpp"
#include "api.h"

// Motor grabber
inline pros::Motor Grabber(6);  // Motor created 12/11/2026
void set_Grabber_input(int speed);
void grabber_opcontrol();