#include "ElevatorSystem.h"
#include <iostream>

ElevatorSystem::ElevatorSystem(int numElevators, std::unique_ptr<Scheduler> scheduler, int startFloor)
    : scheduler(std::move(scheduler)) {
    for (int i = 0; i < numElevators; i++) {
        elevators.emplace_back(i + 1, startFloor);
    }
}

void ElevatorSystem::handleRequest(const Request& request) {
    int chosenIndex = scheduler->assign(request, elevators);
    if (chosenIndex == -1) {
        std::cout << "No elevator available for request at floor " << request.floor << "\n";
        return;
    }
    std::cout << "Assigning floor " << request.floor
               << " to Elevator " << (chosenIndex + 1) << "\n";
    elevators[chosenIndex].addDestination(request.floor);
}

void ElevatorSystem::addDestination(int elevatorIndex, int floor) {
    if (elevatorIndex < 0 || elevatorIndex >= static_cast<int>(elevators.size())) {
        return;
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