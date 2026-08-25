#pragma once
#include <vector>
#include "Elevator.h"
#include "Request.h"

class Scheduler {
public:
    virtual ~Scheduler() = default;

    // Returns the index of the elevator that should handle this request.
    virtual int assign(const Request& request, const std::vector<Elevator>& elevators) = 0;
};