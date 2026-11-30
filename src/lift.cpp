#include "main.h"

void set_lift(int input) {
  left_lifters.move(input);
  right_lifters.move(input);
}

void lift_wait() {
  while (liftPID.exit_condition({left_lifters, right_lifters}, true) == ez::RUNNING) {
    pros::delay(ez::util::DELAY_TIME);
  }
}

void lift_task() {
  pros::delay(2000); // Wait for EZ-Template calibration
  while (true) {
    set_lift(liftPID.compute(left_lifters.get_position()));
    pros::delay(ez::util::DELAY_TIME);
  }
}

void lifters_init() {
  left_lifters.tare_position();
  right_lifters.tare_position();
  liftPID.exit_condition_set(80, 50, 300, 150, 500, 500);

  // Launches the background task once during initialize()
  static pros::Task Lift_Task(lift_task);
}

void lifters_opcontrol() {
  // 'static' preserves the toggle state across every loop of opcontrol()
  static bool lift_up = (liftPID.target_get() == LIFT_UP);

  if (master.get_digital_new_press(DIGITAL_R1)) {
    lift_up = !lift_up;
    liftPID.target_set(lift_up ? LIFT_UP : LIFT_DOWN);
  }
}