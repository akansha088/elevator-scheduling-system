#pragma once
#include <queue>
#include "Enums.h"
#include "Request.h"

class Elevator {
public:
    Elevator(int id, int startFloor);

    void addDestination(int floor);   // replaces setTargetFloor
    void step();
    void printStatus() const;

    int getCurrentFloor() const { return currentFloor; }
    Direction getDirection() const { return direction; }
    ElevatorState getState() const { return state; }
    bool hasDestinations() const { return !destinationFloors.empty(); }

private:
    int id;
    int currentFloor;
    int targetFloor;
    Direction direction;
    ElevatorState state;
    std::queue<int> destinationFloors;

    void updateDirection();
    void startNextDestination();
};