#pragma once
#include <queue>
#include <vector>
#include <functional>
#include "Enums.h"
#include "Request.h"

class Elevator {
public:
    Elevator(int id, int startFloor);

    void addDestination(int floor);
    void step();
    void printStatus() const;

    int getCurrentFloor() const { return currentFloor; }
    Direction getDirection() const { return direction; }
    ElevatorState getState() const { return state; }
    bool hasDestinations() const {
        return !upDestinations.empty() || !downDestinations.empty();
    }

private:
    int id;
    int currentFloor;
    Direction direction;
    ElevatorState state;

    // Min-heap: closest floor above current position served first.
    std::priority_queue<int, std::vector<int>, std::greater<int>> upDestinations;
    // Max-heap: closest floor below current position served first.
    std::priority_queue<int, std::vector<int>> downDestinations;

    void pickNextDirection();
};