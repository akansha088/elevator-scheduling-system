#pragma once

enum class Direction {
    UP,
    DOWN,
    IDLE
};

enum class ElevatorState {
    IDLE,
    MOVING,
    DOORS_OPEN
};

class Elevator {
public:
    Elevator(int id, int startFloor);

    void setTargetFloor(int floor);
    void step();          // advance simulation by one tick
    void printStatus() const;

    int getCurrentFloor() const { return currentFloor; }
    Direction getDirection() const { return direction; }
    ElevatorState getState() const { return state; }

private:
    int id;
    int currentFloor;
    int targetFloor;
    Direction direction;
    ElevatorState state;

    void updateDirection();
};