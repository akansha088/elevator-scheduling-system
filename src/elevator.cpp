#include "Elevator.h"
#include <iostream>

Elevator::Elevator(int id, int startFloor)
    : id(id),
      currentFloor(startFloor),
      direction(Direction::IDLE),
      state(ElevatorState::IDLE) {}

void Elevator::addDestination(int floor) {
    if (floor > currentFloor) {
        upDestinations.push(floor);
    } else if (floor < currentFloor) {
        downDestinations.push(floor);
    }
    // If floor == currentFloor, it's already "arrived" — nothing to queue.

    if (state == ElevatorState::IDLE) {
        pickNextDirection();
    }
}

void Elevator::pickNextDirection() {
    // Prefer continuing in the current direction if there's still work that way (LOOK behavior).
    if (direction == Direction::UP && !upDestinations.empty()) {
        state = ElevatorState::MOVING;
        return;
    }
    if (direction == Direction::DOWN && !downDestinations.empty()) {
        state = ElevatorState::MOVING;
        return;
    }

    // Otherwise, pick whichever direction has work; prefer UP if both are equally available.
    if (!upDestinations.empty()) {
        direction = Direction::UP;
        state = ElevatorState::MOVING;
    } else if (!downDestinations.empty()) {
        direction = Direction::DOWN;
        state = ElevatorState::MOVING;
    } else {
        direction = Direction::IDLE;
        state = ElevatorState::IDLE;
    }
}

void Elevator::step() {
    if (state == ElevatorState::DOORS_OPEN) {
        // This floor was just served — remove it from whichever queue it came from.
        if (direction == Direction::UP && !upDestinations.empty() && upDestinations.top() == currentFloor) {
            upDestinations.pop();
        } else if (direction == Direction::DOWN && !downDestinations.empty() && downDestinations.top() == currentFloor) {
            downDestinations.pop();
        }
        pickNextDirection();
        return;
    }

    if (state == ElevatorState::IDLE) {
        return;
    }

    // state == MOVING
    if (direction == Direction::UP) {
        currentFloor++;
        if (!upDestinations.empty() && upDestinations.top() == currentFloor) {
            state = ElevatorState::DOORS_OPEN;
        }
    } else if (direction == Direction::DOWN) {
        currentFloor--;
        if (!downDestinations.empty() && downDestinations.top() == currentFloor) {
            state = ElevatorState::DOORS_OPEN;
        }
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