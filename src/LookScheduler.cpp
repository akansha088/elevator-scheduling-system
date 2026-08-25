#include "LookScheduler.h"
#include <cstdlib>
#include <climits>

namespace {
    const int DIRECTION_PENALTY = 1000;   // large enough to always lose to a same-direction match
}

int LookScheduler::assign(const Request& request, const std::vector<Elevator>& elevators) {
    int bestIndex = -1;
    int bestScore = INT_MAX;

    for (size_t i = 0; i < elevators.size(); i++) {
        const Elevator& elevator = elevators[i];
        int distance = std::abs(elevator.getCurrentFloor() - request.floor);
        int score;

        if (elevator.getState() == ElevatorState::IDLE) {
            score = distance;
        } else if (elevator.getDirection() == Direction::UP &&
                   request.floor >= elevator.getCurrentFloor()) {
            // Moving up and the request is at or above current floor — it's on the way.
            score = distance;
        } else if (elevator.getDirection() == Direction::DOWN &&
                   request.floor <= elevator.getCurrentFloor()) {
            // Moving down and the request is at or below current floor — it's on the way.
            score = distance;
        } else {
            // Moving away from the request, or already passed it.
            score = distance + DIRECTION_PENALTY;
        }

        if (score < bestScore) {
            bestScore = score;
            bestIndex = static_cast<int>(i);
        }
    }

    return bestIndex;
}