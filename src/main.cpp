#include "Elevator.h"

int main() {
    Elevator elevator(1, 0);   // id=1, starts at floor 0

    elevator.addDestination(5);
    elevator.addDestination(2);
    elevator.addDestination(8);

    for (int tick = 0; tick < 20 && (elevator.hasDestinations() ||
         elevator.getState() != ElevatorState::IDLE); tick++) {
        elevator.printStatus();
        elevator.step();
    }

    return 0;
}