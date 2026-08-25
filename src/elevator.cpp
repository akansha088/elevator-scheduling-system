#include "Elevator.h"
#include <iostream>

Elevator::Elevator(int id, int startFloor)
    : id(id),
      currentFloor(startFloor),
      targetFloor(startFloor),
      direction(Direction::IDLE),
      state(ElevatorState::IDLE) {}

void Elevator::addDestination(int floor) {
    destinationFloors.push(floor);

    // If the elevator is currently idle, start heading there immediately.
    if (state == ElevatorState::IDLE) {
        startNextDestination();
    }
}

void Elevator::startNextDestination() {
    if (destinationFloors.empty()) {
        direction = Direction::IDLE;
        state = ElevatorState::IDLE;
        return;
    }

    targetFloor = destinationFloors.front();
    updateDirection();
}

void Elevator::updateDirection() {
    if (targetFloor > currentFloor) {
        direction = Direction::UP;
        state = ElevatorState::MOVING;
    } else if (targetFloor < currentFloor) {
        direction = Direction::DOWN;
        state = ElevatorState::MOVING;
    } else {
        direction = Direction::IDLE;
        state = ElevatorState::DOORS_OPEN;
    }
}

void Elevator::step() {
    if (state == ElevatorState::DOORS_OPEN) {
        // Doors were open last tick — this destination is served, remove it.
        if (!destinationFloors.empty()) {
            destinationFloors.pop();
        }
        startNextDestination();   // moves on, or goes IDLE if nothing left
        return;
    }

    if (state == ElevatorState::IDLE) {
        return;
    }

    // state == MOVING
    if (direction == Direction::UP) {
        currentFloor++;
    } else if (direction == Direction::DOWN) {
        currentFloor--;
    }

    if (currentFloor == targetFloor) {
        direction = Direction::IDLE;
        state = ElevatorState::DOORS_OPEN;
    }
}

void Elevator::printStatus() const {
    std::cout << "Elevator " << id
              << " | Floor: " << currentFloor
              << " | Direction: "
              << (direction == Direction::UP ? "UP" :
                  direction == Direction::DOWN ? "DOWN" : "IDLE")
              << " | State: "
              << (state == ElevatorState::MOVING ? "MOVING" :
                  state == ElevatorState::DOORS_OPEN ? "DOORS_OPEN" : "IDLE")
              << "\n";
}   