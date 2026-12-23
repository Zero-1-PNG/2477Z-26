#include <type_traits>
#include "lift.hpp"
#include "main.h"

/////
// For installation, upgrading, documentations, and tutorials, check out our website!
// https://ez-robotics.github.io/EZ-Template/
/////

// These are out of 127
const int DRIVE_SPEED = 120;
const int TURN_SPEED = 100;
const int SWING_SPEED = 120;

void default_constants() {
  // P, I, D, and Start I
  chassis.pid_drive_constants_set(20.0, 0.0, 100.0);   
  // odom motiona      // Fwd/rev constants, used for odom and non odom motions
  chassis.pid_heading_constants_set(11.0, 0.0, 20.0); 
  // forward without odom       // Holds the robot straight while going forward without odom
  chassis.pid_turn_constants_set(3.0, 0.05, 20.0, 15.0);     // Turn in place constants
  chassis.pid_swing_constants_set(6.0, 0.0, 65.0);           // Swing constants
  chassis.pid_odom_angular_constants_set(6.5, 0.0, 52.5);    // Angular control for odom motions
  chassis.pid_odom_boomerang_constants_set(5.8, 0.0, 32.5);  // Angular control for boomerang motions

  // Exit conditions
  chassis.pid_turn_exit_condition_set(90_ms, 3_deg, 250_ms, 7_deg, 500_ms, 500_ms);
  chassis.pid_swing_exit_condition_set(90_ms, 3_deg, 250_ms, 7_deg, 500_ms, 500_ms);
  chassis.pid_drive_exit_condition_set(90_ms, 1_in, 250_ms, 3_in, 500_ms, 500_ms);
  chassis.pid_odom_turn_exit_condition_set(90_ms, 3_deg, 250_ms, 7_deg, 500_ms, 750_ms);
  chassis.pid_odom_drive_exit_condition_set(90_ms, 1_in, 250_ms, 3_in, 500_ms, 750_ms);
  chassis.pid_turn_chain_constant_set(3_deg);
  chassis.pid_swing_chain_constant_set(5_deg);
  chassis.pid_drive_chain_constant_set(3_in);

  // Slew constants
  chassis.slew_turn_constants_set(3_deg, 70);
  chassis.slew_drive_constants_set(3_in, 70);
  chassis.slew_swing_constants_set(3_in, 80);

  // The amount that turns are prioritized over driving in odom motions
  // - if you have tracking wheels, you can run this higher.  1.0 is the max
  chassis.odom_turn_bias_set(0.9);

  chassis.odom_look_ahead_set(7_in);           // This is how far ahead in the path the robot looks at
  chassis.odom_boomerang_distance_set(16_in);  // This sets the maximum distance away from target that the carrot point can be
  chassis.odom_boomerang_dlead_set(0.625);     // This handles how aggressive the end of boomerang motions are

  chassis.pid_angle_behavior_set(ez::shortest);  // Changes the default behavior for turning, this defaults it to the shortest path there
}

// . . .
// Make your own autonomous functions here!
// . . .

// Trigger the selected autonomous routine

