#pragma once
#include <vector>
#include "Elevator.h"

class ElevatorSystem {
public:
    ElevatorSystem(int numElevators, int startFloor = 0);

    void addDestination(int elevatorIndex, int floor);  // manual assignment for now
    void tick();               // advances every elevator by one step
    void printStatus() const;  // prints all elevators' status
    bool anyElevatorActive() const;

    int getElevatorCount() const { return static_cast<int>(elevators.size()); }

private:
    std::vector<Elevator> elevators;
};