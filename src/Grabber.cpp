#include "main.h"

void set_Grabber_input(int speed) {
    Grabber.move(speed);
}

void grabber_opcontrol() {
    if (master.get_digital(DIGITAL_L1)) {
        set_Grabber_input(127);
    } else if (master.get_digital(DIGITAL_L2)) {
        set_Grabber_input(-127);
    } else {
        set_Grabber_input(0);
    }
}