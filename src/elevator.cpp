#include "Elevator.h"
#include <iostream>

Elevator::Elevator(int id, int startFloor)
    : id(id),
      currentFloor(startFloor),
      targetFloor(startFloor),
      direction(Direction::IDLE),
      state(ElevatorState::IDLE) {}

void Elevator::setTargetFloor(int floor) {
    targetFloor = floor;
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
        // Doors were open last tick — close them and go idle.
        state = ElevatorState::IDLE;
        direction = Direction::IDLE;
        return;
    }

    if (state == ElevatorState::IDLE) {
        // Already idle and stationary — nothing to do until a new target is set.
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
        state = ElevatorState::DOORS_OPEN;   // arrival — open doors this tick only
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