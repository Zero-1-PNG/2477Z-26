#include "main.h"

void set_lifters_input(int speed) {
    lifters.move(speed);
}
  

void lifters_opcontrol() {
    if (master.get_digital(DIGITAL_R1)) {
        set_lifters_input(127);
    } else if (master.get_digital(DIGITAL_R2)) {
        set_lifters_input(-127);
    } else {
        set_lifters_input(0);
    }
}
