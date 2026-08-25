#include "Elevator.h"

int main() {
    Elevator elevator(1, 0);   // id=1, starts at floor 0
    elevator.setTargetFloor(5);

    for (int tick = 0; tick < 8; tick++) {
        elevator.printStatus();
        elevator.step();
    }

    return 0;
}