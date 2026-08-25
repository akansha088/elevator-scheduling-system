#pragma once
#include <vector>
#include <memory>
#include "Elevator.h"
#include "Scheduler.h"

class ElevatorSystem {
public:
    ElevatorSystem(int numElevators, std::unique_ptr<Scheduler> scheduler, int startFloor = 0);

    void handleRequest(const Request& request);   // new — replaces manual addDestination for hall calls
    void addDestination(int elevatorIndex, int floor);  // kept for direct/manual use if needed
    void tick();
    void printStatus() const;
    bool anyElevatorActive() const;

    int getElevatorCount() const { return static_cast<int>(elevators.size()); }

private:
    std::vector<Elevator> elevators;
    std::unique_ptr<Scheduler> scheduler;
};