void AttackAuton() {
// first pin start
chassis.pid_drive_set(15.5_in, 50);
chassis.pid_wait();
chassis.pid_turn_set(-90_deg, 50); // If flipped to negative, it then is used for the right side, and vise versa
lifters.move(80);
pros::delay(300);
lifters.brake();
chassis.pid_wait();
chassis.pid_drive_set(-16_in, 80);
chassis.pid_wait_quick_chain();
chassis.pid_drive_set(29.5_in, 50);
chassis.pid_wait();
lifters.move(-100);
pros::delay(150);
lifters.brake();
chassis.pid_wait();
Grabber.move(127);
pros::delay(100);
chassis.pid_wait();
// first pin final

// one stack start
chassis.pid_drive_set(-35_in, 50);
chassis.pid_wait_quick();
Grabber.move(-127);
pros::delay(200);
chassis.pid_wait_quick();
chassis.pid_drive_set(7.5_in, 50);
chassis.pid_wait();
chassis.pid_turn_set(180_deg, 50);
chassis.pid_wait();
lifters.move(-100);
pros::delay(200);
chassis.pid_drive_set(11_in, 30);
lifters.brake();
chassis.pid_wait_quick_chain();
chassis.pid_drive_set(2.5_in, 70);
Grabber.move(-127);
pros::delay(300);
chassis.pid_wait_quick();
chassis.pid_drive_set(-13_in, 50);
chassis.pid_wait();
lifters.move(100);
pros::delay(700);
chassis.pid_turn_set(-90_deg, 50); // If flipped to negative, it then is used for the right side, and vise versa
lifters.brake();
chassis.pid_wait();
chassis.pid_drive_set(-16.5_in, 50);
chassis.pid_wait_quick_chain();
chassis.pid_drive_set(27.5_in, 50);
lifters.move(70);
pros::delay(250);
lifters.brake();
chassis.pid_wait();
lifters.move(-50);
pros::delay(200);
Grabber.move(127);
pros::delay(100);
chassis.pid_wait();
// one stack final

// two stack start
chassis.pid_drive_set(-35_in, 50);
chassis.pid_wait_quick();
Grabber.move(-127);
pros::delay(200);
chassis.pid_wait_quick();
chassis.pid_drive_set(7.5_in, 50);
chassis.pid_wait();
chassis.pid_turn_set(180_deg, 50);
chassis.pid_wait();
lifters.move(-100);
chassis.pid_drive_set(11_in, 30);
pros::delay(200);
lifters.brake();
chassis.pid_wait_quick_chain();
chassis.pid_drive_set(2.5_in, 70);
Grabber.move(-127);
pros::delay(300);
chassis.pid_wait_quick();
chassis.pid_drive_set(-13_in, 50);
chassis.pid_wait();
lifters.move(100);
pros::delay(700);
chassis.pid_turn_set(-90_deg, 50); // If flipped to negative, it then is used for the right side, and vise versa
lifters.brake();
chassis.pid_wait();
Grabber.move(-127);
chassis.pid_drive_set(-16.5_in, 50);
chassis.pid_wait_quick_chain();
chassis.pid_drive_set(27.5_in, 50);
Grabber.move(127);
pros::delay(100);
chassis.pid_wait();
// two stack final

// Attack Start
chassis.pid_drive_set(-35_in, 50);
chassis.pid_wait_quick();
Grabber.move(-127);
pros::delay(200);
chassis.pid_wait_quick();
chassis.pid_drive_set(7.5_in, 50);
chassis.pid_wait();
chassis.pid_turn_set(180_deg, 50);
chassis.pid_wait();

}

