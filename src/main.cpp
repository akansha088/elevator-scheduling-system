#include <iostream>
#include <memory>
#include "ElevatorSystem.h"
#include "NearestElevatorScheduler.h"
#include "LookScheduler.h"

int main() {
    std::cout << "--- NearestElevatorScheduler ---\n";
    {
        ElevatorSystem system(3, std::make_unique<NearestElevatorScheduler>());
        system.addDestination(0, 8);   // elevator 1 heading up to floor 8
        for (int tick = 0; tick < 3; tick++) system.tick();   // let it get partway (floor 3)

        // Elevator 1 is at floor 3, moving UP toward 8.
        // Elevator 2 is at floor 0, idle.
        // A request comes in at floor 2 (behind elevator 1, but elevator 2 is closer).
        Request request(2, RequestType::HALL, Direction::UP, 0);
        system.handleRequest(request);   // nearest-elevator only looks at distance
    }

    std::cout << "\n--- LookScheduler ---\n";
    {
        ElevatorSystem system(3, std::make_unique<LookScheduler>());
        system.addDestination(0, 8);
        for (int tick = 0; tick < 3; tick++) system.tick();

        Request request(2, RequestType::HALL, Direction::UP, 0);
        system.handleRequest(request);   // LOOK should penalize elevator 1 (moving away/already past)
    }

    return 0;
}