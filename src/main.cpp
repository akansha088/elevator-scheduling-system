#include <iostream>
#include <memory>
#include "ElevatorSystem.h"
#include "NearestElevatorScheduler.h"

int main() {
    ElevatorSystem system(3, std::make_unique<NearestElevatorScheduler>());

    // Elevators start at floor 0, but let's move them apart first so "nearest" is meaningful to observe.
    system.addDestination(0, 2);   // elevator 1 -> floor 2
    system.addDestination(1, 6);   // elevator 2 -> floor 6
    system.addDestination(2, 9);   // elevator 3 -> floor 9

    for (int tick = 0; tick < 12 && system.anyElevatorActive(); tick++) {
        system.tick();
    }

    std::cout << "\nElevators positioned. Now sending a hall request...\n\n";

    // Now test the scheduler: who gets assigned to floor 5?
    Request hallRequest(5, RequestType::HALL, Direction::UP, /*timeCreated=*/0);
    system.handleRequest(hallRequest);

    return 0;
}