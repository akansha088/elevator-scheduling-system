#include "NearestElevatorScheduler.h"
#include <cstdlib>   // for std::abs
#include <climits>   // for INT_MAX

int NearestElevatorScheduler::assign(const Request& request, const std::vector<Elevator>& elevators) {
    int bestIndex = -1;
    int bestDistance = INT_MAX;

    for (size_t i = 0; i < elevators.size(); i++) {
        int distance = std::abs(elevators[i].getCurrentFloor() - request.floor);
        if (distance < bestDistance) {
            bestDistance = distance;
            bestIndex = static_cast<int>(i);
        }
    }

    return bestIndex;
}