#include "ElevatorSystem.h"
#include <iostream>

int main() {
    ElevatorSystem system(3);   // 3 elevators, all starting at floor 0

    // Manual assignment for now — round-robin style, just to prove multiple elevators work independently.
    system.addDestination(0, 5);   // elevator 1 -> floor 5
    system.addDestination(1, 3);   // elevator 2 -> floor 3
    system.addDestination(2, 8);   // elevator 3 -> floor 8
    system.addDestination(0, 1);   // elevator 1 -> then floor 1

    for (int tick = 0; tick < 15 && system.anyElevatorActive(); tick++) {
        std::cout << "--- Tick " << tick << " ---\n";
        system.printStatus();
        system.tick();
    }

    return 0;
}