#pragma once

#include "EZ-Template/api.hpp"
#include "api.h"


inline constexpr double LIFT_DOWN = 0;
inline constexpr double LIFT_UP = -500;

// Motors & PID (replace 1 and -2 with your actual ports)
inline pros::Motor left_lifters(12);
inline pros::Motor right_lifters(-17);

inline ez::PID liftPID{0.45, 0, 0, 0, "Lift"};

// Function declarations
void set_lift(int input);
void lift_wait();
void lift_task();
void lifters_init();
void lifters_opcontrol();