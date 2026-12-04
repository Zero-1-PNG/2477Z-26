#include "main.h"

void set_lift(int input) {
  left_lifters.move(input);
  right_lifters.move(input);
}

void lift_opcontrols() {
    if (master.get_digital_new_press(DIGITAL_R1)) {
        set_lift(127); // Move lift up
    } else if (master.get_digital_new_press(DIGITAL_R2)) {
        set_lift(-127); // Move lift down
    } else {
        set_lift(0); // Stop lift 
    }
}