void DefenseAuton() {
// first pin start
chassis.pid_drive_set(15.5_in, 50);
chassis.pid_wait();
chassis.pid_turn_set(-90_deg, 50); // If flipped to negative, it then is used for the right side, and vise versa
lifters.move(80);
pros::delay(300);
lifters.brake();
chassis.pid_wait();
chassis.pid_drive_set(-16_in, 80);
chassis.pid_wait_quick_chain();
chassis.pid_drive_set(29.5_in, 50);
chassis.pid_wait();
lifters.move(-100);
pros::delay(150);
lifters.brake();
chassis.pid_wait();
Grabber.move(127);
pros::delay(100);
chassis.pid_wait();
// first pin final

// one stack start
chassis.pid_drive_set(-35_in, 50);
chassis.pid_wait_quick();
Grabber.move(-127);
pros::delay(200);
chassis.pid_wait_quick();
chassis.pid_drive_set(7.5_in, 50);
chassis.pid_wait();
chassis.pid_turn_set(180_deg, 50);
chassis.pid_wait();
lifters.move(-100);
pros::delay(200);
chassis.pid_drive_set(11_in, 30);
lifters.brake();
chassis.pid_wait_quick_chain();
chassis.pid_drive_set(2.5_in, 70);
Grabber.move(-127);
pros::delay(300);
chassis.pid_wait_quick();
chassis.pid_drive_set(-13_in, 50);
chassis.pid_wait();
lifters.move(100);
pros::delay(700);
chassis.pid_turn_set(-90_deg, 50); // If flipped to negative, it then is used for the right side, and vise versa
lifters.brake();
chassis.pid_wait();
chassis.pid_drive_set(-16.5_in, 50);
chassis.pid_wait_quick_chain();
chassis.pid_drive_set(27.5_in, 50);
lifters.move(70);
pros::delay(250);
lifters.brake();
chassis.pid_wait();
lifters.move(-50);
pros::delay(200);
Grabber.move(127);
pros::delay(100);
chassis.pid_wait();
// one stack final

// two stack start
chassis.pid_drive_set(-35_in, 50);
chassis.pid_wait_quick();
Grabber.move(-127);
pros::delay(200);
chassis.pid_wait_quick();
chassis.pid_drive_set(7.5_in, 50);
chassis.pid_wait();
chassis.pid_turn_set(180_deg, 50);
chassis.pid_wait();
lifters.move(-100);
chassis.pid_drive_set(11_in, 30);
pros::delay(200);
lifters.brake();
chassis.pid_wait_quick_chain();
chassis.pid_drive_set(2.5_in, 70);
Grabber.move(-127);
pros::delay(300);
chassis.pid_wait_quick();
chassis.pid_drive_set(-13_in, 50);
chassis.pid_wait();
lifters.move(100);
pros::delay(700);
chassis.pid_turn_set(-90_deg, 50); // If flipped to negative, it then is used for the right side, and vise versa
lifters.brake();
chassis.pid_wait();
Grabber.move(-127);
chassis.pid_drive_set(-16.5_in, 50);
chassis.pid_wait_quick_chain();
chassis.pid_drive_set(27.5_in, 50);
Grabber.move(127);
pros::delay(100);
chassis.pid_wait();
// two stack final

// defense start
chassis.pid_drive_set(-35_in, 50);
chassis.pid_wait_quick();
Grabber.move(-127);
pros::delay(200);
chassis.pid_wait_quick();
chassis.pid_drive_set(7.5_in, 50);
chassis.pid_wait();
chassis.pid_turn_set(-90_deg, 50); // If flipped to negative, it then is used for the right side, and vise versa
chassis.pid_wait();
// defense final
}
void SkillsAuton() {
// first pin start
chassis.pid_drive_set(15.5_in, 50);
chassis.pid_wait();
chassis.pid_turn_set(-90_deg, 50); // If flipped to negative, it then is used for the right side, and vise versa
lifters.move(80);
pros::delay(300);
lifters.brake();
chassis.pid_wait();
chassis.pid_drive_set(-16_in, 80);
chassis.pid_wait_quick_chain();
chassis.pid_drive_set(29.5_in, 50);
chassis.pid_wait();
lifters.move(-100);
pros::delay(150);
lifters.brake();
chassis.pid_wait();
Grabber.move(127);
pros::delay(100);
chassis.pid_wait();
// first pin final

// one stack start
chassis.pid_drive_set(-35_in, 50);
chassis.pid_wait_quick();
Grabber.move(-127);
pros::delay(200);
chassis.pid_wait_quick();
chassis.pid_drive_set(7.5_in, 50);
chassis.pid_wait();
chassis.pid_turn_set(180_deg, 50);
chassis.pid_wait();
lifters.move(-100);
pros::delay(200);
chassis.pid_drive_set(11_in, 30);
lifters.brake();
chassis.pid_wait_quick_chain();
chassis.pid_drive_set(2.5_in, 70);
Grabber.move(-127);
pros::delay(300);
chassis.pid_wait();
chassis.pid_drive_set(-13_in, 50);
chassis.pid_wait();
lifters.move(100);
pros::delay(700);
chassis.pid_turn_set(-90_deg, 50); // If flipped to negative, it then is used for the right side, and vise versa
lifters.brake();
chassis.pid_wait();
chassis.pid_drive_set(-16.5_in, 50);
chassis.pid_wait_quick_chain();
chassis.pid_drive_set(27.5_in, 50);
lifters.move(70);
pros::delay(250);
lifters.brake();
chassis.pid_wait();
lifters.move(-50);
pros::delay(200);
Grabber.move(127);
pros::delay(100);
chassis.pid_wait();
// one stack final

// two stack start
chassis.pid_drive_set(-35_in, 50);
chassis.pid_wait_quick();
Grabber.move(-127);
pros::delay(200);
chassis.pid_wait_quick();
chassis.pid_drive_set(7.5_in, 50);
chassis.pid_wait();
chassis.pid_turn_set(180_deg, 50);
chassis.pid_wait();
lifters.move(-100);
chassis.pid_drive_set(11_in, 30);
pros::delay(200);
lifters.brake();
chassis.pid_wait_quick_chain();
chassis.pid_drive_set(2.5_in, 70);
Grabber.move(-127);
pros::delay(300);
chassis.pid_wait();
chassis.pid_drive_set(-13_in, 50);
chassis.pid_wait();
lifters.move(100);
pros::delay(700);
chassis.pid_turn_set(-90_deg, 50); // If flipped to negative, it then is used for the right side, and vise versa
lifters.brake();
chassis.pid_wait();
chassis.pid_drive_set(-16.5_in, 50);
chassis.pid_wait_quick_chain();
chassis.pid_drive_set(27.5_in, 50);
lifters.move(70);
pros::delay(250);
lifters.brake();
chassis.pid_wait();
lifters.move(-50);
pros::delay(200);
Grabber.move(127);
pros::delay(100);
chassis.pid_wait();
// two stack final


// third stack start
 
// third stack final


// start towards middle

// end towards middle
}
