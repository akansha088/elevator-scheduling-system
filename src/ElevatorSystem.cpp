#include "ElevatorSystem.h"

ElevatorSystem::ElevatorSystem(int numElevators, int startFloor) {
    for (int i = 0; i < numElevators; i++) {
        elevators.emplace_back(i + 1, startFloor);   // ids 1..N
    }
}

void ElevatorSystem::addDestination(int elevatorIndex, int floor) {
    if (elevatorIndex < 0 || elevatorIndex >= static_cast<int>(elevators.size())) {
        return;   // invalid index — ignore for now, we'll add proper error handling later if needed
    }
    elevators[elevatorIndex].addDestination(floor);
}

void ElevatorSystem::tick() {
    for (auto& elevator : elevators) {
        elevator.step();
    }
}

void ElevatorSystem::printStatus() const {
    for (const auto& elevator : elevators) {
        elevator.printStatus();
    }
}

bool ElevatorSystem::anyElevatorActive() const {
    for (const auto& elevator : elevators) {
        if (elevator.hasDestinations() || elevator.getState() != ElevatorState::IDLE) {
            return true;
        }
    }
    return false;
}